#pragma once

// Skyblivion edition, 2026-11-17 (new file; QuickLoot IE 4.1.3 has no counterpart).
//
// The user settings as plain data, and the reader that fills them from the "settings" object of
// Data\SKSE\Plugins\QuickLootIE.json. Upstream kept these values as properties of its MCM quest
// script; see UserSettings.cpp.
//
// Header-only and free of game headers on purpose: tools\test_settings.cpp compiles this same file
// into a small program and checks it, since the plugin itself only runs inside the game.

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <format>
#include <functional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include <nlohmann/json.hpp>

#include "SortingPresets.h"

namespace QuickLoot::Config::Settings
{
	// Defaults: the property defaults of QuickLootIEMCM.psc 4.1.3, which are the values a new game
	// on the Skyblivion build runs with (workspace README.md, "Settings"), but for two keys: Take All
	// is Q and Transfer (the menu's "Search") is R, as Scott asked on 2026-11-17 and as the Skyblivion
	// settings menu lists them. The MCM had them the other way round.
	struct Values
	{
		// General > Behavior
		bool showInCombat = true;
		bool showWhenEmpty = false;
		bool showWhenSneaking = true;
		bool showWhenUnlocked = true;
		bool showInThirdPerson = true;
		bool showWhenMounted = false;
		bool enableForContainers = true;
		bool enableForCorpses = true;
		bool enableForAnimals = true;
		bool enableForDragons = true;
		bool breakInvisibility = true;
		bool playScrollSound = true;

		// Display > Window
		int windowOffsetX = 100;
		int windowOffsetY = -200;
		float windowScale = 1.0f;
		int windowAnchor = 0;  // AnchorPoint::kTopLeft
		int windowMinLines = 0;
		int windowMaxLines = 7;
		float windowOpacityNormal = 1.0f;
		float windowOpacityEmpty = 0.3f;

		// Display > Icons
		bool showIconItem = true;
		bool showIconBest = false;  // disabled by default due to performance concerns
		bool showIconRead = true;
		bool showIconStolen = true;
		bool showIconEnchanted = true;
		bool showIconEnchantedKnown = true;
		bool showIconEnchantedSpecial = true;

		// Display > Info columns
		std::vector<std::string> infoColumns{ "value", "weight", "valuePerWeight" };

		// Sorting
		std::vector<std::string> sortRulesActive = std::vector<std::string>(SortingPresets_Default.begin(), SortingPresets_Default.end());

		// Controls (SKSE key codes: DirectInput scan codes, 256+ mouse, 266+ gamepad, -1 unbound)
		int keybindingUse = 18;       // E
		int keybindingTake = 18;      // E
		int keybindingTakeAll = 16;   // Q
		int keybindingTransfer = 19;  // R
		int keybindingDisable = -1;
		int keybindingEnable = -1;

		int keybindingUseModifier = 42;  // Left Shift
		int keybindingTakeModifier = -1;
		int keybindingTakeAllModifier = -1;
		int keybindingTransferModifier = -1;
		int keybindingDisableModifier = -1;
		int keybindingEnableModifier = -1;

		int keybindingUseGamepad = 279;       // Y
		int keybindingTakeGamepad = 276;      // A
		int keybindingTakeAllGamepad = 278;   // X
		int keybindingTransferGamepad = 271;  // Back
		int keybindingDisableGamepad = -1;
		int keybindingEnableGamepad = -1;

		int keybindingUseGamepadModifier = -1;
		int keybindingTakeGamepadModifier = -1;
		int keybindingTakeAllGamepadModifier = -1;
		int keybindingTransferGamepadModifier = -1;
		int keybindingDisableGamepadModifier = -1;
		int keybindingEnableGamepadModifier = -1;

		// Compatibility > Artifact icons (Legacy of the Dragonborn; inert without it)
		bool showIconArtifactNew = true;
		bool showIconArtifactCarried = true;
		bool showIconArtifactDisplayed = true;

		// Compatibility > Completionist icons (inert without it)
		bool showIconCompletionistNeeded = true;
		bool showIconCompletionistCollected = true;
		bool showIconCompletionistDisplayed = true;
		bool showIconCompletionistOccupied = true;
		bool showIconCompletionistDisplayable = true;
	};

	// What the reader needs from its surroundings: whether a sort rule exists (the plugin asks the
	// loot menu's rule table), and somewhere to put its remarks (the plugin's log).
	struct Environment
	{
		std::function<bool(const std::string&)> isSortRule;
		std::function<void(const std::string&)> warn;
		std::function<void(const std::string&)> info;
	};

