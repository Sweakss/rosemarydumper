#include "process/memory/memory.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

#ifdef __APPLE__
#include <mach/mach_vm.h>
#endif
#ifdef ROSEMARY_GUEST
#include <fcntl.h>
#include <spdlog/spdlog.h>
#include <unistd.h>
#endif

namespace {
    constexpr size_t kScanPageSize = 0x1000;
    constexpr size_t kScanPageCount = 65536; // 256 MiB of direct-mapped pages
    constexpr uintptr_t kScanPageMask = kScanPageSize - 1;

    struct ScanPageCache {
        bool enabled = false;
        std::unique_ptr<uint8_t[]> data;
        std::vector<uintptr_t> tags;
        std::vector<uint8_t> valid;
        size_t hits = 0;
        size_t reads = 0;
        size_t failures = 0;

        auto ensure_allocated() -> void {
            if (data)
                return;
            data = std::make_unique<uint8_t[]>(kScanPageCount * kScanPageSize);
            tags.assign(kScanPageCount, 0);
            valid.assign(kScanPageCount, 0);
        }

        auto begin() -> void {
            ensure_allocated();
            std::fill(tags.begin(), tags.end(), 0);
            std::fill(valid.begin(), valid.end(), 0);
            hits = 0;
            reads = 0;
            failures = 0;
            enabled = true;
        }

        auto end() -> void { enabled = false; }
    };

    thread_local ScanPageCache g_scan_pages;

    struct ReadBackendStats {
        std::atomic<size_t> host_reads{0};
        std::atomic<size_t> host_failures{0};
        std::atomic<size_t> mach_reads{0};
    };
    ReadBackendStats g_read_stats;
} // namespace

