#include "helpers.h"
#include "process/memory/memory.h"
#include "process/process.h"
#include "process/rtti/rtti.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include <spdlog/spdlog.h>

namespace process::helpers {
    auto find_pointer_by_rtti(std::string_view section_name,
                              const std::vector<std::string>& class_names, size_t alignment)
        -> std::unordered_map<std::string, std::optional<size_t>> {
        std::unordered_map<std::string, std::optional<size_t>> results;
        std::unordered_map<std::string, std::vector<uintptr_t>> all_matches;

        for (const auto& class_name : class_names) {
            results[class_name] = std::nullopt;
            all_matches[class_name] = {};
        }

        auto section = process::g_process.get_section(section_name);
        if (!section) {
            spdlog::error("Failed to find section: {}", section_name);
            return results;
        }

        auto [section_start, section_size] = *section;
        auto module_base = process::g_process.get_module_base();

        // Only an object in writable memory can be a runtime singleton such as
        // VisualEngine or DataModel. Filtering out pointers into code/read-only
        // pages cuts the RTTI checks dramatically under Rosemary.
        std::vector<std::pair<uintptr_t, uintptr_t>> writable_ranges;
#ifdef ROSEMARY_GUEST
        {
            const auto maps_path =
                "/Volumes/Host/proc/" + std::to_string(process::g_process.get_pid()) + "/maps";
            std::ifstream maps(maps_path);
            std::string line;
            while (std::getline(maps, line)) {
                unsigned long long start = 0, end = 0;
                char perms[5] = {};
                if (std::sscanf(line.c_str(), "%llx-%llx %4s", &start, &end, perms) != 3)
                    continue;
                if (perms[0] == 'r' && perms[1] == 'w')
                    writable_ranges.emplace_back(static_cast<uintptr_t>(start),
                                                 static_cast<uintptr_t>(end));
            }
            std::sort(writable_ranges.begin(), writable_ranges.end());
            if (!writable_ranges.empty())
                spdlog::info("Target filter: {} writable regions from {}", writable_ranges.size(),
                             maps_path);
        }
#endif

        auto target_is_writable = [&](uintptr_t address) -> bool {
            if (writable_ranges.empty())
                return true;
            const auto it = std::upper_bound(
                writable_ranges.begin(), writable_ranges.end(), address,
                [](uintptr_t value, const std::pair<uintptr_t, uintptr_t>& range) {
                    return value < range.first;
                });
            if (it == writable_ranges.begin())
                return false;
            const auto& range = *std::prev(it);
            return address >= range.first && address < range.second;
        };

        spdlog::info("Scanning {} ({} bytes) for RTTI pointers...", section_name, section_size);
        const auto scan_started = std::chrono::steady_clock::now();
        Memory::begin_cached_scan();

        size_t candidate_attempts = 0;
        auto inspect_candidate = [&](size_t offset, uintptr_t potential_ptr) {
            if (potential_ptr < 0x10000 || !target_is_writable(potential_ptr))
                return;

            ++candidate_attempts;
            auto rtti = process::Rtti::scan_rtti(potential_ptr);
            if (!rtti)
                return;

            for (const auto& class_name : class_names) {
                if (rtti->name == class_name) {
                    const size_t final_offset = (section_start + offset) - module_base;
                    all_matches[class_name].push_back(final_offset);
                }
            }
        };

        // Reading the whole section in one operation avoids millions of
        // one-qword remote reads. Under Rosemary this is backed by a direct
        // host /proc/<pid>/mem pread.
        constexpr size_t kMaxBulkSectionSize = 64 * 1024 * 1024;
        std::vector<uint8_t> section_data;
        const auto bulk_started = std::chrono::steady_clock::now();
        if (section_size > 0 && section_size <= kMaxBulkSectionSize) {
            section_data = Memory::read_bytes(section_start, section_size);
        }
        const auto bulk_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - bulk_started);
        spdlog::info("Section read: {} bytes in {} ms", section_data.size(), bulk_ms.count());

        if (section_data.size() == section_size) {
            for (size_t offset = 0;
                 offset + sizeof(uintptr_t) <= section_data.size(); offset += alignment) {
                uintptr_t potential_ptr = 0;
                std::memcpy(&potential_ptr, section_data.data() + offset, sizeof(potential_ptr));
                inspect_candidate(offset, potential_ptr);
            }
        } else {
            for (size_t offset = 0; offset < section_size; offset += alignment) {
                auto potential_ptr = Memory::read<uintptr_t>(section_start + offset);
                if (!potential_ptr)
                    continue;
                inspect_candidate(offset, *potential_ptr);
            }
        }

