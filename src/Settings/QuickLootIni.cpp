#include "Settings/QuickLootIni.h"

#include "Platform/IniFile.h"
#include "Platform/PluginIni.h"
#include "Platform/Text.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace Settings::QuickLootIni
{
	namespace
	{
		constexpr std::string_view kFeature = "QuickLoot";

		//[QuickLoot]: INI key, the key QuickLootIE.json had at its top level, and whether it is a list of names.
		struct TopLevelKey
		{
			std::string_view ini;
			std::string_view json;
			bool             list;
		};
		constexpr std::array<TopLevelKey, 10> kTopLevel{ {
			{ "Enabled", "enabled", false },
			{ "LogLevel", "logLevel", false },
			{ "LogFlush", "logFlush", false },
			{ "LogEvents", "logEvents", false },
			{ "EnableMenuCaching", "enableMenuCaching", false },
			{ "SuppressActivationPrompt", "suppressActivationPrompt", false },
			{ "EnableProfiler", "enableProfiler", false },
			{ "ProfilerFlushInterval", "profilerFlushInterval", false },
			{ "MenuWhitelist", "menuWhitelist", true },
			{ "ContainerBlacklist", "containerBlacklist", true },
		} };

		//Groups whose keys are the loot menu's options (the "settings" object). The grouping is for the reader of
		//the file only: QuickLoot finds each key by its name, whichever of these groups it stands in.
		constexpr std::array<std::string_view, 8> kOptionGroups{ "Show", "Window", "Icons", "Columns", "Sorting", "Keys",
			"GamepadKeys", "OtherMods" };

		//Options that are lists of names.
		constexpr std::array<std::string_view, 2> kListOptions{ "InfoColumns", "SortRulesActive" };

		constexpr std::string_view kSwfOverrides = "SwfOverrides";

		bool IsOneOf(std::string_view a_name, const auto& a_names)
		{
			return std::ranges::any_of(a_names, [&](std::string_view n) { return Text::IEquals(n, a_name); });
		}

		const TopLevelKey* TopLevel(std::string_view a_key)
		{
			const auto it = std::ranges::find_if(kTopLevel, [&](const TopLevelKey& k) { return Text::IEquals(k.ini, a_key); });
			return it == kTopLevel.end() ? nullptr : &*it;
		}

		//true / false, a whole number, a decimal number, else the text itself.
		nlohmann::json Value(std::string_view a_text)
		{
			const auto text = Text::Trim(a_text);
			const auto lower = Text::Lower(text);
			if (lower == "true") {
				return true;
			}
			if (lower == "false") {
				return false;
			}
			if (std::int64_t whole = 0; Text::Parse(text, whole)) {
				return whole;
			}
			if (double number = 0.0; Text::Parse(text, number)) {
				return number;
			}
			return text;
		}

		//Adds the comma-separated names of a_text to the array a_list (made an array if it is not one yet, so that
		//"Key =" with nothing after it gives an empty list). A key that repeats adds to the same list.
		void Append(nlohmann::json& a_list, std::string_view a_text)
		{
			if (!a_list.is_array()) {
				a_list = nlohmann::json::array();
			}
			for (auto& name : Text::Split(a_text, ',')) {
				a_list.push_back(std::move(name));
			}
		}

		//A JSON value as written, else the text as a string.
		nlohmann::json JsonValue(std::string_view a_text)
		{
			const auto text = Text::Trim(a_text);
			auto parsed = nlohmann::json::parse(text, nullptr, false);
			return parsed.is_discarded() ? nlohmann::json(text) : parsed;
		}
	}

	nlohmann::json Read()
	{
		PluginIni::Refresh();

		auto result = nlohmann::json::object();
		auto& options = result["settings"] = nlohmann::json::object();
		//The menu is handed swfConfig as it stands; QuickLootIE.json always had this object, so it is always here.
		result["swfConfig"]["overrides"] = nlohmann::json::object();
		std::uint32_t values = 0;

		PluginIni::Read(
			kFeature,
			[&](const IniFile::Entry& a_header) {
				const auto& group = a_header.section;
				if (!group.empty() && !IsOneOf(group, kOptionGroups) && !Text::IEquals(group, kSwfOverrides)) {
					Log::WARN("QuickLoot: {} line {}: [{}.{}] is not a QuickLoot section - ignored", PluginIni::kFileName,
						a_header.line, kFeature, group);
				}
			},
			[&](const IniFile::Entry& a_entry) {
				const auto& group = a_entry.section;
				const auto& key = a_entry.key;

				if (group.empty()) {
					if (const auto* top = TopLevel(key)) {
						auto& value = result[std::string(top->json)];
						if (top->list) {
							Append(value, a_entry.value);
						} else {
							value = Value(a_entry.value);
						}
						++values;
					} else {
						Log::WARN("QuickLoot: {} line {}: [{}] has no key '{}' - ignored", PluginIni::kFileName, a_entry.line,
							kFeature, key);
					}
				} else if (IsOneOf(group, kOptionGroups)) {
					if (IsOneOf(key, kListOptions)) {
						Append(options[key], a_entry.value);
					} else {
						options[key] = Value(a_entry.value);
					}
					++values;
				} else if (Text::IEquals(group, kSwfOverrides)) {
					result["swfConfig"]["overrides"][key] = JsonValue(a_entry.value);
					++values;
				}
			});

		//Once per reading of the file, not once per journal close.
		static std::uint32_t s_reported = 0;
		if (s_reported != PluginIni::Generation()) {
			s_reported = PluginIni::Generation();
			Log::INFO("QuickLoot: {} value(s) from {} (what each one does to the loot menu: SkyblivionQuickLoot.log)", values,
				PluginIni::Where(kFeature));
		}
		return result;
	}
}