namespace process {

namespace {
    auto read_direct(uintptr_t address, void* buffer, size_t size) -> bool {
#ifdef _WIN32
        using tNtReadVirtualMemory = NTSTATUS(NTAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
        static auto fn =
            g_process.m_ntdll.get_export<tNtReadVirtualMemory>("NtReadVirtualMemory");

        SIZE_T bytes_read = 0;
        NTSTATUS status = fn(g_process.get_handle(), reinterpret_cast<PVOID>(address), buffer, size,
                             &bytes_read);
        return NT_SUCCESS(status) && bytes_read == size;
#else
#ifdef ROSEMARY_GUEST
        // The target is a sibling guest running inside a host Rosemary process.
        // Rosemary exposes the host filesystem at /Volumes/Host, so the target's
        // memory can be read directly with pread instead of paying for a Mach
        // task-port round trip through the process server for every small read.
        static const int host_mem_fd = []() -> int {
            const auto pid = g_process.get_pid();
            if (pid <= 0)
                return -1;
            const auto path = "/Volumes/Host/proc/" + std::to_string(pid) + "/mem";
            const int fd = open(path.c_str(), O_RDONLY);
            if (fd >= 0) {
                spdlog::info("Using host /proc/{}/mem for fast target memory reads", pid);
            } else {
                spdlog::warn("Could not open {}; falling back to Mach memory reads", path);
            }
            return fd;
        }();

        if (host_mem_fd >= 0) {
            size_t done = 0;
            while (done < size) {
                const ssize_t n = pread(host_mem_fd,
                                        static_cast<uint8_t*>(buffer) + done,
                                        size - done,
                                        static_cast<off_t>(address + done));
                if (n <= 0)
                    break;
                done += static_cast<size_t>(n);
            }
            if (done == size) {
                g_read_stats.host_reads.fetch_add(1, std::memory_order_relaxed);
                return true;
            }
            g_read_stats.host_failures.fetch_add(1, std::memory_order_relaxed);
            // The host and guest share the target's address space. A failed
            // host read here means the address is invalid/unmapped; paying for
            // a Mach task-port fallback just to fail again is much slower.
            return false;
        }
#endif
        g_read_stats.mach_reads.fetch_add(1, std::memory_order_relaxed);
        mach_vm_size_t bytes_read = 0;
        kern_return_t kr = mach_vm_read_overwrite(g_process.get_handle(), address, size,
                                                  reinterpret_cast<mach_vm_address_t>(buffer),
                                                  &bytes_read);
        return kr == KERN_SUCCESS && bytes_read == size;
#endif
    }

    auto write_direct(uintptr_t address, const void* buffer, size_t size) -> bool {
#ifdef _WIN32
        using tNtWriteVirtualMemory = NTSTATUS(NTAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
        static auto fn =
            g_process.m_ntdll.get_export<tNtWriteVirtualMemory>("NtWriteVirtualMemory");

        SIZE_T bytes_written = 0;
        NTSTATUS status =
            fn(g_process.get_handle(), reinterpret_cast<PVOID>(address),
               const_cast<void*>(buffer), size, &bytes_written);
        return NT_SUCCESS(status) && bytes_written == size;
#else
        kern_return_t kr =
            mach_vm_write(g_process.get_handle(), address, reinterpret_cast<vm_offset_t>(buffer),
                          static_cast<mach_msg_type_number_t>(size));
        return kr == KERN_SUCCESS;
#endif
    }

    auto cached_page(uintptr_t page, uint8_t*& page_data) -> bool {
        const size_t slot = (page >> 12) & (kScanPageCount - 1);
        if (g_scan_pages.tags[slot] != page) {
            ++g_scan_pages.reads;
            const bool ok = read_direct(page,
                                        g_scan_pages.data.get() + slot * kScanPageSize,
                                        kScanPageSize);
            g_scan_pages.tags[slot] = page;
            g_scan_pages.valid[slot] = ok ? 1 : 0;
            if (!ok)
                ++g_scan_pages.failures;
        } else {
            ++g_scan_pages.hits;
        }

        if (!g_scan_pages.valid[slot])
            return false;

        page_data = g_scan_pages.data.get() + slot * kScanPageSize;
        return true;
    }
} // namespace

    auto Memory::begin_cached_scan() -> void {
        g_scan_pages.begin();
        g_read_stats.host_reads = 0;
        g_read_stats.host_failures = 0;
        g_read_stats.mach_reads = 0;
    }
    auto Memory::end_cached_scan() -> void { g_scan_pages.end(); }
    auto Memory::cached_scan_stats() -> cached_scan_stats_t {
        return cached_scan_stats_t{
            .page_hits = g_scan_pages.hits,
            .page_reads = g_scan_pages.reads,
            .page_failures = g_scan_pages.failures,
            .host_reads = g_read_stats.host_reads.load(std::memory_order_relaxed),
            .host_failures = g_read_stats.host_failures.load(std::memory_order_relaxed),
            .mach_reads = g_read_stats.mach_reads.load(std::memory_order_relaxed),
        };
    }

    auto Memory::read_raw(uintptr_t address, void* buffer, size_t size) -> bool {
        if (!g_scan_pages.enabled || size == 0 || size > kScanPageSize * 16)
            return read_direct(address, buffer, size);

        auto* output = static_cast<uint8_t*>(buffer);
        size_t done = 0;
        while (done < size) {
            const uintptr_t current = address + done;
            const uintptr_t page = current & ~kScanPageMask;
            const size_t page_offset = static_cast<size_t>(current & kScanPageMask);
            const size_t amount = std::min(size - done, kScanPageSize - page_offset);

            uint8_t* page_data = nullptr;
            if (!cached_page(page, page_data))
                return false;

            std::memcpy(output + done, page_data + page_offset, amount);
            done += amount;
        }
        return true;
    }

    auto Memory::write_raw(uintptr_t address, const void* buffer, size_t size) -> bool {
        return write_direct(address, buffer, size);
    }

    auto Memory::read_bytes(uintptr_t address, size_t size) -> std::vector<uint8_t> {
        std::vector<uint8_t> buffer(size);
        if (!read_raw(address, buffer.data(), size)) {
            return {};
        }
        return buffer;
    }

    auto Memory::write_bytes(uintptr_t address, const std::vector<uint8_t>& data) -> bool {
        return write_raw(address, data.data(), data.size());
    }

    auto Memory::read_string(uintptr_t address, size_t max_length) -> std::optional<std::string> {
        auto bytes = read_bytes(address, max_length);
        if (bytes.empty()) {
            return std::nullopt;
        }

        auto null_pos = std::find(bytes.begin(), bytes.end(), '\0');
        auto str = std::string(bytes.begin(), null_pos);

        if (str.empty()) {
            return std::nullopt;
        }

        return str;
    }

    auto Memory::read_sso_string(uintptr_t address) -> std::optional<std::string> {
        if (!address) {
            return std::nullopt;
        }

        // libc++ short-string layout: the low bit of the first byte says
        // whether the string is long; for a short string the remaining bits
        // hold the length and the bytes follow immediately.
        auto first_byte = read<uint8_t>(address);
        if (!first_byte) {
            return std::nullopt;
        }

        const bool is_long = (*first_byte & 1) == 1;
        size_t string_size = 0;
        uintptr_t data_address = 0;

        if (!is_long) {
            string_size = *first_byte >> 1;
            data_address = address + 1;
        } else {
            auto size_opt = read<size_t>(address + 8);
            auto data_ptr_opt = read<uintptr_t>(address + 16);
            if (!size_opt || !data_ptr_opt) {
                return std::nullopt;
            }

            string_size = *size_opt;
            data_address = *data_ptr_opt;
        }

        if (string_size == 0 || string_size > 2048 || data_address < 0x10000) {
            return std::nullopt;
        }

        return read_string(data_address, string_size);
    }

    auto Memory::scan_string(const std::string& target, std::string_view section)
        -> std::vector<uintptr_t> {
        std::vector<uintptr_t> matches;

        if (target.empty()) {
            return matches;
        }

        if (!section.empty()) {
            auto sec = g_process.get_section(section);
            if (!sec) {
                return matches;
            }

            auto buffer = read_bytes(sec->first, sec->second);
            if (buffer.size() < target.size()) {
                return matches;
            }

            for (size_t offset = 0; offset <= buffer.size() - target.size(); offset++) {
                if (std::memcmp(buffer.data() + offset, target.data(), target.size()) == 0) {
                    matches.push_back(sec->first + offset);
                }
            }

            return matches;
        }

        const uintptr_t module_base = g_process.get_module_base();
        const uintptr_t scan_end = module_base + 0x10000000;
        const auto regions = g_process.enumerate_memory_regions(module_base, scan_end);

        for (const auto& region : regions) {
            if (!region.readable || region.size < target.size()) {
                continue;
            }

            auto buffer = read_bytes(region.base, region.size);
            if (buffer.size() < target.size()) {
                continue;
            }

            for (size_t offset = 0; offset <= buffer.size() - target.size(); offset++) {
                if (std::memcmp(buffer.data() + offset, target.data(), target.size()) == 0) {
                    matches.push_back(region.base + offset);
                }
            }
        }

        return matches;
    }

} // namespace process
