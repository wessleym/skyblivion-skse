#pragma once

// Skyblivion edition, 2026-11-17 (changed from QuickLoot IE 4.1.3 with the author's permission).
//
// Upstream kept every user setting here as a mirror of a property on the MCM quest script
// (QuickLootIEMCM, on form 000001 of the mod's own plugin file) and refreshed the mirror whenever that script called
// SetFrameworkQuest / UpdateVariables. This edition has no MCM: the settings live in
// Config/UserSettings.cpp and come from Data\SKSE\Plugins\QuickLootIE.json.
//
// What is left is a compatibility shim. A game build can still carry the old QuickLootIE*.pex scripts
// and a quest that runs them (Skyblivion.esm has a merged copy, 047F88). Their native functions stay
// registered so those scripts load and run without "unbound native function" errors, but nothing they
// say reaches the plugin: SetFrameworkQuest and UpdateVariables do nothing.

namespace QuickLoot::Config
{
	class Papyrus
	{
	public:
		Papyrus() = delete;
		~Papyrus() = delete;
		Papyrus(Papyrus const&) = delete;
		Papyrus(Papyrus const&&) = delete;
		Papyrus& operator=(Papyrus&) = delete;
		Papyrus& operator=(Papyrus&&) = delete;

		static void Install();

		// Inert: kept so a leftover MCM script does not fail.
		static void SetFrameworkQuest(RE::StaticFunctionTag*, RE::TESQuest* quest);
		static void UpdateVariables(RE::StaticFunctionTag* = nullptr);

		static void LogWithPlugin(RE::StaticFunctionTag*, std::string message);

		static std::string GetDllVersion(RE::StaticFunctionTag*);
		static std::string GetSwfVersion(RE::StaticFunctionTag*);

		static std::vector<std::string> FormatSortOptionsList(RE::StaticFunctionTag*, std::vector<std::string> options, std::vector<std::string> userList);
		static std::vector<std::string> RemoveSortOptionPriority(RE::StaticFunctionTag*, std::vector<std::string> userList, int elementPos);
		static std::vector<std::string> InsertSortOptionPriority(RE::StaticFunctionTag*, std::vector<std::string> userList, std::string newElement, int elementPos);

		static std::vector<std::string> GetSortingPresets(RE::StaticFunctionTag*);
		static std::vector<std::string> GetSortingPreset(RE::StaticFunctionTag*, int presetChoice);
		static std::vector<std::string> AddPresetsToArray(RE::StaticFunctionTag*, std::vector<std::string> userList, std::vector<std::string> presetList);

	private:
		static bool RegisterFunctions(RE::BSScript::IVirtualMachine* vm);

		template <size_t N>
		static std::vector<std::string> ConvertArrayToVector(const std::array<const char*, N>& arr)
		{
			std::vector<std::string> vec;
			vec.reserve(N);

			for (size_t i = 0; i < N; ++i) {
				vec.push_back(arr[i]);
			}

			return vec;
		}
	};
}
