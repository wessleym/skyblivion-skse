#include "Plugin.h"

#include "Disposition/DispositionSystem.h"
#include "Papyrus/FormUtility.h"
#include "Papyrus/SKSEScriptRegistrar.h"
#include "Platform/MainThread.h"

//The transpiled build (xmake f --transpiled=y) has only the Papyrus natives, the frame clock and the disposition system.
#ifndef SKYBLIVION_TRANSPILED
#include "Achievements/AchievementService.h"
#include "Degradation/Breakage.h"
#include "Degradation/DecayService.h"
#include "Degradation/InventoryHook.h"
#include "Degradation/RepairMenu.h"
#include "Degradation/Settings.h"
#include "Degradation/TemperHook.h"
#include "Hotkeys/HotkeyService.h"
#include "PerkSpells/EntryPointSpells.h"
#include "Platform/FormCache.h"
#include "Resources.h"
#include "Platform/PluginIni.h"
#include "Settings/SettingsService.h"
#include "SettingsMenu/CombatService.h"
#include "SettingsMenu/EconomyService.h"
#include "SettingsMenu/InterfaceAdapters.h"
#include "SettingsMenu/SettingsMenu.h"
#include "SettingsMenu/SettingsStore.h"
#include "SettingsMenu/SoundService.h"
#include "Sigil/SigilSystem.h"
#include "SpellReflect/SpellReflect.h"
#include "Storage/CoSave.h"
#include "UIs/PrismaUI/Persuasion/PersuasionSettings.h"
#include "UIs/Scaleform/Alchemy/AlchemyMenuFeed.h"
#include "UIs/Scaleform/ScrollCraft/ScrollCastXP.h"
#include "UIs/Scaleform/ScrollCraft/ScrollRecipeStore.h"
#include "UIs/Scaleform/StartMenu/StartMenuService.h"
#include "UIs/UISystem.h"

#include <Windows.h>
#endif

