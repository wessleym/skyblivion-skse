#include "SystemSettings.h"

// Skyblivion edition, 2026-11-25: built into Skyblivion.dll (changed with the author's permission).
// Reads the object Skyblivion.dll makes from SkyblivionSKSE.ini [QuickLoot] instead of opening
// QuickLootIE.json; the log level applies to SkyblivionQuickLoot.log only.

#include "Util/FormUtil.h"
#include "MenuVisibilityManager.h"

namespace QuickLoot::Config
{
	std::vector<std::string> LoadStringArray(const json& config, const char* key)
	{
		std::vector<std::string> vec{};

		if (!config.contains(key)) {
			logger::warn("Config key {} does not exist", key);
			return vec;
		}

		const auto array = config.at(key);

		if (!array.is_array()) {
			logger::warn("Config key {} is not an array", key);
			return vec;
		}

		for (auto& element : array) {
			if (!element.is_string()) {
				logger::warn("Config key {} contains non-string elements", key);
				continue;
			}

			vec.push_back(element.get<std::string>());
		}

		return vec;
	}

	void SystemSettings::Update(bool minimal)
	{
		// The object QuickLootIE.json used to hold, made by Skyblivion.dll from SkyblivionSKSE.ini [QuickLoot].
		// A missing file, section or key is a missing key here, and every reader below has a default for it.
		json config = _source ? _source() : json::object();
		if (!config.is_object()) {
			config = json::object();
		}

		_enabled = config.value("enabled", true);

		_enableProfiler = config.value("enableProfiler", false);
		_profilerFlushInterval = config.value("profilerFlushInterval", 1000);

		_enableMenuCaching = config.value("enableMenuCaching", true);
		_suppressActivationPrompt = config.value("suppressActivationPrompt", true);

		_swfConfig = config["swfConfig"];

		// Skyblivion edition, 2026-11-17: the user settings the MCM used to hold (see UserSettings.cpp).
		if (config.is_object() && config.contains("settings") && config["settings"].is_object()) {
			_userSettings = config["settings"];
		} else {
			_userSettings = json{};
		}

		if (minimal) {
			return;
		}

		UpdateLogLevel(config);
		UpdateMenuWhitelist(config);
		UpdateContainerBlacklist(config);
	}

	void SystemSettings::UpdateLogLevel(const json& config)
	{
		const auto logLevel = config.value("logLevel", "info");
		const auto flushLevel = config.value("logFlush", logLevel);
		const auto logEvents = config.value("logEvents", false);

		QuickLoot::MenuVisibilityManager::LOG_EVENTS = logEvents;
		QuickLoot::Log::Get().set_level(spdlog::level::from_str(logLevel));
		QuickLoot::Log::Get().flush_on(spdlog::level::from_str(flushLevel));
	}

	void SystemSettings::UpdateMenuWhitelist(const json& config)
	{
		_menuWhitelist = LoadStringArray(config, "menuWhitelist");
	}

	void SystemSettings::UpdateContainerBlacklist(const json& config)
	{
		const auto blacklist = LoadStringArray(config, "containerBlacklist");

		std::set<RE::FormID> ids{};

		for (auto identifier : blacklist) {
			ids.insert(Util::FormUtil::ParseFormID(identifier));
		}

		_containerBlacklist.swap(ids);
	}
}