	inline constexpr std::string_view SORT_RULE_PREFIX = "$qlie_SortRule_";

	inline constexpr std::array ANCHOR_NAMES = {
		"topleft",
		"centerleft",
		"bottomleft",
		"topcenter",
		"center",
		"bottomcenter",
		"topright",
		"centerright",
		"bottomright",
	};

	inline constexpr std::array INFO_COLUMN_NAMES = {
		"value",
		"weight",
		"valuePerWeight",
	};

	namespace detail
	{
		// "Top Left", "top_left" and "TopLeft" all read as "topleft".
		inline std::string Squash(std::string_view text)
		{
			std::string result;
			result.reserve(text.size());

			for (const char c : text) {
				if (std::isalnum(static_cast<unsigned char>(c))) {
					result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
				}
			}

			return result;
		}

		// Reads the object key by key. A key that is missing keeps the compiled default, a key of the
		// wrong type is reported and keeps the default, a number out of range is reported and
		// clamped, and a key nobody asked for is reported at the end, which catches spelling mistakes.
		class Reader
		{
		public:
			Reader(const nlohmann::json& object, const Environment& environment) :
				_object(object), _environment(environment) {}

			void Bool(const char* key, bool& value)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (element->is_boolean()) {
					value = element->get<bool>();
				} else if (element->is_number()) {
					// The MCM export writes its switches as 0 / 1.
					value = element->get<double>() != 0.0;
				} else {
					Reject(key, "true or false");
					return;
				}

				_applied++;
			}

			void Int(const char* key, int& value, int min, int max)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (!element->is_number()) {
					Reject(key, "a whole number");
					return;
				}

				value = Clamp(key, element->get<double>(), min, max);
				_applied++;
			}

			void Float(const char* key, float& value, float min, float max)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (!element->is_number()) {
					Reject(key, "a number");
					return;
				}