bool Plugin::OnLoad(const SKSE::LoadInterface* a_skse)
{
	auto logsFolder = SKSE::log::log_directory();
	if (!logsFolder) {
		Log::CRITICAL("!logsFolder");
		return false;
	}

	SKSE::Init(a_skse);

	Log::INFO("Skyblivion SKSE Plugin Loading...");

#ifndef SKYBLIVION_TRANSPILED
	//Loads block the main thread, which owns the window, so after five seconds a click makes Windows
	//show "(Not Responding)" although the load is proceeding. Ghosting is turned off for the process.
	::DisableProcessWindowsGhosting();
	Log::INFO("Window ghosting disabled: no \"(Not Responding)\" during long loads.");
#endif

	if (a_skse->IsEditor()) {
		Log::CRITICAL("Loaded in editor (Creation Kit)");
		return false;
	}

	if (!Papyrus::SKSEScriptRegistrar::Initialize()) {
		return false;
	}

	Disposition::DispositionSystem::Initialize();

	//One SKSE trampoline for every call-site hook in the plugin (the frame hook, the temper
	//patches, PerkSpells, SpellReflect): AllocTrampoline replaces the previous allocation, so it is
	//called once, here. The trampoline keeps one 14-byte jump per destination: the frame hook 1, the
	//temper patches 5, PerkSpells 1 (all its call sites share one thunk), SpellReflect 6 (five
	//projectile-hit thunks, one melee-hit thunk). 13 x 14 bytes; 512 leaves room.
	SKSE::AllocTrampoline(1 << 9);
	//Calls into live Scaleform movies run on the main thread, once a frame (SKSE's task queues
	//can run on worker threads). The frame hook also advances the clock SKYBFormUtility.GetSecondsPassed reads.
	MainThread::Install();

#ifndef SKYBLIVION_TRANSPILED
	//SkyblivionSKSE.ini, the plugin's one settings file: read before the first feature asks for its sections.
	//Former per-feature files still in SKSE\Plugins are named in the log as ignored.
	PluginIni::Load();

	//Weapon and armor degradation. The temper patches cover SE, AE and VR. A call site that isn't patched is logged with the reason.
	Degradation::InventoryHook::Install();
	Degradation::TemperHook::Install();

	//Perk "Apply ... Spell" entry points stack and the perk owner casts (the former standalone
	//SKYBPerkSpells.dll, folded in; settings in [PerkSpells.*]). At plugin load, as it was there.
	PerkSpells::EntryPointSpells::Install();

	//Timed block (ranked by the Block mastery perks), arrow and spell parries, chance-based spell
	//reflection (the former standalone SKYBSpellReflect.dll, folded in; settings in
	//[SpellReflect.*]). At plugin load, as it was there.
	SpellReflect::Install();

	UIs::UISystem::Initialize();

	//One co-save for the plugin: every store adds its record first (UISystem: spell making).
	SettingsMenu::Store::InstallSerialization();
	//Achievements: this save's unlocks (definitions in ConfigFiles\Achievements).
	Achievements::AchievementService::InstallSerialization();
	Storage::CoSave::Install();
#endif

	//SKSE::GetMessagingInterface()->RegisterListener only calls back to the first registered listener.
	auto OnMessage = [](SKSE::MessagingInterface::Message* msg) {
		switch (msg->type) {
#ifndef SKYBLIVION_TRANSPILED
		case SKSE::MessagingInterface::kPostLoad:
			UIs::UISystem::OnPostLoad();
			break;
		case SKSE::MessagingInterface::kInputLoaded:
			UIs::UISystem::OnInputLoaded();
			//The block-press listener for timed blocks and parries.
			SpellReflect::OnInputLoaded();
			break;
#endif
		case SKSE::MessagingInterface::kPreLoadGame:
#ifndef SKYBLIVION_TRANSPILED
			UIs::UISystem::OnPreLoadGame({ static_cast<const char*>(msg->data), msg->dataLen });
#endif
			Papyrus::FormUtility::ClearGetSecondsPassedTimes();
			break;
		case SKSE::MessagingInterface::kNewGame:
			Papyrus::FormUtility::ClearGetSecondsPassedTimes();
#ifndef SKYBLIVION_TRANSPILED
			UIs::UISystem::OnGameStarting();
			//The new game's globals exist a frame later.
			Degradation::Settings::ReloadIfChanged();
			Persuasion::Settings::ReloadIfChanged();
			ScrollCraft::ScrollCastXP::GetSingleton()->Reload();
			SKSE::GetTaskInterface()->AddTask([] {
				SettingsMenu::Store::GetSingleton()->OnGameReady(true);
				StartMenu::StartMenuService::OnNewGame();  // the new-game panel's presets, if chosen
			});
#endif
			break;
#ifndef SKYBLIVION_TRANSPILED
		case SKSE::MessagingInterface::kPostLoadGame:
			//Take the degradation and persuasion settings again if the INI changed, then apply every settings-menu
			//row (its degradation and persuasion overrides among them).
			Degradation::Settings::ReloadIfChanged();
			Persuasion::Settings::ReloadIfChanged();
			ScrollCraft::ScrollCastXP::GetSingleton()->Reload();
			SettingsMenu::Store::GetSingleton()->OnGameReady(false);
			break;
#endif
		case SKSE::MessagingInterface::kDataLoaded:
			Log::INFO("SKSE Data Loaded...");
			Disposition::DispositionSystem::OnDataLoaded();
#ifndef SKYBLIVION_TRANSPILED
			//The systems below use Resources and the form table (po3 Tweaks' editor-ID map is built by now).
			Resources::Install();
			FormCache::OnDataLoaded();
			//Timed block ranks, parry perks, feedback records ([SpellReflect.*]).
			SpellReflect::OnDataLoaded();
			//The apparatus perks and the effect baselines the alchemy menu shows.
			Alchemy::AlchemyMenuFeed::OnDataLoaded();
			//The scroll recipes (ConfigFiles/ScrollCrafting/recipes.json); the forms through FormCache.
			ScrollCraft::ScrollRecipeStore::LoadOnce();
			//Casting a scroll or firing a staff trains Enchanting ([ScrollCrafting.CastingXP]).
			ScrollCraft::ScrollCastXP::GetSingleton()->Register();
			Sigil::SigilSystem::Register();
			Achievements::AchievementService::Register();
			//Before UISystem: the title screen and the journal read the settings.
			Settings::SettingsService::Register();
			//The settings menu and the services it drives.
			//Combat before the store: the store applies through it.
			SettingsMenu::CombatService::GetSingleton()->Register();
			SettingsMenu::SoundService::GetSingleton()->Register();
			SettingsMenu::EconomyService::GetSingleton()->Register();
			Hotkeys::HotkeyService::GetSingleton()->Register();
			SettingsMenu::InterfaceAdapters::GetSingleton()->Register();
			SettingsMenu::Store::GetSingleton()->Register();
			SettingsMenu::SettingsMenu::Register();
			//Degradation: its INI and tool list, the repair menu and its opener, the decay itself.
			Degradation::Settings::Resolve();
			Degradation::RepairMenu::Register();
			Degradation::RepairMenuOpener::GetSingleton()->Register();
			Degradation::DecayService::GetSingleton()->Register();
			Degradation::Breakage::EquipGuard::GetSingleton()->Register();
			//Persuasion: its INI and perk rules (UISystem opens the wheel).
			Persuasion::Settings::Resolve();
			UIs::UISystem::OnDataLoaded();
#endif
			Log::INFO("SKSE Data Loaded Complete");
			break;
		default:
			break;
		}
	};
	if (!SKSE::GetMessagingInterface()->RegisterListener(OnMessage)) {
		return false;
	}

	Log::INFO("Listener Registered. Waiting for Listener to Be Called...");

	return true;
}
