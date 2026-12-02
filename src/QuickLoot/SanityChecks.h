#pragma once

// Skyblivion edition, 2026-11-17 (changed from QuickLoot IE 4.1.3 with the author's permission):
// ValidateEsp() is gone, see SanityChecks.cpp.

namespace QuickLoot
{
	class SanityChecks
	{
	public:
		SanityChecks() = delete;
		~SanityChecks() = delete;
		SanityChecks(SanityChecks&&) = delete;
		SanityChecks(const SanityChecks&) = delete;
		SanityChecks& operator=(SanityChecks&&) = delete;
		SanityChecks& operator=(const SanityChecks&) = delete;

		static bool PerformChecks();

	private:
		static constexpr auto LEGACY_SWF = "Data\\Interface\\LootMenu.swf";
		static constexpr auto CURRENT_SWF = "Data\\Interface\\LootMenuIE.swf";

		static bool ValidateSwf();
	};
}