				value = Clamp(key, element->get<double>(), min, max);
				_applied++;
			}

			void Key(const char* key, int& value)
			{
				Int(key, value, -1, 65534);

				// 0 is "no key" to the game as well: anything below 1 leaves the action unbound.
				if (value < 1) {
					value = -1;
				}
			}

			void Anchor(const char* key, int& value)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (element->is_number()) {
					value = Clamp(key, element->get<double>(), 0, static_cast<int>(ANCHOR_NAMES.size()) - 1);
					_applied++;
					return;
				}

				if (element->is_string()) {
					const auto name = Squash(element->get<std::string>());
					const auto it = std::ranges::find_if(ANCHOR_NAMES, [&](const char* known) {
						return name == known;
					});

					if (it != ANCHOR_NAMES.end()) {
						value = static_cast<int>(it - ANCHOR_NAMES.begin());
						_applied++;
						return;
					}
				}

				Reject(key, "one of TopLeft, CenterLeft, BottomLeft, TopCenter, Center, BottomCenter, TopRight, CenterRight, BottomRight (or 0 to 8)");
			}

			void InfoColumns(const char* key, std::vector<std::string>& value)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (!element->is_array()) {
					Reject(key, "a list of column names");
					return;
				}

				std::vector<std::string> columns{};

				for (const auto& entry : *element) {
					const auto name = entry.is_string() ? entry.get<std::string>() : entry.dump();
					const auto wanted = Squash(name);
					const auto it = std::ranges::find_if(INFO_COLUMN_NAMES, [&](const char* known) {
						return wanted == Squash(known);
					});

					if (it == INFO_COLUMN_NAMES.end()) {
						Warn(std::format("Setting {}: {} is not a column (value, weight, valuePerWeight). Skipped.", key, name));
						continue;
					}

					if (std::ranges::find(columns, std::string(*it)) == columns.end()) {
						columns.emplace_back(*it);
					}
				}

				// An empty list is a valid choice: no info columns.
				value = std::move(columns);
				_applied++;
			}

			void SortRules(const char* key, std::vector<std::string>& value)
			{
				const auto* element = Find(key);
				if (!element) {
					return;
				}

				if (!element->is_array()) {
					Reject(key, "a list of rule names");
					return;
				}

				std::vector<std::string> rules{};

				for (const auto& entry : *element) {
					auto name = entry.is_string() ? entry.get<std::string>() : entry.dump();

					// "Gold" and "$qlie_SortRule_Gold" are the same rule.
					if (!name.starts_with('$')) {
						name.insert(0, SORT_RULE_PREFIX);
					}

					if (_environment.isSortRule && !_environment.isSortRule(name)) {
						Warn(std::format("Setting {}: {} is not a sort rule. Skipped.", key, name));
						continue;
					}

					if (std::ranges::find(rules, name) == rules.end()) {
						rules.push_back(std::move(name));
					}
				}

				// The MCM treated an empty list as "not set up yet" and filled in the default order.
				if (rules.empty()) {
					if (_environment.info) {
						_environment.info(std::format("Setting {} names no rule. Keeping the default order.", key));
					}
					return;
				}

				value = std::move(rules);
				_applied++;
			}

			// Reports the keys nobody read, and says how many settings were taken from the object.
			int Finish()
			{
				if (_object.is_object()) {
					for (auto it = _object.begin(); it != _object.end(); ++it) {
						if (!_known.contains(it.key())) {
							Warn(std::format("Setting {} is not one QuickLoot IE knows. Ignored (check the spelling).", it.key()));
						}
					}
				} else if (!_object.is_null()) {
					Warn("\"settings\" is not an object. Using the defaults for everything.");
				}

				return _applied;
			}

		private:
			const nlohmann::json* Find(const char* key)
			{
				_known.insert(key);

				if (!_object.is_object()) {
					return nullptr;
				}

				const auto it = _object.find(key);
				return it != _object.end() && !it->is_null() ? std::addressof(*it) : nullptr;
			}

			void Warn(const std::string& message) const
			{
				if (_environment.warn) {
					_environment.warn(message);
				}
			}

			void Reject(const char* key, const char* expected) const
			{
				Warn(std::format("Setting {} should be {}. Keeping the default.", key, expected));
			}

			// Numbers arrive as double so that 7.0 and 7 are the same thing and a huge value cannot
			// wrap around; whole-number settings are rounded.
			template <typename T>
			T Clamp(const char* key, double value, T min, T max) const
			{
				if (!(value >= static_cast<double>(min) && value <= static_cast<double>(max))) {
					const T clamped = value < static_cast<double>(min) ? min : max;  // NaN goes to max, harmlessly
					Warn(std::format("Setting {} is {}, outside {} to {}. Using {}.", key, value, min, max, clamped));
					return clamped;
				}

				if constexpr (std::is_integral_v<T>) {
					return static_cast<T>(std::lround(value));
				} else {
					return static_cast<T>(value);
				}
			}

			const nlohmann::json& _object;
			const Environment& _environment;
			std::set<std::string> _known{};
			int _applied = 0;
		};
	}

	// Fills `values` (which should start out as the defaults) from the "settings" object. Returns how
	// many settings were taken from it. A null or missing object is fine: everything stays default.
	inline int Read(const nlohmann::json& object, Values& values, const Environment& environment)
	{
		detail::Reader reader{ object, environment };

		// General > Behavior
		reader.Bool("ShowInCombat", values.showInCombat);
		reader.Bool("ShowWhenEmpty", values.showWhenEmpty);
		reader.Bool("ShowWhenSneaking", values.showWhenSneaking);
		reader.Bool("ShowWhenUnlocked", values.showWhenUnlocked);
		reader.Bool("ShowInThirdPerson", values.showInThirdPerson);
		reader.Bool("ShowWhenMounted", values.showWhenMounted);
		reader.Bool("EnableForContainers", values.enableForContainers);
		reader.Bool("EnableForCorpses", values.enableForCorpses);
		reader.Bool("EnableForAnimals", values.enableForAnimals);
		reader.Bool("EnableForDragons", values.enableForDragons);
		reader.Bool("BreakInvisibility", values.breakInvisibility);
		reader.Bool("PlayScrollSound", values.playScrollSound);

		// Display > Window (the ranges are the MCM sliders')
		reader.Int("WindowOffsetX", values.windowOffsetX, -960, 960);
		reader.Int("WindowOffsetY", values.windowOffsetY, -540, 540);
		reader.Float("WindowScale", values.windowScale, 0.1f, 3.0f);
		reader.Anchor("WindowAnchor", values.windowAnchor);
		reader.Int("WindowMinLines", values.windowMinLines, 0, 25);
		reader.Int("WindowMaxLines", values.windowMaxLines, 1, 25);
		reader.Float("WindowOpacityNormal", values.windowOpacityNormal, 0.1f, 1.0f);
		reader.Float("WindowOpacityEmpty", values.windowOpacityEmpty, 0.1f, 1.0f);

		if (values.windowMaxLines < values.windowMinLines) {
			if (environment.warn) {
				environment.warn(std::format("WindowMaxLines ({}) is below WindowMinLines ({}). Using {} for both.",
					values.windowMaxLines, values.windowMinLines, values.windowMinLines));
			}
			values.windowMaxLines = values.windowMinLines;
		}

		// Display > Icons
		reader.Bool("ShowIconItem", values.showIconItem);
		reader.Bool("ShowIconBest", values.showIconBest);
		reader.Bool("ShowIconRead", values.showIconRead);
		reader.Bool("ShowIconStolen", values.showIconStolen);
		reader.Bool("ShowIconEnchanted", values.showIconEnchanted);
		reader.Bool("ShowIconEnchantedKnown", values.showIconEnchantedKnown);
		reader.Bool("ShowIconEnchantedSpecial", values.showIconEnchantedSpecial);

		// Display > Info columns
		reader.InfoColumns("InfoColumns", values.infoColumns);

		// Sorting
		reader.SortRules("SortRulesActive", values.sortRulesActive);

		// Controls
		reader.Key("KeybindingUse", values.keybindingUse);
		reader.Key("KeybindingTake", values.keybindingTake);
		reader.Key("KeybindingTakeAll", values.keybindingTakeAll);
		reader.Key("KeybindingTransfer", values.keybindingTransfer);
		reader.Key("KeybindingDisable", values.keybindingDisable);
		reader.Key("KeybindingEnable", values.keybindingEnable);

		reader.Key("KeybindingUseModifier", values.keybindingUseModifier);
		reader.Key("KeybindingTakeModifier", values.keybindingTakeModifier);
		reader.Key("KeybindingTakeAllModifier", values.keybindingTakeAllModifier);
		reader.Key("KeybindingTransferModifier", values.keybindingTransferModifier);
		reader.Key("KeybindingDisableModifier", values.keybindingDisableModifier);
		reader.Key("KeybindingEnableModifier", values.keybindingEnableModifier);

		reader.Key("KeybindingUseGamepad", values.keybindingUseGamepad);
		reader.Key("KeybindingTakeGamepad", values.keybindingTakeGamepad);
		reader.Key("KeybindingTakeAllGamepad", values.keybindingTakeAllGamepad);
		reader.Key("KeybindingTransferGamepad", values.keybindingTransferGamepad);
		reader.Key("KeybindingDisableGamepad", values.keybindingDisableGamepad);
		reader.Key("KeybindingEnableGamepad", values.keybindingEnableGamepad);

		reader.Key("KeybindingUseGamepadModifier", values.keybindingUseGamepadModifier);
		reader.Key("KeybindingTakeGamepadModifier", values.keybindingTakeGamepadModifier);
		reader.Key("KeybindingTakeAllGamepadModifier", values.keybindingTakeAllGamepadModifier);
		reader.Key("KeybindingTransferGamepadModifier", values.keybindingTransferGamepadModifier);
		reader.Key("KeybindingDisableGamepadModifier", values.keybindingDisableGamepadModifier);
		reader.Key("KeybindingEnableGamepadModifier", values.keybindingEnableGamepadModifier);

		// Written by the MCM export next to the key codes; it says nothing we need.
		int keybindingNewFormat = 1;
		reader.Int("KeybindingNewFormat", keybindingNewFormat, 0, 1);

		// Compatibility
		reader.Bool("ShowIconArtifactNew", values.showIconArtifactNew);
		reader.Bool("ShowIconArtifactCarried", values.showIconArtifactCarried);
		reader.Bool("ShowIconArtifactDisplayed", values.showIconArtifactDisplayed);

		reader.Bool("ShowIconCompletionistNeeded", values.showIconCompletionistNeeded);
		reader.Bool("ShowIconCompletionistCollected", values.showIconCompletionistCollected);
		reader.Bool("ShowIconCompletionistDisplayed", values.showIconCompletionistDisplayed);
		reader.Bool("ShowIconCompletionistOccupied", values.showIconCompletionistOccupied);
		reader.Bool("ShowIconCompletionistDisplayable", values.showIconCompletionistDisplayable);

		return reader.Finish();
	}

	// A setting handed over at run time (Config/SettingsLink.h) is named as in the file, or as the MCM
	// script's property was: "QLIE_ShowInCombat" and "ShowInCombat" are the same setting.
	inline constexpr std::string_view LEGACY_NAME_PREFIX = "QLIE_";

	inline std::string PlainName(std::string_view name)
	{
		if (name.starts_with(LEGACY_NAME_PREFIX)) {
			name.remove_prefix(LEGACY_NAME_PREFIX.size());
		}

		return std::string(name);
	}

	// Whether `name` is a setting that a plain number can fill: every switch, number, key and the
	// anchor; not the two lists. Answered by the reader itself, on a scratch copy, so this can never
	// disagree with what Read would do with the same pair.
	inline bool TakesNumber(const std::string& name, double value)
	{
		if (!std::isfinite(value)) {
			return false;
		}

		Values scratch{};
		nlohmann::json one = nlohmann::json::object();
		one[name] = value;

		return Read(one, scratch, Environment{}) == 1;
	}

	// Every value on one line, for the log and for the test.
	inline std::string Describe(const Values& v)
	{
		const auto join = [](const std::vector<std::string>& items) {
			std::string text;
			for (const auto& item : items) {
				if (!text.empty()) {
					text += ',';
				}
				text += item.starts_with(SORT_RULE_PREFIX) ? item.substr(SORT_RULE_PREFIX.size()) : item;
			}
			return text;
		};

		return std::format(
			"ShowInCombat={} ShowWhenEmpty={} ShowWhenSneaking={} ShowWhenUnlocked={} ShowInThirdPerson={} ShowWhenMounted={} "
			"EnableForContainers={} EnableForCorpses={} EnableForAnimals={} EnableForDragons={} BreakInvisibility={} PlayScrollSound={} "
			"WindowAnchor={} WindowOffset={}/{} WindowScale={} WindowLines={}-{} WindowOpacity={}/{} "
			"Icons(item={} best={} read={} stolen={} enchanted={} known={} special={}) "
			"InfoColumns=[{}] SortRules=[{}] "
			"Keys(use={}+{} take={}+{} takeAll={}+{} transfer={}+{} disable={}+{} enable={}+{}) "
			"Gamepad(use={}+{} take={}+{} takeAll={}+{} transfer={}+{} disable={}+{} enable={}+{}) "
			"Artifact(new={} carried={} displayed={}) "
			"Completionist(needed={} collected={} displayed={} occupied={} displayable={})",
			v.showInCombat, v.showWhenEmpty, v.showWhenSneaking, v.showWhenUnlocked, v.showInThirdPerson, v.showWhenMounted,
			v.enableForContainers, v.enableForCorpses, v.enableForAnimals, v.enableForDragons, v.breakInvisibility, v.playScrollSound,
			v.windowAnchor, v.windowOffsetX, v.windowOffsetY, v.windowScale, v.windowMinLines, v.windowMaxLines, v.windowOpacityNormal, v.windowOpacityEmpty,
			v.showIconItem, v.showIconBest, v.showIconRead, v.showIconStolen, v.showIconEnchanted, v.showIconEnchantedKnown, v.showIconEnchantedSpecial,
			join(v.infoColumns), join(v.sortRulesActive),
			v.keybindingUseModifier, v.keybindingUse, v.keybindingTakeModifier, v.keybindingTake, v.keybindingTakeAllModifier, v.keybindingTakeAll,
			v.keybindingTransferModifier, v.keybindingTransfer, v.keybindingDisableModifier, v.keybindingDisable, v.keybindingEnableModifier, v.keybindingEnable,
			v.keybindingUseGamepadModifier, v.keybindingUseGamepad, v.keybindingTakeGamepadModifier, v.keybindingTakeGamepad,
			v.keybindingTakeAllGamepadModifier, v.keybindingTakeAllGamepad, v.keybindingTransferGamepadModifier, v.keybindingTransferGamepad,
			v.keybindingDisableGamepadModifier, v.keybindingDisableGamepad, v.keybindingEnableGamepadModifier, v.keybindingEnableGamepad,
			v.showIconArtifactNew, v.showIconArtifactCarried, v.showIconArtifactDisplayed,
			v.showIconCompletionistNeeded, v.showIconCompletionistCollected, v.showIconCompletionistDisplayed, v.showIconCompletionistOccupied,
			v.showIconCompletionistDisplayable);
	}
}
