#include "Papyrus.h"

// Skyblivion edition, 2026-11-25: built into Skyblivion.dll (changed with the author's permission).
// GetDllVersion answers QuickLoot's version, not the plugin's.

// Skyblivion edition, 2026-11-17: see Papyrus.h. The natives stay registered as a shim for leftover
// MCM scripts; the two that used to push MCM values into the plugin no longer do anything.

#include "Identity.h"
#include "LootMenu.h"
#include "SortingPresets.h"

namespace QuickLoot::Config
{
	namespace
	{
		// Say it once per session, not once per MCM page.
		void NoteLegacyCall(const char* function)
		{
			static std::atomic_bool noted{ false };

			if (!noted.exchange(true)) {
				logger::info(
					"A leftover QuickLoot IE MCM script called {}. It is ignored: this edition reads its settings from "
					"[QuickLoot] in Data\\SKSE\\Plugins\\SkyblivionSKSE.ini. The MCM quest and the QuickLootIE*.pex scripts can be removed.",
					function);
			}
		}
	}

	void Papyrus::Install()
	{
		SKSE::GetPapyrusInterface()->Register(RegisterFunctions);

		logger::info("Installed {} (compatibility shim, no settings come from Papyrus)", typeid(Papyrus).name());
	}

	bool Papyrus::RegisterFunctions(RE::BSScript::IVirtualMachine* vm)
	{
#define RegisterScriptFunction(name) vm->RegisterFunction(#name, "QuickLootIENative", name);

		RegisterScriptFunction(GetDllVersion);
		RegisterScriptFunction(GetSwfVersion);
		RegisterScriptFunction(SetFrameworkQuest);
		RegisterScriptFunction(LogWithPlugin);
		RegisterScriptFunction(UpdateVariables);
		RegisterScriptFunction(FormatSortOptionsList);
		RegisterScriptFunction(RemoveSortOptionPriority);
		RegisterScriptFunction(InsertSortOptionPriority);
		RegisterScriptFunction(GetSortingPreset);
		RegisterScriptFunction(GetSortingPresets);
		RegisterScriptFunction(AddPresetsToArray);

#undef RegisterScriptFunction
		return true;
	};

	void Papyrus::SetFrameworkQuest(RE::StaticFunctionTag*, RE::TESQuest*)
	{
		NoteLegacyCall("SetFrameworkQuest");
	};

	void Papyrus::UpdateVariables(RE::StaticFunctionTag*)
	{
		NoteLegacyCall("UpdateVariables");
	}

	void Papyrus::LogWithPlugin(RE::StaticFunctionTag*, std::string message)
	{
		logger::debug("! {}", message);
	}

	std::string Papyrus::GetDllVersion(RE::StaticFunctionTag*)
	{
		return Identity::kVersion.string(".");
	}

	std::string Papyrus::GetSwfVersion(RE::StaticFunctionTag*)
	{
		return std::to_string(LootMenu::GetSwfVersion());
	}

	std::vector<std::string> Papyrus::FormatSortOptionsList(RE::StaticFunctionTag*, std::vector<std::string> options, std::vector<std::string> userList)
	{
		std::erase_if(options, [&userList](const std::string& option) {
			return std::ranges::find(userList, option) != userList.end();
		});

		return options;
	}

	std::vector<std::string> Papyrus::RemoveSortOptionPriority(RE::StaticFunctionTag*, std::vector<std::string> userList, int elementPos)
	{
		if (elementPos >= 0 && elementPos < static_cast<int>(userList.size())) {
			userList.erase(userList.begin() + elementPos);
		}

		return userList;
	}

	std::vector<std::string> Papyrus::InsertSortOptionPriority(RE::StaticFunctionTag*, std::vector<std::string> userList, std::string newElement, int elementPos)
	{
		if (elementPos >= 0 && elementPos <= static_cast<int>(userList.size())) {
			userList.insert(userList.begin() + elementPos, newElement);
		}

		return userList;
	}

	std::vector<std::string> Papyrus::AddPresetsToArray(RE::StaticFunctionTag*, std::vector<std::string> userList, std::vector<std::string> presetList)
	{
		userList.insert(userList.end(), presetList.begin(), presetList.end());
		return userList;
	}

	std::vector<std::string> Papyrus::GetSortingPresets(RE::StaticFunctionTag*)
	{
		return ConvertArrayToVector(SortingPresets);
	}

	std::vector<std::string> Papyrus::GetSortingPreset(RE::StaticFunctionTag*, int presetChoice)
	{
		switch (presetChoice) {
		case 1:
			return ConvertArrayToVector(SortingPresets_Default);
		case 2:
			return ConvertArrayToVector(SortingPresets_Goblin);
		default:
			return ConvertArrayToVector(SortingPresets_Default);
		}
	}
}
