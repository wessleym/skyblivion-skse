#pragma once

#include <nlohmann/json.hpp>

namespace Settings::QuickLootIni
{
	//The loot menu's settings ([QuickLoot] and [QuickLoot.*] in SkyblivionSKSE.ini) in the shape QuickLoot reads
	//them: the object its own file, QuickLootIE.json, held before it was built into this plugin. The INI keys are
	//that file's keys, so values carry over one for one:
	//
	//  [QuickLoot]                  Enabled, LogLevel, LogFlush, LogEvents, EnableMenuCaching, SuppressActivationPrompt,
	//                               EnableProfiler, ProfilerFlushInterval, MenuWhitelist, ContainerBlacklist
	//                               ->  top level (enabled, logLevel, ..., menuWhitelist, containerBlacklist)
	//  [QuickLoot.Show] .Window .Icons .Columns .Sorting .Keys .GamepadKeys .OtherMods
	//                               the loot menu's options  ->  "settings", key as written
	//  [QuickLoot.SwfOverrides]     <movie path> = <JSON value>  ->  swfConfig.overrides
	//
	//Lists (MenuWhitelist, ContainerBlacklist, InfoColumns, SortRulesActive) are comma-separated; "Key =" with
	//nothing after it is an empty list.
	//
	//Values: true / false, whole and decimal numbers become JSON booleans and numbers, anything else a string.
	//A key QuickLoot does not know is named in SkyblivionQuickLoot.log; a section or [QuickLoot] key this
	//reader does not know is named in Skyblivion.log.
	//
	//Reads the file again first if it changed on disk (PluginIni::Refresh), so QuickLoot, which asks at plugin
	//load, at kDataLoaded and every time the journal closes, picks up an edit without a restart. Main thread.
	[[nodiscard]] nlohmann::json Read();
}
