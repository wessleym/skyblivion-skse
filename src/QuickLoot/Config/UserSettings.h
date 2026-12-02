#pragma once
#include "Input/Input.h"

namespace QuickLoot::Config
{
	enum AnchorPoint : uint8_t
	{
		kTopLeft,
		kCenterLeft,
		kBottomLeft,
		kTopCenter,
		kCenter,
		kBottomCenter,
		kTopRight,
		kCenterRight,
		kBottomRight,
	};

	// What became of a value handed over by another plugin (UserSettings::SetOverride).
	enum class OverrideResult
	{
		kRejected,   // not a setting, or not one a number can fill
		kUnchanged,  // taken, and the same value was handed over before
		kChanged,    // taken, and new
	};

	class UserSettings
	{
	public:
		UserSettings() = delete;
		~UserSettings() = delete;
		UserSettings(UserSettings const&) = delete;
		UserSettings(UserSettings const&&) = delete;
		UserSettings operator=(UserSettings&) = delete;
		UserSettings operator=(UserSettings&&) = delete;

		static void Update();

		// Skyblivion edition, 2026-11-17: values handed over at run time by another plugin
		// (Config/SettingsLink.cpp). They win over the settings file until the game closes.
		// SetOverride only records; RequestUpdate applies everything recorded on the main thread.
		static OverrideResult SetOverride(std::string_view name, double value);
		static void RequestUpdate();

		static bool ShowInCombat();
		static bool ShowWhenEmpty();
		static bool ShowWhenSneaking();
		static bool ShowWhenUnlocked();
		static bool ShowInThirdPersonView();
		static bool ShowWhenMounted();
		static bool EnableForContainers();
		static bool EnableForCorpses();
		static bool EnableForAnimals();
		static bool EnableForDragons();
		static bool DispelInvisibility();
		static bool PlayScrollSound();

		static int GetWindowX();
		static int GetWindowY();
		static float GetWindowScale();
		static AnchorPoint GetWindowAnchor();
		static int GetWindowMinLines();
		static int GetWindowMaxLines();
		static float GetWindowOpacityNormal();
		static float GetWindowOpacityEmpty();

		static bool ShowIconItem();
		static bool ShowIconBest();
		static bool ShowIconRead();
		static bool ShowIconStolen();
		static bool ShowIconEnchanted();
		static bool ShowIconEnchantedKnown();
		static bool ShowIconEnchantedSpecial();

		static std::vector<std::string> GetInfoColumns();

		static const std::vector<std::string>& GetActiveSortRules();

		static std::vector<Input::Keybinding> GetKeybindings();

		static bool ShowArtifactDisplayed();
		static bool ShowArtifactFound();
		static bool ShowArtifactNew();

		static bool ShowCompletionistNeeded();
		static bool ShowCompletionistCollected();
		static bool ShowCompletionistDisplayed();
		static bool ShowCompletionistDisplayable();
		static bool ShowCompletionistOccupied();

		static float VrOffsetX();
		static float VrOffsetY();
		static float VrOffsetZ();
		static float VrAngleX();
		static float VrAngleY();
		static float VrAngleZ();
		static float VrScale();

	private:
		static Input::Keybinding BuildKeybinding(Input::ControlGroup group, Input::QuickLootAction action, int skseInputKey, int skseModifierKey);
		static Input::DeviceKey SkseKeyToDeviceKey(int skseKey);
	};
}
