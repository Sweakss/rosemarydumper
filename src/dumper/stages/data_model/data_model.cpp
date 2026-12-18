#include "data_model.h"
#include "control/client/client.h"
#include "dumper/dumper.h"
#include "dumper/macros.h"
#include "process/helpers/helpers.h"
#include "process/memory/memory.h"
#include "process/process.h"
#include "process/rtti/rtti.h"
#include "spdlog/spdlog.h"
#include <optional>
#include <string>

namespace dumper::stages::data_model {

    static auto dump_real_data_model() -> bool {
        const auto fake_data_model = process::Memory::read<uintptr_t>(
            g_visual_engine +
            *dumper::g_dumper.get_offset("VisualEngine", "FakeDataModel"));

        if (!fake_data_model) {
            spdlog::error("Failed to read FakeDataModel pointer.");
            return false;
        }

        const auto real_data_model = process::Rtti::find(*fake_data_model, "DataModel@RBX");

        if (!real_data_model) {
            spdlog::error("Failed to get real DataModel.");
            return false;
        }

        dumper::g_dumper.add_offset("FakeDataModel", "RealDataModel", *real_data_model);

        const auto data_model =
            process::Memory::read<uintptr_t>(*fake_data_model + *real_data_model);

        if (!data_model) {
            spdlog::error("Failed to get real DataModel.");
            return false;
        }

        dumper::g_data_model_addr = *data_model;

        return true;
    }

    auto dump() -> bool {
        if (!dump_real_data_model()) {
            return false;
        }

        const auto data = control::client::g_client.get_data_model_information();

        if (!data) {
            spdlog::error("Failed to receive DataModel information via control server.");
            return false;
        }

        auto add_optional_i64 = [&](const char* name, int64_t value) {
            const auto offset = process::helpers::find_offset<int64_t>(
                dumper::g_data_model_addr, value, 0x1000, 0x8);
            if (!offset) {
                spdlog::warn("Failed to find DataModel.{}; continuing.", name);
                return;
            }
            dumper::g_dumper.add_offset("DataModel", name, *offset);
        };
        add_optional_i64("PlaceId", data->place_id);
        add_optional_i64("GameId", data->game_id);
        add_optional_i64("CreatorId", data->creator_id);

        std::optional<size_t> job_id;
        if (!data->job_id.empty()) {
            job_id = process::helpers::find_string_offset(dumper::g_data_model_addr, data->job_id,
                                                          0x1000, 8);
            if (!job_id)
                job_id = process::helpers::find_string_offset(dumper::g_data_model_addr,
                                                              data->job_id, 0x1000, 8, 256, true);
            if (!job_id)
                job_id = process::helpers::find_sso_string_offset(dumper::g_data_model_addr,
                                                                  data->job_id, 0x1000, 8,
                                                                  false);
            if (!job_id)
                job_id = process::helpers::find_sso_string_offset(dumper::g_data_model_addr,
                                                                  data->job_id, 0x1000, 8, true);
        }
        if (!job_id) {
            const std::string pattern =
                R"([0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12})";
            job_id = process::helpers::find_string_by_regex(dumper::g_data_model_addr, pattern,
                                                            0x400, 8, 64, false);
            if (!job_id)
                job_id = process::helpers::find_string_by_regex(dumper::g_data_model_addr, pattern,
                                                                0x400, 8, 64, true);
        }

        if (job_id)
            dumper::g_dumper.add_offset("DataModel", "JobId", *job_id);
        else
            spdlog::warn("Failed to get JobId from DataModel; continuing.");

        // The current client has no GameLoaded state field. Do not gate the
        // rest of the dump on it.
        const auto ip_address = process::helpers::find_string_by_regex(
            dumper::g_data_model_addr, R"(\d+\.\d+\.\d+\.\d+\|\d+)", 0x800, 8, 256, true);

        if (ip_address)
            dumper::g_dumper.add_offset("DataModel", "ServerIP", *ip_address);
        else
            spdlog::warn("Failed to get ServerIP from DataModel; continuing.");

        const auto workspace_offset =
            process::Rtti::find(dumper::g_data_model_addr, "Workspace@RBX");

        if (!workspace_offset) {
            spdlog::error("Failed to get Workspace from DataModel");
            return false;
        }

        dumper::g_dumper.add_offset("DataModel", "Workspace", *workspace_offset);

        return true;
    }
} // namespace dumper::stages::data_model
