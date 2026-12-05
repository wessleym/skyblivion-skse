// Skyblivion edition, 2026-11-17 (new file; QuickLoot IE 4.1.3 has no counterpart).
// 2026-11-25: inside Skyblivion.dll, so a plain function (Module.h) instead of the export
// QuickLootIE_ApplySettings.
//
// The Skyblivion settings menu used to reach the loot menu by writing the MCM script's properties; with the
// script gone it calls this instead.

#include "Module.h"

#include "Config/UserSettings.h"

namespace
{
	// More pairs than there are settings means a wrong count, not a long list.
	constexpr std::uint32_t MAX_PAIRS = 256;
}

namespace QuickLoot::Module
{
	std::uint32_t ApplySettings(const Setting* settings, std::uint32_t count)
	{
		if (!settings || count == 0 || !IsRunning()) {
			return 0;
		}

		if (count > MAX_PAIRS) {
			logger::warn("Settings link: {} values in one call is not plausible. Ignored.", count);
			return 0;
		}

		std::uint32_t taken = 0;
		std::string changed{};

		for (std::uint32_t i = 0; i < count; ++i) {
			const auto& [name, value] = settings[i];

			if (!name) {
				continue;
			}

			switch (Config::UserSettings::SetOverride(name, value)) {
			case Config::OverrideResult::kRejected:
				logger::warn("Settings link: {} = {} is not a setting a number can fill. Skipped.", name, value);
				break;

			case Config::OverrideResult::kChanged:
				changed += std::format("{}{}={}", changed.empty() ? "" : ", ", name, value);
				[[fallthrough]];

			case Config::OverrideResult::kUnchanged:
				taken++;
				break;
			}
		}

		if (changed.empty()) {
			logger::debug("Settings link: {} of {} value(s) taken, none new", taken, count);
		} else {
			logger::info("Settings link: {} of {} value(s) taken, new: {}", taken, count, changed);
			Config::UserSettings::RequestUpdate();
		}

		return taken;
	}
}
