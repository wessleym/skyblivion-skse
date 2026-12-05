#pragma once

// Skyblivion edition, 2026-11-17 (new file; QuickLoot IE 4.1.3 has no counterpart).
//
// The loot menu's labels ($qlie_Take, $qlie_Use, ...) live in
// Interface\Translations\QuickLootIE_<language>.txt. SKSE loads such a file only when a plugin file of
// that name is in the load order. This edition has no plugin file, so it reads its
// strings itself and adds them to the game's translator.

namespace QuickLoot::Config
{
	class Translations
	{
	public:
		Translations() = delete;
		~Translations() = delete;
		Translations(Translations const&) = delete;
		Translations(Translations const&&) = delete;
		Translations& operator=(Translations&) = delete;
		Translations& operator=(Translations&&) = delete;

		// Call once the game's translator exists (kDataLoaded). Strings that are already known to the
		// translator are left as they are, so the old plugin file, if it is still loaded, changes nothing.
		static void Load();
	};
}
