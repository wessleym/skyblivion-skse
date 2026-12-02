#pragma once

// QuickLoot IE, Skyblivion edition (new file, 2026-11-25; QuickLoot IE 4.1.3 has no counterpart).
//
// Who QuickLoot says it is. As a plugin of its own it asked SKSE for its plugin name and version; inside
// Skyblivion.dll that answer is Skyblivion's, so the name and version it gives other mods, Papyrus and its
// logs are kept here.

#include <string_view>

namespace QuickLoot::Identity
{
	// The name other mods know it by (Better Third Person Selection's widget owner, the "disabled by" list).
	inline constexpr std::string_view kName = "QuickLootIE";

	// Upstream 4.1.3, Skyblivion edition 3 (.1 no ESP, .2 settings hand-over, .3 inside Skyblivion.dll).
	inline constexpr REL::Version kVersion{ 4, 1, 3, 3 };

	// SKSE log folder: <kLogName>.log and <kLogName>_Profiler.log.
	inline constexpr std::string_view kLogName = "SkyblivionQuickLoot";
}
