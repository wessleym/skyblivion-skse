#pragma once

// QuickLoot IE, Skyblivion edition (new file, 2026-11-25; QuickLoot IE 4.1.3 has no counterpart).
//
// QuickLoot's own log. As a plugin of its own it used SKSE's default logger and set its level from its
// settings; inside Skyblivion.dll that logger is Skyblivion.log, so QuickLoot writes to a logger of its own
// instead: Documents\My Games\<game>\SKSE\SkyblivionQuickLoot.log. Its level ([QuickLoot] LogLevel /
// LogFlush in SkyblivionSKSE.ini) changes this log only.
//
// The code calls logger::info(...) and so on, as it did with SKSE::log; the calls are the same shape.

#include <memory>
#include <source_location>

#include <spdlog/spdlog.h>

namespace QuickLoot::Log
{
	// The log QuickLoot writes to. Until Open() it is a logger without a file, so nothing is lost but nothing
	// can fail either.
	[[nodiscard]] spdlog::logger& Get();

	// Opens SkyblivionQuickLoot.log (emptied) in the SKSE log folder. Once, at plugin load.
	void Open();
}

#define QUICKLOOT_MAKE_LOGGER(a_func, a_level)                            \
	template <class... Args>                                              \
	struct [[maybe_unused]] a_func                                        \
	{                                                                     \
		a_func() = delete;                                                \
                                                                          \
		explicit a_func(                                                  \
			spdlog::format_string_t<Args...> a_fmt,                       \
			Args&&... a_args,                                             \
			std::source_location a_loc = std::source_location::current()) \
		{                                                                 \
			::QuickLoot::Log::Get().log(                                  \
				spdlog::source_loc{                                       \
					a_loc.file_name(),                                    \
					static_cast<int>(a_loc.line()),                       \
					a_loc.function_name() },                              \
				spdlog::level::a_level,                                   \
				a_fmt,                                                    \
				std::forward<Args>(a_args)...);                           \
		}                                                                 \
	};                                                                    \
                                                                          \
	template <class... Args>                                              \
	a_func(spdlog::format_string_t<Args...>, Args&&...) -> a_func<Args...>;

namespace logger
{
	using SKSE::log::log_directory;

	QUICKLOOT_MAKE_LOGGER(trace, trace);
	QUICKLOOT_MAKE_LOGGER(debug, debug);
	QUICKLOOT_MAKE_LOGGER(info, info);
	QUICKLOOT_MAKE_LOGGER(warn, warn);
	QUICKLOOT_MAKE_LOGGER(error, err);
	QUICKLOOT_MAKE_LOGGER(critical, critical);
}

#undef QUICKLOOT_MAKE_LOGGER
