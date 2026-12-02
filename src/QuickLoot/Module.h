#pragma once

// QuickLoot IE, Skyblivion edition, inside Skyblivion.dll (new file, 2026-11-25; it takes the place of
// upstream's XSEPlugin.cpp, which was the plugin's SKSE entry point).
//
// The loot menu used to be a plugin of its own, QuickLootIE.dll. It is now part of Skyblivion.dll: the plugin
// calls Load at plugin load and passes on its SKSE messages, and QuickLoot does what its own entry point did.
// This header is the whole of what the rest of the plugin sees of it: it needs nothing but SKSE and nlohmann.
//
// One rule decides whether it runs: [QuickLoot] Enabled in SkyblivionSKSE.ini (default true), and no
// QuickLootIE.dll loaded beside it. If another QuickLoot is installed, that one keeps the loot menu and this
// one installs nothing, so the game never has two of them hooked in at once.

#include <cstdint>
#include <string_view>

#include <nlohmann/json.hpp>

namespace QuickLoot::Module
{
	// The settings, as the object QuickLootIE.json used to hold: the top-level keys (logLevel,
	// enableMenuCaching, menuWhitelist...), "settings" (what the MCM held) and "enabled". Called at plugin load,
	// at kDataLoaded and whenever the journal closes, always on the main thread.
	using SettingsSource = nlohmann::json (*)();

	// Plugin load, after SkyblivionSKSE.ini has been read: opens SkyblivionQuickLoot.log and reads the settings.
	void Load(SettingsSource a_source);

	// Every SKSE message the plugin receives. kPostLoad decides whether QuickLoot runs (see above);
	// kDataLoaded installs it; kPostLoadGame and kNewGame apply the settings again.
	void OnMessage(const SKSE::MessagingInterface::Message* a_message);

	// True once kPostLoad has decided QuickLoot runs here (and while it does).
	[[nodiscard]] bool IsRunning();

	// One line for Skyblivion.log: whether it runs, and if not why.
	[[nodiscard]] std::string_view Describe();

	// A setting handed over by name and number. The same layout as QuickLootIESetting, which an outside
	// QuickLootIE.dll (Skyblivion edition 4.1.3.2) takes through its export QuickLootIE_ApplySettings.
	struct Setting
	{
		const char* name;
		double      value;
	};

	// The settings menu's way in. Names as the keys of the settings (with or without the MCM's QLIE_ prefix),
	// values as numbers: switches 0 / 1, keys as SKSE key codes, -1 for none. Returns how many were taken. A
	// value handed over wins over SkyblivionSKSE.ini until the game closes. Any thread; values that come
	// before kDataLoaded are kept for the first settings pass. Takes nothing when QuickLoot is not running.
	std::uint32_t ApplySettings(const Setting* a_settings, std::uint32_t a_count);
}
