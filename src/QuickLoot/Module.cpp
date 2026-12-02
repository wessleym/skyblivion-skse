// QuickLoot IE, Skyblivion edition, inside Skyblivion.dll (new file, 2026-11-25). What upstream's
// XSEPlugin.cpp did as QuickLootIE.dll's entry point, now called by Skyblivion.dll. See Module.h.
//
// Left out from XSEPlugin.cpp: SKSE::Init (Skyblivion.dll calls it once, and allocates one trampoline that
// has room for QuickLoot's hooks) and the log set-up (Util/Log.cpp, a log of QuickLoot's own).

#include "Module.h"

#include "Identity.h"
#include "LootMenu.h"
#include "SanityChecks.h"
#include "Behaviors/ActivationPrompt.h"
#include "Behaviors/LockpickActivation.h"
#include "Config/Papyrus.h"
#include "Config/SystemSettings.h"
#include "Config/Translations.h"
#include "Config/UserSettings.h"
#include "Input/InputManager.h"
#include "Input/InputObserver.h"
#include "Integrations/Artifacts.h"
#include "Integrations/BetterThirdPersonSelection.h"
#include "Integrations/Completionist.h"
#include "Integrations/DismemberingFramework.h"
#include "Integrations/NPCsNamesDistributor.h"
#include "Observers/CameraStateObserver.h"
#include "Observers/CombatStateObserver.h"
#include "Observers/ContainerObserver.h"
#include "Observers/CrosshairRefObserver.h"
#include "Observers/GrabStateObserver.h"
#include "Observers/LifeStateObserver.h"
#include "Observers/LockChangedObserver.h"
#include "Observers/MenuObserver.h"
#include "Observers/SneakStateObserver.h"
#include "Util/Profiler.h"

namespace QuickLoot::Module
{
	namespace
	{
		enum class State
		{
			kUndecided,     // before kPostLoad
			kOff,           // [QuickLoot] Enabled = false
			kOtherPlugin,   // a QuickLootIE.dll is loaded: that one runs the loot menu
			kRunning,       // decided to run; installed at kDataLoaded
			kSwfUnusable,   // LootMenuIE.swf missing or unusable: nothing installed
		};

		State _state = State::kUndecided;
		bool _installed = false;  // hooks, observers and settings in place

		// The exclude check (MenuVisibilityManager::CanOpen) asks a container for a keyword whose editor ID is
		// QuickLootIE_Exclude, whichever plugin file defines it (Skyblivion.esm does, as 047F8C). When no file
		// defines it no container can carry it, and nothing is excluded by keyword; that is not an error.
		void LogExcludeKeyword()
		{
			const auto* keyword = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("QuickLootIE_Exclude");

			if (!keyword) {
				logger::info("No keyword named QuickLootIE_Exclude is loaded: no container is excluded by keyword");
				return;
			}

			const auto* file = keyword->GetFile(0);
			logger::info("Exclude keyword QuickLootIE_Exclude is {:08X} from {}", keyword->GetFormID(), file ? file->fileName : "an unknown file");
		}

		void Decide()
		{
			if (!Config::SystemSettings::Enabled()) {
				_state = State::kOff;
				logger::info("Switched off in SkyblivionSKSE.ini ([QuickLoot] Enabled = false): nothing is installed");
				return;
			}

			// All plugins are loaded by kPostLoad, whatever order SKSE loaded them in.
			if (::GetModuleHandleW(L"QuickLootIE.dll")) {
				_state = State::kOtherPlugin;
				logger::warn("QuickLootIE.dll is loaded as a plugin of its own. It keeps the loot menu and this copy inside "
							 "Skyblivion.dll installs nothing. Remove QuickLootIE.dll to use this one.");
				return;
			}

			_state = State::kRunning;
		}

		void Install()
		{
			PROFILE_SCOPE_NAMED("SKSE Message (kDataLoaded)");
			logger::info("--------------------------------[ kDataLoaded start ]--------------------------------");

			Config::SystemSettings::Update();

			// This check no longer looks for a plugin file. It fails only when LootMenuIE.swf is missing or unusable.
			if (!SanityChecks::PerformChecks()) {
				_state = State::kSwfUnusable;
				logger::error("Sanity checks failed. Disabling QuickLootIE.");
				return;
			}

			// SKSE reads <plugin>_<language>.txt only for plugin files in the load order. Without a plugin file of
			// QuickLoot's name nobody would read the menu's strings, so they are read here.
			Config::Translations::Load();
			LogExcludeKeyword();

			LootMenu::Register();

			Config::Papyrus::Install();

			Input::InputManager::Install();
			Input::InputObserver::Install();

			Observers::CameraStateObserver::Install();
			Observers::CombatStateObserver::Install();
			Observers::ContainerObserver::Install();
			Observers::CrosshairRefObserver::Install();
			Observers::GrabStateObserver::Install();
			Observers::LifeStateObserver::Install();
			Observers::LockChangedObserver::Install();
			Observers::MenuObserver::Install();
			Observers::SneakStateObserver::Install();

			Behaviors::ActivationPrompt::Install();
			Behaviors::LockpickActivation::Install();

			Integrations::Artifacts::Init();
			Integrations::BetterThirdPersonSelection::Init();
			Integrations::Completionist::Init();
			Integrations::DismemberingFramework::Init();
			Integrations::NPCsNamesDistributor::Init();

			// Upstream waited here for the MCM quest script to call SetFrameworkQuest, and until it did every
			// setting was zero (menu off, no keys bound). The settings are applied now.
			Config::UserSettings::Update();
			_installed = true;

			logger::info("--------------------------------[ kDataLoaded end ]--------------------------------");
		}
	}

	void Load(SettingsSource a_source)
	{
		Log::Open();

		logger::info("Starting {} {} inside Skyblivion.dll on Skyrim {}", Identity::kName, Identity::kVersion.string("."),
			REL::Module::get().version().string("."));
		logger::info("Skyblivion edition: no plugin file and no MCM are needed; the settings are [QuickLoot] in "
					 "Data\\SKSE\\Plugins\\SkyblivionSKSE.ini and what the Skyblivion settings menu hands over");

		Config::SystemSettings::SetSource(a_source);
		Config::SystemSettings::Update(true);
		Util::Profiler::Init();
	}

	void OnMessage(const SKSE::MessagingInterface::Message* a_message)
	{
		switch (a_message->type) {
		case SKSE::MessagingInterface::kPostLoad:
			Decide();
			break;

		case SKSE::MessagingInterface::kDataLoaded:
			if (_state == State::kRunning) {
				Install();
			}
			break;

		case SKSE::MessagingInterface::kPostLoadGame:
		case SKSE::MessagingInterface::kNewGame:
			// Upstream's maintenance script pushed the settings again after every load and on a new game, which
			// also re-applied the key mappings. Same moment, no script.
			if (_installed) {
				Config::UserSettings::Update();
			}
			break;

		default:
			break;
		}
	}

	bool IsRunning()
	{
		return _state == State::kRunning;
	}

	std::string_view Describe()
	{
		switch (_state) {
		case State::kUndecided:
			return "not decided yet (before kPostLoad)";
		case State::kOff:
			return "off ([QuickLoot] Enabled = false)";
		case State::kOtherPlugin:
			return "not running: QuickLootIE.dll is loaded and keeps the loot menu";
		case State::kRunning:
			return _installed ? "running (log: SkyblivionQuickLoot.log)" : "will run (log: SkyblivionQuickLoot.log)";
		case State::kSwfUnusable:
			return "not running: LootMenuIE.swf is missing or unusable (see SkyblivionQuickLoot.log)";
		}
		return "unknown";
	}
}
