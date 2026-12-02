#pragma once

// Skyblivion edition, 2026-11-17: these lists used to live in Config/Papyrus.h, where only the MCM
// script asked for them. The default list is now also the default of the "SortRulesActive" setting
// (Config/UserSettings.cpp), so it has a header of its own.

#include <array>

namespace QuickLoot::Config
{
	//These are just examples, we should localise these for the MCM e.g "The Goblin" would be "$qlie_preset_goblin"
	constexpr std::array SortingPresets = {
		"Select Preset...",  //Mandatory Entry
		"Default Preset",
		"The Goblin",
		//Add more as you see fit.
	};

	constexpr std::array SortingPresets_Default = {
		"$qlie_SortRule_Gold",
		"$qlie_SortRule_Gems",
		"$qlie_SortRule_SoulGems",
		"$qlie_SortRule_Lockpicks",
		"$qlie_SortRule_OresIngots",
		"$qlie_SortRule_Potions",
		"$qlie_SortRule_FoodDrinks",
		"$qlie_SortRule_Books",
		"$qlie_SortRule_Notes",
		"$qlie_SortRule_Scrolls",
		"$qlie_SortRule_Weapons",
		"$qlie_SortRule_ArrowsBolts",
		"$qlie_SortRule_Armors",
		"$qlie_SortRule_Clothes",
		"$qlie_SortRule_Jewelry",
		"$qlie_SortRule_Weightless",
		"$qlie_SortRule_ByWeight",
		"$qlie_SortRule_ByValue",
		"$qlie_SortRule_ByV/W",
		"$qlie_SortRule_ByName",
		"$qlie_SortRule_ArtifactNeeded",
		"$qlie_SortRule_CompletionistNeeded",
	};

	constexpr std::array SortingPresets_Goblin = {
		"$qlie_SortRule_Gold",

		"$qlie_SortRule_CompletionistNeeded",
		"$qlie_SortRule_ArtifactNeeded",

		"$qlie_SortRule_Jewelry",
		"$qlie_SortRule_Gems",
		"$qlie_SortRule_SoulGems",

		"$qlie_SortRule_Weightless",

		"$qlie_SortRule_ByName",
	};
}
