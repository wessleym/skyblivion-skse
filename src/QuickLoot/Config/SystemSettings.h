#pragma once

// Skyblivion edition, 2026-11-25: built into Skyblivion.dll (changed with the author's permission).
// The settings come from SkyblivionSKSE.ini [QuickLoot], through SetSource.

namespace QuickLoot::Config
{
	class SystemSettings
	{
	public:
		SystemSettings() = delete;
		~SystemSettings() = delete;
		SystemSettings(SystemSettings const&) = delete;
		SystemSettings(SystemSettings const&&) = delete;
		SystemSettings operator=(SystemSettings&) = delete;
		SystemSettings operator=(SystemSettings&&) = delete;

		static void Update(bool minimal = false);
		static void UpdateLogLevel(const json& config);
		static void UpdateMenuWhitelist(const json& config);
		static void UpdateContainerBlacklist(const json& config);

		static bool EnableProfiler() { return _enableProfiler; }
		static int ProfilerFlushInterval() { return _profilerFlushInterval; }
		static bool EnableMenuCaching() { return _enableMenuCaching; }
		static bool SuppressActivationPrompt() { return _suppressActivationPrompt; }
		static const std::vector<std::string>& GetMenuWhitelist() { return _menuWhitelist; }
		static const std::set<RE::FormID>& GetContainerBlacklist() { return _containerBlacklist; }
		static const json& GetSwfConfig() { return _swfConfig; }

		// Skyblivion edition, 2026-11-17: the "settings" object of the config file, read by
		// UserSettings in place of the MCM quest script. Null when the file or the object is missing,
		// which UserSettings treats as "all defaults".
		static const json& GetUserSettings() { return _userSettings; }

		// Skyblivion edition, 2026-11-25: where the settings come from. Skyblivion.dll hands over a function that
		// turns [QuickLoot] of SkyblivionSKSE.ini into the object QuickLootIE.json used to hold (same keys).
		using Source = json (*)();
		static void SetSource(Source source) { _source = source; }

		// [QuickLoot] Enabled; false leaves the loot menu out of the game entirely.
		static bool Enabled() { return _enabled; }

	private:
		static inline Source _source = nullptr;
		static inline bool _enabled = true;

		static inline bool _enableProfiler = false;
		static inline int _profilerFlushInterval = false;
		static inline bool _enableMenuCaching = true;
		static inline bool _suppressActivationPrompt = true;
		static inline std::vector<std::string> _menuWhitelist{};
		static inline std::set<RE::FormID> _containerBlacklist{};
		static inline json _swfConfig;
		static inline json _userSettings;
	};
}
