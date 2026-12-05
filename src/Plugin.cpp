#include "Plugin.h"

#include "Achievements/AchievementService.h"
#include "Degradation/Breakage.h"
#include "Degradation/DecayService.h"
#include "Degradation/InventoryHook.h"
#include "Degradation/RepairMenu.h"
#include "Degradation/Settings.h"
#include "Degradation/TemperHook.h"
#include "Disposition/DispositionSystem.h"
#include "Hotkeys/HotkeyService.h"
#include "Papyrus/FormUtility.h"
#include "Papyrus/SKSEScriptRegistrar.h"
#include "PerkSpells/EntryPointSpells.h"
#include "QuickLoot/Module.h"
#include "Platform/FormCache.h"
#include "Platform/MainThread.h"
#include "Resources.h"
#include "Platform/PluginIni.h"
#include "Settings/QuickLootIni.h"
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

bool Plugin::OnLoad(const SKSE::LoadInterface* a_skse)
{
	auto logsFolder = SKSE::log::log_directory();
	if (!logsFolder) {
		Log::CRITICAL("!logsFolder");
		return false;
	}

	SKSE::Init(a_skse);

	Log::INFO("Skyblivion SKSE Plugin Loading...");

	//Loads block the main thread, which owns the window, so after five seconds a click makes Windows
	//show "(Not Responding)" although the load is proceeding. Ghosting is turned off for the process.
	::DisableProcessWindowsGhosting();
	Log::INFO("Window ghosting disabled: no \"(Not Responding)\" during long loads.");

	if (a_skse->IsEditor()) {
		Log::CRITICAL("Loaded in editor (Creation Kit)");
		return false;
	}

	if (!Papyrus::SKSEScriptRegistrar::Initialize()) {
		return false;
	}

	Disposition::DispositionSystem::Initialize();

	//One SKSE trampoline for every call-site hook in the plugin (the frame hook, the temper
	//patches, PerkSpells, SpellReflect, QuickLoot): AllocTrampoline replaces the previous allocation, so it is
	//called once, here. The trampoline keeps one 14-byte jump per destination: the frame hook 1, the
	//temper patches 5, PerkSpells 1 (all its call sites share one thunk), SpellReflect 6 (five
	//projectile-hit thunks, one melee-hit thunk), QuickLoot 2; 15 x 14 bytes. QuickLoot also copies two code
	//patches in (its own plugin reserved 256 bytes for all of it). 1024 leaves room.
	SKSE::AllocTrampoline(1 << 10);
	//Calls into live Scaleform movies run on the main thread, once a frame (SKSE's task queues
	//can run on worker threads).
	MainThread::Install();

	//SkyblivionSKSE.ini, the plugin's one settings file: read before the first feature asks for its sections.
	//Former per-feature files still in SKSE\Plugins are named in the log as ignored.
	PluginIni::Load();

	//QuickLoot IE, Skyblivion edition (src/QuickLoot; formerly QuickLootIE.dll, folded in): the loot menu.
	//Opens its own log (SkyblivionQuickLoot.log) and reads [QuickLoot.*]; it decides at kPostLoad whether it
	//runs (not when [QuickLoot] Enabled = false, or when a QuickLootIE.dll is loaded) and installs at kDataLoaded.
	QuickLoot::Module::Load(&Settings::QuickLootIni::Read);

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

	//SKSE::GetMessagingInterface()->RegisterListener only calls back to the first registered listener.
	auto OnMessage = [](SKSE::MessagingInterface::Message* msg) {
		//QuickLoot first, as it was a plugin of its own and saw each message on its own: its kDataLoaded
		//install does not depend on anything below.
		QuickLoot::Module::OnMessage(msg);
		if (msg->type == SKSE::MessagingInterface::kPostLoad) {
			Log::INFO("QuickLoot (loot menu): {}", QuickLoot::Module::Describe());
		}

		switch (msg->type) {
		case SKSE::MessagingInterface::kPostLoad:
			UIs::UISystem::OnPostLoad();
			break;
		case SKSE::MessagingInterface::kInputLoaded:
			UIs::UISystem::OnInputLoaded();
			//The block-press listener for timed blocks and parries.
			SpellReflect::OnInputLoaded();
			break;
		case SKSE::MessagingInterface::kPreLoadGame:
			UIs::UISystem::OnPreLoadGame({ static_cast<const char*>(msg->data), msg->dataLen });
			Papyrus::FormUtility::ClearGetSecondsPassedTimes();
			break;
		case SKSE::MessagingInterface::kNewGame:
			UIs::UISystem::OnGameStarting();
			Papyrus::FormUtility::ClearGetSecondsPassedTimes();
			//The new game's globals exist a frame later.
			Degradation::Settings::ReloadIfChanged();
			Persuasion::Settings::ReloadIfChanged();
			ScrollCraft::ScrollCastXP::GetSingleton()->Reload();
			SKSE::GetTaskInterface()->AddTask([] {
				SettingsMenu::Store::GetSingleton()->OnGameReady(true);
				StartMenu::StartMenuService::OnNewGame();  // the new-game panel's presets, if chosen
			});
			break;
		case SKSE::MessagingInterface::kPostLoadGame:
			//Take the degradation and persuasion settings again if the INI changed, then apply every settings-menu
			//row (its degradation and persuasion overrides among them).
			Degradation::Settings::ReloadIfChanged();
			Persuasion::Settings::ReloadIfChanged();
			ScrollCraft::ScrollCastXP::GetSingleton()->Reload();
			SettingsMenu::Store::GetSingleton()->OnGameReady(false);
			break;
		case SKSE::MessagingInterface::kDataLoaded:
			Log::INFO("SKSE Data Loaded...");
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
			Disposition::DispositionSystem::OnDataLoaded();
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
