#include "UserSettings.h"

// Skyblivion edition, 2026-11-17 (changed from QuickLoot IE 4.1.3 with the author's permission).
//
// Upstream read every value below from a property of the MCM quest script (QuickLootIEMCM, on form
// 000001 of the mod's own plugin file), through Config/Papyrus. With no quest, or before the script
// had called in, all of them were zero: the loot menu was switched off for containers and corpses
// alike and no key was bound. Here the values are plain data with the MCM's defaults compiled in,
// optionally overridden by the "settings" object of Data\SKSE\Plugins\QuickLootIE.json. No form, script
// or plugin file is asked for anything, so there is nothing whose absence could switch a feature off.
//
// The JSON keys are the names the MCM used in its exported DefaultConfig.json (the property name
// without its prefix), so an exported MCM profile can be pasted in as it is.
//
// Another plugin can hand values over while the game runs (Config/SettingsLink.cpp; the Skyblivion
// settings menu does). Those are kept here as a second layer that is read after the file, so the
// order is: built-in default, then the file, then what was handed over.

#include "Behaviors/LockpickActivation.h"
#include "Config/SettingsData.h"
#include "Config/SystemSettings.h"
#include "Input/InputManager.h"
#include "LootMenu.h"

namespace QuickLoot::Config
{
	namespace
	{
		// The values, their defaults and the reader are in SettingsData.h.
		Settings::Values _values{};

		// The layer handed over by other plugins, as an object of the same shape as the file's
		// "settings". Written from whichever thread the other plugin calls on, read on the main thread.
		std::mutex _overridesLock{};
		nlohmann::json _overrides = nlohmann::json::object();

		// Set by the first Update (kDataLoaded, once hooks and observers exist). Before that a
		// handed-over value is only recorded; that first Update picks it up.
		std::atomic_bool _ready = false;
		std::atomic_bool _updateQueued = false;

		void Load()
		{
			const Settings::Environment environment{
				.isSortRule = [](const std::string& name) { return LootMenu::GetAvailableSortRules().contains(name); },
				.warn = [](const std::string& message) { logger::warn("{}", message); },
				.info = [](const std::string& message) { logger::info("{}", message); },
			};

			// Start from the defaults every time, so a key removed from the file goes back to its default.
			Settings::Values values{};
			const int applied = Settings::Read(SystemSettings::GetUserSettings(), values, environment);

			nlohmann::json overrides{};
			{
				const std::scoped_lock lock{ _overridesLock };
				overrides = _overrides;
			}
			const int handedOver = overrides.empty() ? 0 : Settings::Read(overrides, values, environment);

			_values = std::move(values);

			logger::info("User settings: {} taken from the settings file, {} handed over by another plugin (these win), the rest are the built-in defaults",
				applied, handedOver);
			logger::debug("{}", Settings::Describe(_values));
		}
	}

	void UserSettings::Update()
	{
		Load();

		if (ShowWhenUnlocked()) {
			Behaviors::LockpickActivation::Block();
		} else {
			Behaviors::LockpickActivation::Unblock();
		}

		Input::InputManager::UpdateMappings();

		_ready = true;
	}

	OverrideResult UserSettings::SetOverride(std::string_view name, double value)
	{
		const std::string plain = Settings::PlainName(name);

		if (!Settings::TakesNumber(plain, value)) {
			return OverrideResult::kRejected;
		}

		const std::scoped_lock lock{ _overridesLock };

		if (const auto it = _overrides.find(plain); it != _overrides.end() && it->is_number() && it->get<double>() == value) {
			return OverrideResult::kUnchanged;
		}

		_overrides[plain] = value;
		return OverrideResult::kChanged;
	}

	void UserSettings::RequestUpdate()
	{
		if (!_ready || _updateQueued.exchange(true)) {
			return;
		}

		SKSE::GetTaskInterface()->AddTask([] {
			_updateQueued = false;
			Update();
		});
	}

	bool UserSettings::ShowInCombat() { return _values.showInCombat; }
	bool UserSettings::ShowWhenEmpty() { return _values.showWhenEmpty; }
	bool UserSettings::ShowWhenSneaking() { return _values.showWhenSneaking; }
	bool UserSettings::ShowWhenUnlocked() { return _values.showWhenUnlocked; }
	bool UserSettings::ShowInThirdPersonView() { return _values.showInThirdPerson; }
	bool UserSettings::ShowWhenMounted() { return _values.showWhenMounted; }
	bool UserSettings::EnableForContainers() { return _values.enableForContainers; }
	bool UserSettings::EnableForCorpses() { return _values.enableForCorpses; }
	bool UserSettings::EnableForAnimals() { return _values.enableForAnimals; }
	bool UserSettings::EnableForDragons() { return _values.enableForDragons; }
	bool UserSettings::DispelInvisibility() { return _values.breakInvisibility; }
	bool UserSettings::PlayScrollSound() { return _values.playScrollSound; }

	int UserSettings::GetWindowX() { return _values.windowOffsetX; }
	int UserSettings::GetWindowY() { return _values.windowOffsetY; }
	float UserSettings::GetWindowScale() { return _values.windowScale; }
	AnchorPoint UserSettings::GetWindowAnchor() { return static_cast<AnchorPoint>(_values.windowAnchor); }
	int UserSettings::GetWindowMinLines() { return _values.windowMinLines; }
	int UserSettings::GetWindowMaxLines() { return _values.windowMaxLines; }
	float UserSettings::GetWindowOpacityNormal() { return _values.windowOpacityNormal; }
	float UserSettings::GetWindowOpacityEmpty() { return _values.windowOpacityEmpty; }

