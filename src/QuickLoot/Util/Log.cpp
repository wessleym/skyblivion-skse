// QuickLoot IE, Skyblivion edition (new file, 2026-11-25; QuickLoot IE 4.1.3 has no counterpart).
// See Util/Log.h.

#include "Util/Log.h"

#include "Identity.h"

#include <spdlog/sinks/basic_file_sink.h>

namespace QuickLoot::Log
{
	namespace
	{
		std::shared_ptr<spdlog::logger>& Instance()
		{
			// No sink until Open(): a message logged before then goes nowhere.
			static auto instance = std::make_shared<spdlog::logger>("QuickLoot");
			return instance;
		}
	}

	spdlog::logger& Get()
	{
		return *Instance();
	}

	void Open()
	{
		auto path = SKSE::log::log_directory();
		if (!path) {
			return;  // no log folder: QuickLoot runs without a log rather than not at all
		}

		*path /= std::format("{}.log", Identity::kLogName);

		auto& log = *Instance();
		try {
			auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path->string(), true);
			sink->set_pattern("[%H:%M:%S.%e] [%l] [%t] %v");
			log.sinks().push_back(std::move(sink));
		} catch (const spdlog::spdlog_ex&) {
			return;
		}

		// Upstream's starting level; [QuickLoot] LogLevel replaces it once the settings are read.
		log.set_level(spdlog::level::info);
		log.flush_on(spdlog::level::info);
	}
}