        Memory::end_cached_scan();
        const auto scan_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - scan_started);
        const auto cache_stats = Memory::cached_scan_stats();
        spdlog::info(
            "RTTI pointer scan finished in {} ms (candidates={}, pages hit={} read={} fail={}, host ok={} fail={}, mach={})",
            scan_elapsed.count(), candidate_attempts, cache_stats.page_hits,
            cache_stats.page_reads, cache_stats.page_failures, cache_stats.host_reads,
            cache_stats.host_failures, cache_stats.mach_reads);

        for (const auto& class_name : class_names) {
            auto& matches = all_matches[class_name];

            if (matches.empty()) {
                spdlog::warn("Failed to find class: {}", class_name);
                continue;
            }

            if (class_name == "DataModel@RBX") {
                std::sort(matches.begin(), matches.end(),
                          [](uintptr_t a, uintptr_t b) { return a > b; });

                if (matches.size() >= 2) {
                    results[class_name] = matches[1];
                } else {
                    spdlog::warn("Found DataModel but not enough instances");
                }
            } else {
                results[class_name] = matches[0];
            }
        }

        return results;
    }

    auto find_sso_string_offset(uintptr_t base_address, const std::string& target_string,
                                size_t max_offset, size_t alignment, bool direct)
        -> std::optional<size_t> {
        for (size_t offset = 0; offset < max_offset; offset += alignment) {
            if (direct) {
                auto str = Memory::read_sso_string(base_address + offset);
                if (str && *str == target_string) {
                    return offset;
                }
            } else {
                auto string_ptr = Memory::read<uintptr_t>(base_address + offset);
                if (!string_ptr || *string_ptr < 0x10000) {
                    continue;
                }

                auto str = Memory::read_sso_string(*string_ptr);
                if (str && *str == target_string) {
                    return offset;
                }
            }
        }

        return std::nullopt;
    }

    auto find_string_offset(uintptr_t base_address, const std::string& target_string,
                            size_t max_offset, size_t alignment, size_t max_string_length,
                            bool direct) -> std::optional<size_t> {
        for (size_t offset = 0; offset < max_offset; offset += alignment) {
            if (direct) {
                auto str = Memory::read_string(base_address + offset, max_string_length);
                if (str && *str == target_string) {
                    return offset;
                }
            } else {
                auto string_ptr = Memory::read<uintptr_t>(base_address + offset);
                if (!string_ptr || *string_ptr < 0x10000) {
                    continue;
                }

                auto str = Memory::read_string(*string_ptr, max_string_length);
                if (str && *str == target_string) {
                    return offset;
                }
            }
        }

        return std::nullopt;
    }

    auto find_string_by_regex(uintptr_t base_address, const std::string& regex_pattern,
                              size_t max_offset, size_t alignment, size_t max_string_length,
                              bool direct) -> std::optional<size_t> {
        std::regex pattern(regex_pattern);

        for (size_t offset = 0; offset < max_offset; offset += alignment) {
            if (direct) {
                auto str = Memory::read_string(base_address + offset, max_string_length);
                if (str && std::regex_match(*str, pattern)) {
                    return offset;
                }
            } else {
                auto string_ptr = Memory::read<uintptr_t>(base_address + offset);
                if (!string_ptr || *string_ptr < 0x10000) {
                    continue;
                }

                auto str = Memory::read_string(*string_ptr, max_string_length);
                if (str && std::regex_match(*str, pattern)) {
                    return offset;
                }
            }
        }

        return std::nullopt;
    }

    auto find_pointer_offset(uintptr_t base_address, uintptr_t target_pointer, size_t max_offset,
                             size_t alignment) -> std::optional<size_t> {
        for (size_t offset = 0; offset < max_offset; offset += alignment) {
            auto ptr = Memory::read<uintptr_t>(base_address + offset);
            if (ptr && *ptr == target_pointer) {
                return offset;
            }
        }
        return std::nullopt;
    }

    static auto is_plausible_screen_dimension(float value) -> bool {
        return value >= 100.0f && value <= 8192.0f && !std::isnan(value) && !std::isinf(value);
    }

    static auto dimensions_pair_matches(float width, float height, const glm::vec2& expected,
                                        float tolerance) -> bool {
        return std::abs(width - expected.x) < tolerance &&
               std::abs(height - expected.y) < tolerance;
    }

    auto find_screen_dimensions_offset(uintptr_t base_address,
                                       const std::vector<glm::vec2>& candidates,
                                       size_t max_offset, float tolerance)
        -> std::optional<size_t> {
        for (const auto& expected : candidates) {
            for (size_t offset = 0; offset < max_offset; offset += 4) {
                const auto width = Memory::read<float>(base_address + offset);
                const auto height = Memory::read<float>(base_address + offset + 4);
                if (!width || !height) {
                    continue;
                }

                if (dimensions_pair_matches(*width, *height, expected, tolerance) ||
                    dimensions_pair_matches(*height, *width, expected, tolerance)) {
                    return offset;
                }

                const auto int_width = Memory::read<int32_t>(base_address + offset);
                const auto int_height = Memory::read<int32_t>(base_address + offset + 4);
                if (!int_width || !int_height) {
                    continue;
                }

                const glm::vec2 int_expected(std::round(expected.x), std::round(expected.y));
                if (dimensions_pair_matches(static_cast<float>(*int_width),
                                            static_cast<float>(*int_height), int_expected,
                                            tolerance) ||
                    dimensions_pair_matches(static_cast<float>(*int_height),
                                            static_cast<float>(*int_width), int_expected,
                                            tolerance)) {
                    return offset;
                }
            }
        }

        for (const auto& expected : candidates) {
            if (expected.x <= 0.0f || expected.y <= 0.0f) {
                continue;
            }

            for (size_t offset = 0; offset < max_offset; offset += 4) {
                const auto width = Memory::read<float>(base_address + offset);
                const auto height = Memory::read<float>(base_address + offset + 4);
                if (!width || !height || !is_plausible_screen_dimension(*width) ||
                    !is_plausible_screen_dimension(*height)) {
                    continue;
                }

                if (std::abs(*width - expected.x) < 2.0f &&
                    std::abs(*height - expected.y) < 80.0f) {
                    return offset;
                }
            }
        }

        for (const auto& expected : candidates) {
            if (expected.x <= 0.0f || expected.y <= 0.0f) {
                continue;
            }

            const float expected_aspect = expected.x / expected.y;
            std::vector<std::pair<size_t, float>> aspect_matches;

            for (size_t offset = 0; offset < max_offset; offset += 4) {
                const auto width = Memory::read<float>(base_address + offset);
                const auto height = Memory::read<float>(base_address + offset + 4);
                if (!width || !height || !is_plausible_screen_dimension(*width) ||
                    !is_plausible_screen_dimension(*height)) {
                    continue;
                }

                const float aspect = *width / *height;
                if (std::abs(aspect - expected_aspect) > 0.08f) {
                    continue;
                }

                const float delta =
                    std::abs(*width - expected.x) + std::abs(*height - expected.y);
                aspect_matches.emplace_back(offset, delta);
            }

            if (!aspect_matches.empty()) {
                std::sort(aspect_matches.begin(), aspect_matches.end(),
                          [](const auto& a, const auto& b) { return a.second < b.second; });
                return aspect_matches.front().first;
            }
        }

        return std::nullopt;
    }

    auto find_color3_offset(const std::vector<uintptr_t>& addresses,
                            std::function<std::tuple<uint8_t, uint8_t, uint8_t>(size_t)> get_rgb,
                            size_t max_offset) -> std::optional<size_t> {
        for (size_t offset = 0; offset < max_offset; offset += 1) {
            bool all_match = true;

            for (size_t i = 0; i < addresses.size(); i++) {
                auto [exp_r, exp_g, exp_b] = get_rgb(i);

                auto r = Memory::read<uint8_t>(addresses[i] + offset);
                auto g = Memory::read<uint8_t>(addresses[i] + offset + 1);
                auto b = Memory::read<uint8_t>(addresses[i] + offset + 2);

                if (!r || !g || !b || *r != exp_r || *g != exp_g || *b != exp_b) {
                    all_match = false;
                    break;
                }
            }

            if (all_match) {
                return offset;
            }
        }

        return std::nullopt;
    }

} // namespace process::helpers