	bool UserSettings::ShowIconItem() { return _values.showIconItem; }
	bool UserSettings::ShowIconBest() { return _values.showIconBest; }
	bool UserSettings::ShowIconRead() { return _values.showIconRead; }
	bool UserSettings::ShowIconStolen() { return _values.showIconStolen; }
	bool UserSettings::ShowIconEnchanted() { return _values.showIconEnchanted; }
	bool UserSettings::ShowIconEnchantedKnown() { return _values.showIconEnchantedKnown; }
	bool UserSettings::ShowIconEnchantedSpecial() { return _values.showIconEnchantedSpecial; }

	std::vector<std::string> UserSettings::GetInfoColumns() { return _values.infoColumns; }

	const std::vector<std::string>& UserSettings::GetActiveSortRules() { return _values.sortRulesActive; }

	std::vector<Input::Keybinding> UserSettings::GetKeybindings()
	{
		std::vector keybindings{
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kUse, _values.keybindingUse, _values.keybindingUseModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTake, _values.keybindingTake, _values.keybindingTakeModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTakeAll, _values.keybindingTakeAll, _values.keybindingTakeAllModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTransfer, _values.keybindingTransfer, _values.keybindingTransferModifier),
			BuildKeybinding(Input::ControlGroup::kEnableState, Input::QuickLootAction::kDisable, _values.keybindingDisable, _values.keybindingDisableModifier),
			BuildKeybinding(Input::ControlGroup::kEnableState, Input::QuickLootAction::kEnable, _values.keybindingEnable, _values.keybindingEnableModifier),

			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kUse, _values.keybindingUseGamepad, _values.keybindingUseGamepadModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTake, _values.keybindingTakeGamepad, _values.keybindingTakeGamepadModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTakeAll, _values.keybindingTakeAllGamepad, _values.keybindingTakeAllGamepadModifier),
			BuildKeybinding(Input::ControlGroup::kButtonBar, Input::QuickLootAction::kTransfer, _values.keybindingTransferGamepad, _values.keybindingTransferGamepadModifier),
			BuildKeybinding(Input::ControlGroup::kEnableState, Input::QuickLootAction::kDisable, _values.keybindingDisableGamepad, _values.keybindingDisableGamepadModifier),
			BuildKeybinding(Input::ControlGroup::kEnableState, Input::QuickLootAction::kEnable, _values.keybindingEnableGamepad, _values.keybindingEnableGamepadModifier),
		};

		return keybindings;
	}

	bool UserSettings::ShowArtifactDisplayed() { return _values.showIconArtifactDisplayed; }
	bool UserSettings::ShowArtifactFound() { return _values.showIconArtifactCarried; }
	bool UserSettings::ShowArtifactNew() { return _values.showIconArtifactNew; }

	bool UserSettings::ShowCompletionistNeeded() { return _values.showIconCompletionistNeeded; }
	bool UserSettings::ShowCompletionistCollected() { return _values.showIconCompletionistCollected; }
	bool UserSettings::ShowCompletionistDisplayed() { return _values.showIconCompletionistDisplayed; }
	bool UserSettings::ShowCompletionistOccupied() { return _values.showIconCompletionistOccupied; }
	bool UserSettings::ShowCompletionistDisplayable() { return _values.showIconCompletionistDisplayable; }

	// TODO
	float UserSettings::VrOffsetX() { return -10; }
	float UserSettings::VrOffsetY() { return 5; }
	float UserSettings::VrOffsetZ() { return 0; }
	float UserSettings::VrAngleX() { return 45; }
	float UserSettings::VrAngleY() { return 0; }
	float UserSettings::VrAngleZ() { return 0; }
	float UserSettings::VrScale() { return 50; }

	Input::Keybinding UserSettings::BuildKeybinding(Input::ControlGroup group, Input::QuickLootAction action, int skseInputKey, int skseModifierKey)
	{
		Input::DeviceKey inputKey = SkseKeyToDeviceKey(skseInputKey);
		std::optional<Input::DeviceKey> modifierKey{};

		if (skseModifierKey > 0) {
			modifierKey = { SkseKeyToDeviceKey(skseModifierKey) };
		}

		const auto flags = group == Input::ControlGroup::kEnableState ? Input::KeybindingFlags::kGlobal :
		                                                                Input::KeybindingFlags::kNone;

		return Input::Keybinding{ group, inputKey, modifierKey, action, flags };
	}

	Input::DeviceKey UserSettings::SkseKeyToDeviceKey(int skseKey)
	{
		if (skseKey >= 266) {
			return {
				.deviceType = Input::DeviceType::kGamepad,
				.keyCode = static_cast<uint16_t>(SKSE::InputMap::GamepadKeycodeToMask(skseKey))
			};
		}

		if (skseKey >= 256) {
			return {
				.deviceType = Input::DeviceType::kMouse,
				.keyCode = static_cast<uint16_t>(skseKey - 256)
			};
		}

		return {
			.deviceType = Input::DeviceType::kKeyboard,
			.keyCode = static_cast<uint16_t>(skseKey)
		};
	}
}
