// Generated from Settings.csv and Categories.csv by gen_settings.py (not in this repository). Do not edit by hand.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace SettingsMenu
{
    enum class Type : std::uint8_t { kToggle, kNumber, kChoice };
    enum class Applier : std::uint8_t { kNone, kDegradation, kCombat, kGlobalVar, kQuickLoot, kSettingsIni, kEconomy, kChanceNone, kPersuasion, kGameIni, kSound, kGameGlobal };
    enum class Scope : std::uint8_t { kSave, kGlobal };

    inline constexpr std::size_t kPresetCount = 3;
    // the preset columns, in menu order (for the log); kPresetBaseline is the balance baseline: what a
    // value never written is and what Reset goes back to. What a category calls them: CategoryDef
    inline constexpr std::array<const char*, kPresetCount> kPresetIds{ "Easy", "Normal", "Hard" };
    inline constexpr std::size_t kPresetBaseline = 1;

    struct CategoryDef
    {
        const char* id;
        const char* label;   // string key
        const char* empty;   // string key shown when the category has no rows yet
        bool        presets;
        const char* newgame; // string key of its row on the new-game panel (+ _desc), "" = not offered there
        std::array<const char*, kPresetCount> presetLabels; // string keys (+ _desc), this category's names
    };

    inline constexpr std::array<CategoryDef, 6> kCategories{ {
        { "Game", "$SKYB_settings_cat_game", "$SKYB_settings_cat_game_empty", false, "", { "$SKYB_settings_preset_easy", "$SKYB_settings_preset_normal", "$SKYB_settings_preset_hard" } },
        { "Audio", "$SKYB_settings_cat_audio", "$SKYB_settings_cat_audio_empty", false, "", { "$SKYB_settings_preset_easy", "$SKYB_settings_preset_normal", "$SKYB_settings_preset_hard" } },
        { "Combat", "$SKYB_settings_cat_combat", "$SKYB_settings_cat_combat_empty", true, "$SKYB_settings_newgame_combat", { "$SKYB_settings_preset_easy", "$SKYB_settings_preset_normal", "$SKYB_settings_preset_hard" } },
        { "Progression", "$SKYB_settings_cat_progression", "$SKYB_settings_cat_progression_empty", true, "$SKYB_settings_newgame_progression", { "$SKYB_settings_preset_easy", "$SKYB_settings_preset_normal", "$SKYB_settings_preset_hard" } },
        { "UI", "$SKYB_settings_cat_ui", "$SKYB_settings_cat_ui_empty", true, "", { "$SKYB_settings_preset_minimalist", "$SKYB_settings_preset_standard", "$SKYB_settings_preset_in_depth" } },
        { "Hotkeys", "$SKYB_settings_cat_hotkeys", "$SKYB_settings_cat_hotkeys_empty", false, "", { "$SKYB_settings_preset_easy", "$SKYB_settings_preset_normal", "$SKYB_settings_preset_hard" } },
    } };

    struct RowDef
    {
        const char* id;        // also the key it is stored under
        const char* category;
        const char* group;     // string key of the group header, "" = none
        Type        type;
        Applier     applier;
        const char* section;   // applier target (degradation: INI section / key)
        const char* key;
        float       min, max, step;
        const char* format;    // number rows: mult | pct | int | sec
        std::uint8_t choices;  // choice rows: how many (keys <label>_c0 ..)
        Scope       scope;
        const char* applies;   // now | nextarea | restart
        const char* label;     // string key; <label>_desc = help text
        std::array<float, kPresetCount> presets;
        bool        gate;      // value 0 hides the rest of this row's group in the menu (the menu's collapse)
    };

    inline constexpr std::array<RowDef, 96> kRows{ {
        { "DegEnabled", "Progression", "$SKYB_settings_group_gear_degradation", Type::kToggle, Applier::kDegradation, "General", "Enabled", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_enabled", { 1.0f, 1.0f, 1.0f }, true },
        { "DegWearRate", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Wear", "RateMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_wear_rate", { 0.5f, 1.0f, 2.0f }, false },
        { "DegWeaponWear", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Wear", "WeapRateMult", 0.0f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_weapon_wear", { 1.0f, 1.0f, 1.0f }, false },
        { "DegArmorWear", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Wear", "ArmorRateMult", 0.0f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_armor_wear", { 1.0f, 1.0f, 1.0f }, false },
        { "DegSpellWear", "Progression", "$SKYB_settings_group_gear_degradation", Type::kToggle, Applier::kDegradation, "Wear", "ArmorFromSpells", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_spell_wear", { 0.0f, 0.0f, 1.0f }, false },
        { "DegStatLoss", "Progression", "$SKYB_settings_group_gear_degradation", Type::kToggle, Applier::kDegradation, "ConditionStats", "Enabled", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_stat_loss", { 1.0f, 1.0f, 1.0f }, false },
        { "DegStatFloor", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "ConditionStats", "Floor", 0.3f, 1.0f, 0.05f, "pct", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_stat_floor", { 0.75f, 0.6f, 0.4f }, false },
        { "DegRepairStrength", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Repair", "RepairStepMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_repair_strength", { 1.5f, 1.0f, 0.75f }, false },
        { "DegHammerBreak", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Repair", "HammerBreakMult", 0.0f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_hammer_break", { 0.5f, 1.0f, 1.5f }, false },
        { "DegEnchantSkill", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Repair", "EnchantRepairSkill", 0.0f, 100.0f, 5.0f, "int", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_enchant_skill", { 25.0f, 50.0f, 75.0f }, false },
        { "DegRepairPrice", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "VendorRepair", "PriceMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_repair_price", { 0.75f, 1.0f, 1.5f }, false },
        { "DegRechargePrice", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "VendorRecharge", "PriceMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_recharge_price", { 0.75f, 1.0f, 1.5f }, false },
        { "DegWarn", "Progression", "$SKYB_settings_group_gear_degradation", Type::kToggle, Applier::kDegradation, "Feedback", "Notify", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_warn", { 1.0f, 1.0f, 1.0f }, false },
        { "DegWarnAt", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Feedback", "WarnAt", 0.5f, 1.0f, 0.05f, "pct", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_warn_at", { 0.85f, 0.85f, 0.85f }, false },
        { "DegWeapBreak", "Progression", "$SKYB_settings_group_gear_degradation", Type::kToggle, Applier::kDegradation, "Breakage", "Enabled", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_weap_break", { 0.0f, 1.0f, 1.0f }, false },
        { "DegWeapBreakBelow", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Breakage", "Threshold", 0.2f, 0.9f, 0.05f, "pct", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_weap_break_below", { 0.3f, 0.4f, 0.5f }, false },
        { "DegWeapBreakChance", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Breakage", "ChanceMult", 0.0f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_weap_break_chance", { 0.5f, 1.0f, 1.5f }, false },
        { "DegWeapUsableAt", "Progression", "$SKYB_settings_group_gear_degradation", Type::kNumber, Applier::kDegradation, "Breakage", "UsableAt", 0.2f, 1.0f, 0.05f, "pct", 0, Scope::kSave, "now", "$SKYB_settings_row_deg_weap_usable_at", { 0.4f, 0.6f, 0.8f }, false },
        { "CmbDamageTaken", "Combat", "$SKYB_settings_group_damage", Type::kNumber, Applier::kCombat, "Damage", "Taken", 0.25f, 3.0f, 0.05f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_cmb_damage_taken", { 0.75f, 1.0f, 1.5f }, false },
        { "CmbDamageDealt", "Combat", "$SKYB_settings_group_damage", Type::kNumber, Applier::kCombat, "Damage", "Dealt", 0.25f, 3.0f, 0.05f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_cmb_damage_dealt", { 1.25f, 1.0f, 0.8f }, false },
        { "CmbAllies", "Combat", "$SKYB_settings_group_damage", Type::kToggle, Applier::kCombat, "Damage", "Allies", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_cmb_allies", { 1.0f, 1.0f, 1.0f }, false },
        { "UiHudShow", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowBottomWidget", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_show", { 1.0f, 1.0f, 1.0f }, true },
        { "UiHudMode", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kChoice, Applier::kGlobalVar, "", "AHZActivationMode", 0.0f, 2.0f, 1.0f, "", 3, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_mode", { 1.0f, 0.0f, 0.0f }, false },
        { "UiHudDelay", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kNumber, Applier::kGlobalVar, "", "AHZDisplayDelay", 0.0f, 2.0f, 0.1f, "sec", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_delay", { 0.5f, 0.0f, 0.0f }, false },
        { "UiHudValueWeight", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowVW", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_value_weight", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudWeightClass", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowWeightClass", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_weight_class", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudTargetWeight", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowTargetWeight", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_target_weight", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudBooksRead", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowBooksRead", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_books_read", { 1.0f, 1.0f, 1.0f }, false },
        { "UiHudBookSkill", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowBookSkill", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_book_skill", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudEnchKnown", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnchantmentKnown", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_ench_known", { 1.0f, 1.0f, 1.0f }, false },
        { "UiHudIngredients", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowIngredientWidget", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_ingredients", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudEffects", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEffectsWidget", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_effects", { 0.0f, 0.0f, 1.0f }, false },
        { "UiHudCarried", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowInventoryCount", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_carried", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudEnemyLevel", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnemyLevel", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_enemy_level", { 0.0f, 0.0f, 1.0f }, false },
        { "UiHudEnemySoul", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnemySoulLevel", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_enemy_soul", { 0.0f, 0.0f, 1.0f }, false },
        { "UiHudEnemyStats", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnemyHealthStats", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_enemy_stats", { 0.0f, 1.0f, 1.0f }, false },
        { "UiHudEnemyMagicka", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnemyMagickaMeter", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_enemy_magicka", { 0.0f, 0.0f, 1.0f }, false },
        { "UiHudEnemyStamina", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kToggle, Applier::kGlobalVar, "", "AHZShowEnemyStaminaMeter", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_enemy_stamina", { 0.0f, 0.0f, 1.0f }, false },
        { "UiHudIconSize", "UI", "$SKYB_settings_group_item_info_more_hud", Type::kNumber, Applier::kGlobalVar, "", "AHZIconSize", 16.0f, 30.0f, 1.0f, "int", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_hud_icon_size", { 20.0f, 20.0f, 20.0f }, false },
        { "UiLootEnabled", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "SKYB_QuickLootEnabled", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_enabled", { 1.0f, 1.0f, 1.0f }, true },
        { "UiLootInCombat", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowInCombat", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_in_combat", { 0.0f, 1.0f, 1.0f }, false },
        { "UiLootWhenEmpty", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowWhenEmpty", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_when_empty", { 0.0f, 0.0f, 0.0f }, false },
        { "UiLootSneaking", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowWhenSneaking", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_sneaking", { 1.0f, 1.0f, 1.0f }, false },
        { "UiLootThirdPerson", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowInThirdPerson", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_third_person", { 1.0f, 1.0f, 1.0f }, false },
        { "UiLootMounted", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowWhenMounted", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_mounted", { 0.0f, 0.0f, 1.0f }, false },
        { "UiLootCorpses", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_EnableForCorpses", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_corpses", { 1.0f, 1.0f, 1.0f }, false },
        { "UiLootAnimals", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_EnableForAnimals", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_animals", { 0.0f, 1.0f, 1.0f }, false },
        { "UiLootScale", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kNumber, Applier::kQuickLoot, "", "QLIE_WindowScale", 0.5f, 2.0f, 0.05f, "mult", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_scale", { 1.0f, 1.0f, 1.0f }, false },
        { "UiLootLines", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kNumber, Applier::kQuickLoot, "", "QLIE_WindowMaxLines", 3.0f, 15.0f, 1.0f, "int", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_lines", { 5.0f, 7.0f, 7.0f }, false },
        { "UiLootIcons", "UI", "$SKYB_settings_group_loot_window_quick_loot", Type::kToggle, Applier::kQuickLoot, "", "QLIE_ShowIconItem", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "reload", "$SKYB_settings_row_ui_loot_icons", { 0.0f, 1.0f, 1.0f }, false },
        { "UiAchToasts", "UI", "$SKYB_settings_group_skyblivion", Type::kToggle, Applier::kSettingsIni, "Achievements", "toastNotifications", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_ui_ach_toasts", { 0.0f, 1.0f, 1.0f }, false },
        { "UiAchShared", "UI", "$SKYB_settings_group_skyblivion", Type::kChoice, Applier::kSettingsIni, "Achievements", "shared", 0.0f, 1.0f, 1.0f, "", 2, Scope::kGlobal, "now", "$SKYB_settings_row_ui_ach_shared", { 0.0f, 0.0f, 0.0f }, false },
        { "EcoGoldFound", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kEconomy, "Gold", "Loot", 0.1f, 3.0f, 0.1f, "mult", 0, Scope::kSave, "newloot", "$SKYB_settings_row_eco_gold_found", { 1.5f, 1.0f, 0.6f }, false },
        { "EcoMerchantGold", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kEconomy, "Gold", "Merchant", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "restock", "$SKYB_settings_row_eco_merchant_gold", { 1.5f, 1.0f, 0.75f }, false },
        { "EcoBuyPrices", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kEconomy, "Price", "Buy", 0.5f, 2.0f, 0.05f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_eco_buy_prices", { 0.85f, 1.0f, 1.25f }, false },
        { "EcoSellPrices", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kEconomy, "Price", "Sell", 0.25f, 2.0f, 0.05f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_eco_sell_prices", { 1.2f, 1.0f, 0.75f }, false },
        { "EcoEnchanted", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kChanceNone, "", "SKYBLLEnchGateChanceNone SKYBLLEnchChanceNone40 SKYBLLEnchChanceNone50 SKYBLLEnchChanceNone65 SKYBLLEnchChanceNone70 SKYBLLEnchChanceNone75 SKYBLLEnchChanceNone80 SKYBLLEnchChanceNone85 SKYBLLEnchChanceNone90", 0.0f, 2.0f, 0.25f, "mult", 0, Scope::kSave, "newloot", "$SKYB_settings_row_eco_enchanted", { 1.5f, 1.0f, 0.75f }, false },
        { "EcoRareFinds", "Progression", "$SKYB_settings_group_economy", Type::kNumber, Applier::kChanceNone, "", "SKYBLootChanceCommon SKYBLootChanceUncommon SKYBLootChanceRare SKYBLootChanceVeryRare SKYBLootRareChanceNone25 SKYBLootRareChanceNone50 SKYBLootRareChanceNone75 SKYBLootRareChanceNone85 SKYBLootRareChanceNone90 SKYBLootRareChanceNone91 SKYBLootRareChanceNone93 SKYBLootRareChanceNone95 SKYBLootRareChanceNone98", 0.0f, 2.0f, 0.25f, "mult", 0, Scope::kSave, "newloot", "$SKYB_settings_row_eco_rare_finds", { 1.25f, 1.0f, 0.75f }, false },
        { "PersuasionGain", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "General", "GainMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_gain", { 1.5f, 1.0f, 0.75f }, false },
        { "PersuasionLoss", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "General", "LossMult", 0.0f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_loss", { 0.75f, 1.0f, 1.5f }, false },
        { "PersuasionDecay", "Progression", "$SKYB_settings_group_persuasion", Type::kToggle, Applier::kPersuasion, "Decay", "WhileOpen", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_decay", { 0.0f, 1.0f, 1.0f }, false },
        { "PersuasionDecaySpeed", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "Decay", "RateMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_decay_speed", { 1.0f, 1.0f, 1.5f }, false },
        { "PersuasionPenalty", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "Penalty", "Strength", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_penalty", { 0.2f, 0.35f, 0.5f }, false },
        { "PersuasionBribeCost", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "Bribe", "CostMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_bribe_cost", { 0.75f, 1.0f, 1.5f }, false },
        { "PersuasionBribeGain", "Progression", "$SKYB_settings_group_persuasion", Type::kNumber, Applier::kPersuasion, "Bribe", "GainMult", 0.25f, 3.0f, 0.25f, "mult", 0, Scope::kSave, "now", "$SKYB_settings_row_persuasion_bribe_gain", { 1.25f, 1.0f, 0.75f }, false },
        { "CmbCreatureResistance", "Combat", "$SKYB_settings_group_creatures", Type::kChoice, Applier::kGlobalVar, "", "SKYBCreatureResistance", 0.0f, 3.0f, 1.0f, "", 4, Scope::kSave, "now", "$SKYB_settings_row_cmb_creature_resistance", { 1.0f, 2.0f, 3.0f }, false },
        { "CmbCreaturePowers", "Combat", "$SKYB_settings_group_creatures", Type::kChoice, Applier::kGlobalVar, "", "SKYBCreaturePowers", 0.0f, 3.0f, 1.0f, "", 4, Scope::kSave, "now", "$SKYB_settings_row_cmb_creature_powers", { 1.0f, 2.0f, 3.0f }, false },
        { "GameInvertY", "Game", "$SKYB_settings_group_controls", Type::kToggle, Applier::kGameIni, "", "bInvertYValues:Controls", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_invert_y", { 0.0f, 0.0f, 0.0f }, false },
        { "GameVibration", "Game", "$SKYB_settings_group_controls", Type::kToggle, Applier::kGameIni, "", "bGamePadRumble:Controls", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_vibration", { 1.0f, 1.0f, 1.0f }, false },
        { "GameMouseLook", "Game", "$SKYB_settings_group_controls", Type::kNumber, Applier::kGameIni, "", "fMouseHeadingSensitivity:Controls*fMouseHeadingSensitivityMax:Controls", 0.05f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_mouse_look", { 0.2f, 0.2f, 0.2f }, false },
        { "GamePadLook", "Game", "$SKYB_settings_group_controls", Type::kNumber, Applier::kGameIni, "", "fGamepadHeadingSensitivity:Controls", 0.05f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_pad_look", { 0.65f, 0.65f, 0.65f }, false },
        { "GameSaveRest", "Game", "$SKYB_settings_group_autosave", Type::kToggle, Applier::kGameIni, "", "bSaveOnRest:Main", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_save_rest", { 1.0f, 1.0f, 1.0f }, false },
        { "GameSaveWait", "Game", "$SKYB_settings_group_autosave", Type::kToggle, Applier::kGameIni, "", "bSaveOnWait:Main", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_save_wait", { 1.0f, 1.0f, 1.0f }, false },
        { "GameSaveTravel", "Game", "$SKYB_settings_group_autosave", Type::kToggle, Applier::kGameIni, "", "bSaveOnTravel:Main", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_save_travel", { 1.0f, 1.0f, 1.0f }, false },
        { "GameSavePause", "Game", "$SKYB_settings_group_autosave", Type::kChoice, Applier::kGameIni, "", "autosave", 0.0f, 6.0f, 1.0f, "", 7, Scope::kGlobal, "now", "$SKYB_settings_row_game_save_pause", { 2.0f, 2.0f, 2.0f }, false },
        { "GameMissingContent", "Game", "$SKYB_settings_group_autosave", Type::kToggle, Applier::kGameIni, "", "bCheckForMissingContentOnStartup:GamePlay", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_missing_content", { 1.0f, 1.0f, 1.0f }, false },
        { "GameBrightness", "Game", "$SKYB_settings_group_display", Type::kNumber, Applier::kGameIni, "", "fGamma:Display", 0.6f, 1.4f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_brightness", { 1.0f, 1.0f, 1.0f }, false },
        { "GameQuestMarkers", "Game", "$SKYB_settings_group_display", Type::kToggle, Applier::kGameIni, "", "bShowFloatingQuestMarkers:GamePlay", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_quest_markers", { 1.0f, 1.0f, 1.0f }, false },
        { "GameCrosshair", "Game", "$SKYB_settings_group_display", Type::kToggle, Applier::kGameIni, "", "bCrosshairEnabled:Main", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_crosshair", { 1.0f, 1.0f, 1.0f }, false },
        { "GameDialogueSubs", "Game", "$SKYB_settings_group_display", Type::kToggle, Applier::kGameIni, "", "bDialogueSubtitles:Interface", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_dialogue_subs", { 1.0f, 1.0f, 1.0f }, false },
        { "GameGeneralSubs", "Game", "$SKYB_settings_group_display", Type::kToggle, Applier::kGameIni, "", "bGeneralSubtitles:Interface", 0.0f, 1.0f, 1.0f, "", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_general_subs", { 1.0f, 1.0f, 1.0f }, false },
        { "GameHudOpacity", "Game", "$SKYB_settings_group_display", Type::kNumber, Applier::kGameIni, "", "fHUDOpacity:Main", 0.1f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_hud_opacity", { 1.0f, 1.0f, 1.0f }, false },
        { "GameActorFade", "Game", "$SKYB_settings_group_fade_distances", Type::kNumber, Applier::kGameIni, "", "fLODFadeOutMultActors:LOD", 5.0f, 15.0f, 1.0f, "mult", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_actor_fade", { 15.0f, 15.0f, 15.0f }, false },
        { "GameItemFade", "Game", "$SKYB_settings_group_fade_distances", Type::kNumber, Applier::kGameIni, "", "fLODFadeOutMultItems:LOD", 1.5f, 10.0f, 0.5f, "mult", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_item_fade", { 10.0f, 10.0f, 10.0f }, false },
        { "GameObjectFade", "Game", "$SKYB_settings_group_fade_distances", Type::kNumber, Applier::kGameIni, "", "fLODFadeOutMultObjects:LOD", 5.0f, 30.0f, 1.0f, "mult", 0, Scope::kGlobal, "now", "$SKYB_settings_row_game_object_fade", { 15.0f, 15.0f, 15.0f }, false },
        { "GameSurvival", "Game", "$SKYB_settings_group_survival", Type::kToggle, Applier::kGameGlobal, "", "Survival_ModeToggle", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_game_survival", { 0.0f, 0.0f, 0.0f }, false },
        { "GameEmperorRestored", "Game", "$SKYB_settings_group_tutorial", Type::kToggle, Applier::kGameGlobal, "", "SKYBCGEmperorUseCutDialogue", 0.0f, 1.0f, 1.0f, "", 0, Scope::kSave, "now", "$SKYB_settings_row_game_emperor_restored", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioMaster", "Audio", "$SKYB_settings_group_sounds", Type::kNumber, Applier::kSound, "", "master", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_master", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioVoice", "Audio", "$SKYB_settings_group_sounds", Type::kNumber, Applier::kSound, "", "Skyrim.esm:0876BD", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_voice", { 0.8f, 0.8f, 0.8f }, false },
        { "AudioCat071E64", "Audio", "$SKYB_settings_group_sounds", Type::kNumber, Applier::kSound, "", "Skyrim.esm:071E64", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_cat071_e64", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioEffects", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "Skyrim.esm:0172A1", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_effects", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioUI", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "Skyrim.esm:064451", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_ui", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioCat0F5FFC", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "Skyrim.esm:0F5FFC", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_cat0_f5_ffc", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioCombat", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "SKYBAudioCategoryCombat", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_combat", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioWorld", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "SKYBAudioCategoryWorld", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_world", { 1.0f, 1.0f, 1.0f }, false },
        { "AudioAmbience", "Audio", "$SKYB_settings_group_effects", Type::kNumber, Applier::kSound, "", "SKYBAudioCategoryAmbience", 0.0f, 1.0f, 0.05f, "pct", 0, Scope::kGlobal, "now", "$SKYB_settings_row_audio_ambience", { 1.0f, 1.0f, 1.0f }, false },
    } };

    // ---- hotkeys (Hotkeys.csv / HotkeyGroups.csv; only wired actions) ----
    struct KeyName
    {
        int         code;     // Flash key code the menus see; gamepad 96..107
        const char* display;
        const char* glyph;    // SKYBLibInputGlyphs export (gamepad: 360_ name; PS3_ = same suffix)
        bool        pad;
    };
    inline constexpr std::array<KeyName, 92> kKeyNames{ {
        { 9, "Tab", "Tab", false },
        { 13, "Enter", "Enter", false },
        { 27, "Esc", "Esc", false },
        { 32, "Space", "Space", false },
        { 8, "Backspace", "Backspace", false },
        { 16, "Shift", "L-Shift", false },
        { 17, "Ctrl", "L-Ctrl", false },
        { 18, "Alt", "L-Alt", false },
        { 19, "Pause", "Pause", false },
        { 20, "Caps Lock", "CapsLock", false },
        { 33, "Page Up", "PgUp", false },
        { 34, "Page Down", "PgDn", false },
        { 35, "End", "End", false },
        { 36, "Home", "Home", false },
        { 37, "Left", "Left", false },
        { 38, "Up", "Up", false },
        { 39, "Right", "Right", false },
        { 40, "Down", "Down", false },
        { 45, "Insert", "Insert", false },
        { 46, "Delete", "Delete", false },
        { 145, "Scroll Lock", "ScrollLock", false },
        { 186, ";", "Semicolon", false },
        { 187, "=", "Equal", false },
        { 188, ",", "Comma", false },
        { 189, "-", "Hyphen", false },
        { 190, ".", "Period", false },
        { 191, "/", "Slash", false },
        { 192, "`", "Tilde", false },
        { 219, "[", "Bracketleft", false },
        { 220, "\\", "Backslash", false },
        { 221, "]", "Bracketright", false },
        { 222, "'", "Quotesingle", false },
        { 65, "A", "A", false },
        { 66, "B", "B", false },
        { 67, "C", "C", false },
        { 68, "D", "D", false },
        { 69, "E", "E", false },
        { 70, "F", "F", false },
        { 71, "G", "G", false },
        { 72, "H", "H", false },
        { 73, "I", "I", false },
        { 74, "J", "J", false },
        { 75, "K", "K", false },
        { 76, "L", "L", false },
        { 77, "M", "M", false },
        { 78, "N", "N", false },
        { 79, "O", "O", false },
        { 80, "P", "P", false },
        { 81, "Q", "Q", false },
        { 82, "R", "R", false },
        { 83, "S", "S", false },
        { 84, "T", "T", false },
        { 85, "U", "U", false },
        { 86, "V", "V", false },
        { 87, "W", "W", false },
        { 88, "X", "X", false },
        { 89, "Y", "Y", false },
        { 90, "Z", "Z", false },
        { 48, "0", "0", false },
        { 49, "1", "1", false },
        { 50, "2", "2", false },
        { 51, "3", "3", false },
        { 52, "4", "4", false },
        { 53, "5", "5", false },
        { 54, "6", "6", false },
        { 55, "7", "7", false },
        { 56, "8", "8", false },
        { 57, "9", "9", false },
        { 112, "F1", "F1", false },
        { 113, "F2", "F2", false },
        { 114, "F3", "F3", false },
        { 115, "F4", "F4", false },
        { 116, "F5", "F5", false },
        { 117, "F6", "F6", false },
        { 118, "F7", "F7", false },
        { 119, "F8", "F8", false },
        { 120, "F9", "F9", false },
        { 121, "F10", "F10", false },
        { 122, "F11", "F11", false },
        { 123, "F12", "F12", false },
        { 96, "A", "360_A", true },
        { 97, "B", "360_B", true },
        { 98, "X", "360_X", true },
        { 99, "Y", "360_Y", true },
        { 100, "LB", "360_LB", true },
        { 101, "LT", "360_LT", true },
        { 102, "L3", "360_L3", true },
        { 103, "RB", "360_RB", true },
        { 104, "RT", "360_RT", true },
        { 105, "R3", "360_R3", true },
        { 106, "Start", "360_Start", true },
        { 107, "Back", "360_Back", true },
    } };
    // in-world keys: DirectInput scan codes + SKSE gamepad codes
    inline constexpr std::array<KeyName, 92> kGameKeyNames{ {
        { 15, "Tab", "Tab", false },
        { 28, "Enter", "Enter", false },
        { 1, "Esc", "Esc", false },
        { 57, "Space", "Space", false },
        { 14, "Backspace", "Backspace", false },
        { 42, "Shift", "L-Shift", false },
        { 29, "Ctrl", "L-Ctrl", false },
        { 56, "Alt", "L-Alt", false },
        { 197, "Pause", "Pause", false },
        { 58, "Caps Lock", "CapsLock", false },
        { 201, "Page Up", "PgUp", false },
        { 209, "Page Down", "PgDn", false },
        { 207, "End", "End", false },
        { 199, "Home", "Home", false },
        { 203, "Left", "Left", false },
        { 200, "Up", "Up", false },
        { 205, "Right", "Right", false },
        { 208, "Down", "Down", false },
        { 210, "Insert", "Insert", false },
        { 211, "Delete", "Delete", false },
        { 70, "Scroll Lock", "ScrollLock", false },
        { 39, ";", "Semicolon", false },
        { 13, "=", "Equal", false },
        { 51, ",", "Comma", false },
        { 12, "-", "Hyphen", false },
        { 52, ".", "Period", false },
        { 53, "/", "Slash", false },
        { 41, "`", "Tilde", false },
        { 26, "[", "Bracketleft", false },
        { 43, "\\", "Backslash", false },
        { 27, "]", "Bracketright", false },
        { 40, "'", "Quotesingle", false },
        { 30, "A", "A", false },
        { 48, "B", "B", false },
        { 46, "C", "C", false },
        { 32, "D", "D", false },
        { 18, "E", "E", false },
        { 33, "F", "F", false },
        { 34, "G", "G", false },
        { 35, "H", "H", false },
        { 23, "I", "I", false },
        { 36, "J", "J", false },
        { 37, "K", "K", false },
        { 38, "L", "L", false },
        { 50, "M", "M", false },
        { 49, "N", "N", false },
        { 24, "O", "O", false },
        { 25, "P", "P", false },
        { 16, "Q", "Q", false },
        { 19, "R", "R", false },
        { 31, "S", "S", false },
        { 20, "T", "T", false },
        { 22, "U", "U", false },
        { 47, "V", "V", false },
        { 17, "W", "W", false },
        { 45, "X", "X", false },
        { 21, "Y", "Y", false },
        { 44, "Z", "Z", false },
        { 11, "0", "0", false },
        { 2, "1", "1", false },
        { 3, "2", "2", false },
        { 4, "3", "3", false },
        { 5, "4", "4", false },
        { 6, "5", "5", false },
        { 7, "6", "6", false },
        { 8, "7", "7", false },
        { 9, "8", "8", false },
        { 10, "9", "9", false },
        { 59, "F1", "F1", false },
        { 60, "F2", "F2", false },
        { 61, "F3", "F3", false },
        { 62, "F4", "F4", false },
        { 63, "F5", "F5", false },
        { 64, "F6", "F6", false },
        { 65, "F7", "F7", false },
        { 66, "F8", "F8", false },
        { 67, "F9", "F9", false },
        { 68, "F10", "F10", false },
        { 87, "F11", "F11", false },
        { 88, "F12", "F12", false },
        { 276, "A", "360_A", true },
        { 277, "B", "360_B", true },
        { 278, "X", "360_X", true },
        { 279, "Y", "360_Y", true },
        { 274, "LB", "360_LB", true },
        { 280, "LT", "360_LT", true },
        { 272, "L3", "360_L3", true },
        { 275, "RB", "360_RB", true },
        { 281, "RT", "360_RT", true },
        { 273, "R3", "360_R3", true },
        { 270, "Start", "360_Start", true },
        { 271, "Back", "360_Back", true },
    } };

    struct HotkeyGroupDef
    {
        const char*         id;
        const char*         label;  // string key
        const char*         menu;   // the IMenu that asks for these bindings
        std::array<int, 16> reservedPc;   // fixed keys of that menu, -1 = unused
        std::array<int, 12> reservedPad;
        const char*         links;  // groups live at the same time (space-separated); their keys are refused
        bool                game;   // in-world keys (kGameKeyNames codes) instead of menu keys
    };
    inline constexpr std::array<HotkeyGroupDef, 17> kHotkeyGroups{ {
        { "shared", "$SKYB_settings_hkgroup_shared", "", { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "settings", "$SKYB_settings_hkgroup_settings", "SKYBSettingsMenu", { 13, 27, 9, 37, 39, 38, 40, 87, 83, 65, 68, 69, 33, 34, 36, 35 }, { 96, 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "repair", "$SKYB_settings_hkgroup_repair", "SKYBRepairMenu", { 13, 27, 37, 39, 38, 40, 87, 83, 33, 34, 36, 35, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "navbar", "$SKYB_settings_hkgroup_navbar", "CustomMenu", { 13, 27, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "character skills perks", false },
        { "character", "$SKYB_settings_hkgroup_character", "CustomMenu", { 13, 27, 9, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "navbar", false },
        { "skills", "$SKYB_settings_hkgroup_skills", "CustomMenu", { 13, 37, 39, 38, 40, 81, 69, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "navbar", false },
        { "perks", "$SKYB_settings_hkgroup_perks", "CustomMenu", { 13, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "navbar", false },
        { "birthsign", "$SKYB_settings_hkgroup_birthsign", "CustomMenu", { 13, 27, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 96, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "class", "$SKYB_settings_hkgroup_class", "CustomMenu", { 13, 27, 9, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 96, 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "dialogue", "$SKYB_settings_hkgroup_dialogue", "Dialogue Menu", { 13, 32, 27, 9, 37, 39, 38, 40, 87, 65, 83, 68, 69, -1, -1, -1 }, { 96, 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "sigil", "$SKYB_settings_hkgroup_sigil", "CustomMenu", { 13, 27, 37, 39, 38, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 96, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "levelup", "$SKYB_settings_hkgroup_levelup", "CustomMenu", { 13, 27, 9, 37, 39, 38, 40, 87, 83, 65, 68, -1, -1, -1, -1, -1 }, { 96, 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "start_saves", "$SKYB_settings_hkgroup_start_saves", "Main Menu", { 13, 27, 9, 37, 39, 38, 40, 87, 65, 83, 68, 69, 46, 33, 34, -1 }, { 96, 97, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "start_new", "$SKYB_settings_hkgroup_start_new", "Main Menu", { 13, 27, 9, 37, 39, 38, 40, 87, 65, 83, 68, 69, 33, 34, -1, -1 }, { 96, 97, 106, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "", false },
        { "race", "$SKYB_settings_hkgroup_race", "RaceSex Menu", { 13, 27, 9, 82, 37, 39, 38, 40, 87, 65, 83, 68, 33, 34, -1, -1 }, { 96, 97, 98, 101, 104, 106, 107, -1, -1, -1, -1, -1 }, "", false },
        { "lootwindow", "$SKYB_settings_hkgroup_lootwindow", "World", { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "hud", true },
        { "hud", "$SKYB_settings_hkgroup_hud", "World", { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, "lootwindow", true },
    } };

    struct HotkeyDef
    {
        const char* id;     // stored as SKYBSettings.ini [Hotkeys] <id>=<pc>,<pad>
        const char* group;
        const char* label;  // string key; <label>_desc = help text
        int         pc;     // default key code, -1 = none
        int         pad;    // default button code, -1 = none
        std::uint8_t devices;     // 0 both, 1 keyboard only, 2 gamepad only
        const char* pcTargets;    // in-world: where the key goes (quickloot:<property> / global:<editor id>, space-separated)
        const char* padTargets;
        const char* shares;       // shared action (group "shared") this one follows, "" = none
        std::uint8_t shareMask;   // devices it follows the shared action on: 1 keyboard, 2 gamepad
    };
    inline constexpr std::array<HotkeyDef, 64> kHotkeys{ {
        { "UiPrimary", "shared", "$SKYB_settings_hotkey_ui_primary", 69, 96, 0, "", "", "", 0 },
        { "UiSecondary", "shared", "$SKYB_settings_hotkey_ui_secondary", 82, 98, 0, "", "", "", 0 },
        { "UiThird", "shared", "$SKYB_settings_hotkey_ui_third", 70, 99, 0, "", "", "", 0 },
        { "UiCycle1Prev", "shared", "$SKYB_settings_hotkey_ui_cycle1_prev", 90, 101, 0, "", "", "", 0 },
        { "UiCycle1Next", "shared", "$SKYB_settings_hotkey_ui_cycle1_next", 88, 104, 0, "", "", "", 0 },
        { "UiCycle2Prev", "shared", "$SKYB_settings_hotkey_ui_cycle2_prev", 67, 100, 0, "", "", "", 0 },
        { "UiCycle2Next", "shared", "$SKYB_settings_hotkey_ui_cycle2_next", 86, 103, 0, "", "", "", 0 },
        { "UiInfo", "shared", "$SKYB_settings_hotkey_ui_info", 73, 105, 0, "", "", "", 0 },
        { "UiClose", "shared", "$SKYB_settings_hotkey_ui_close", 9, 97, 0, "", "", "", 0 },
        { "SetReset", "settings", "$SKYB_settings_hotkey_set_reset", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "SetCatPrev", "settings", "$SKYB_settings_hotkey_set_cat_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "SetCatNext", "settings", "$SKYB_settings_hotkey_set_cat_next", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "RepStrike", "repair", "$SKYB_settings_hotkey_rep_strike", -1, -1, 0, "", "", "UiPrimary", 3 },
        { "RepLimit", "repair", "$SKYB_settings_hotkey_rep_limit", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "RepHammerPrev", "repair", "$SKYB_settings_hotkey_rep_hammer_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "RepHammerNext", "repair", "$SKYB_settings_hotkey_rep_hammer_next", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "RepClose", "repair", "$SKYB_settings_hotkey_rep_close", -1, -1, 0, "", "", "UiClose", 3 },
        { "NavTabPrev", "navbar", "$SKYB_settings_hotkey_nav_tab_prev", -1, -1, 0, "", "", "UiCycle1Prev", 3 },
        { "NavTabNext", "navbar", "$SKYB_settings_hotkey_nav_tab_next", -1, -1, 0, "", "", "UiCycle1Next", 3 },
        { "CharTooltip", "character", "$SKYB_settings_hotkey_char_tooltip", -1, -1, 0, "", "", "UiInfo", 3 },
        { "CharDetails", "character", "$SKYB_settings_hotkey_char_details", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "CharPagePrev", "character", "$SKYB_settings_hotkey_char_page_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "CharPageNext", "character", "$SKYB_settings_hotkey_char_page_next", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "SkillClose", "skills", "$SKYB_settings_hotkey_skill_close", -1, -1, 0, "", "", "UiClose", 1 },
        { "SkillMastery", "skills", "$SKYB_settings_hotkey_skill_mastery", -1, -1, 0, "", "", "UiPrimary", 2 },
        { "SkillTooltip", "skills", "$SKYB_settings_hotkey_skill_tooltip", -1, -1, 0, "", "", "UiInfo", 3 },
        { "PerkClose", "perks", "$SKYB_settings_hotkey_perk_close", -1, -1, 0, "", "", "UiClose", 1 },
        { "PerkAcquire", "perks", "$SKYB_settings_hotkey_perk_acquire", -1, -1, 0, "", "", "UiPrimary", 2 },
        { "PerkRank", "perks", "$SKYB_settings_hotkey_perk_rank", -1, -1, 0, "", "", "UiThird", 3 },
        { "PerkTooltip", "perks", "$SKYB_settings_hotkey_perk_tooltip", -1, -1, 0, "", "", "UiInfo", 3 },
        { "PerkTreePrev", "perks", "$SKYB_settings_hotkey_perk_tree_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "PerkTreeNext", "perks", "$SKYB_settings_hotkey_perk_tree_next", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "BirthDone", "birthsign", "$SKYB_settings_hotkey_birth_done", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "BirthTipPrev", "birthsign", "$SKYB_settings_hotkey_birth_tip_prev", -1, -1, 0, "", "", "UiCycle1Prev", 3 },
        { "BirthTipNext", "birthsign", "$SKYB_settings_hotkey_birth_tip_next", -1, -1, 0, "", "", "UiCycle1Next", 3 },
        { "ClassDone", "class", "$SKYB_settings_hotkey_class_done", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "ClassTooltip", "class", "$SKYB_settings_hotkey_class_tooltip", -1, -1, 0, "", "", "UiThird", 3 },
        { "ClassPrev", "class", "$SKYB_settings_hotkey_class_prev", -1, -1, 0, "", "", "UiCycle1Prev", 3 },
        { "ClassNext", "class", "$SKYB_settings_hotkey_class_next", -1, -1, 0, "", "", "UiCycle1Next", 3 },
        { "ClassCreateTooltip", "class", "$SKYB_settings_hotkey_class_create_tooltip", -1, -1, 0, "", "", "UiInfo", 3 },
        { "ClassArtEmblem", "class", "$SKYB_settings_hotkey_class_art_emblem", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "ClassArtImage", "class", "$SKYB_settings_hotkey_class_art_image", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "DlgPersuade", "dialogue", "$SKYB_settings_hotkey_dlg_persuade", 82, 98, 0, "", "", "", 0 },
        { "DlgBarter", "dialogue", "$SKYB_settings_hotkey_dlg_barter", 66, 99, 0, "", "", "", 0 },
        { "DlgTraining", "dialogue", "$SKYB_settings_hotkey_dlg_training", 84, 101, 0, "", "", "", 0 },
        { "DlgRepair", "dialogue", "$SKYB_settings_hotkey_dlg_repair", 70, 104, 0, "", "", "", 0 },
        { "DlgRecharge", "dialogue", "$SKYB_settings_hotkey_dlg_recharge", 67, 100, 0, "", "", "", 0 },
        { "SigEnchant", "sigil", "$SKYB_settings_hotkey_sig_enchant", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "SigReroll", "sigil", "$SKYB_settings_hotkey_sig_reroll", -1, -1, 0, "", "", "UiThird", 3 },
        { "SigTabPrev", "sigil", "$SKYB_settings_hotkey_sig_tab_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "SigTabNext", "sigil", "$SKYB_settings_hotkey_sig_tab_next", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "SigClose", "sigil", "$SKYB_settings_hotkey_sig_close", -1, -1, 0, "", "", "UiClose", 3 },
        { "LevelConfirm", "levelup", "$SKYB_settings_hotkey_level_confirm", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "LevelAnswer", "levelup", "$SKYB_settings_hotkey_level_answer", -1, -1, 0, "", "", "UiPrimary", 1 },
        { "StartDelete", "start_saves", "$SKYB_settings_hotkey_start_delete", -1, -1, 0, "", "", "UiThird", 3 },
        { "StartDefaults", "start_new", "$SKYB_settings_hotkey_start_defaults", -1, -1, 0, "", "", "UiSecondary", 3 },
        { "RaceInfo", "race", "$SKYB_settings_hotkey_race_info", -1, -1, 0, "", "", "UiInfo", 3 },
        { "RaceOrigin", "race", "$SKYB_settings_hotkey_race_origin", -1, -1, 0, "", "", "UiCycle2Next", 3 },
        { "RaceOriginPrev", "race", "$SKYB_settings_hotkey_race_origin_prev", -1, -1, 0, "", "", "UiCycle2Prev", 3 },
        { "LootTake", "lootwindow", "$SKYB_settings_hotkey_loot_take", 18, 276, 0, "quickloot:QLIE_KeybindingTake quickloot:QLIE_KeybindingUse", "quickloot:QLIE_KeybindingTakeGamepad", "", 0 },
        { "LootTakeAll", "lootwindow", "$SKYB_settings_hotkey_loot_take_all", 16, 278, 0, "quickloot:QLIE_KeybindingTakeAll", "quickloot:QLIE_KeybindingTakeAllGamepad", "", 0 },
        { "LootTransfer", "lootwindow", "$SKYB_settings_hotkey_loot_transfer", 19, 271, 0, "quickloot:QLIE_KeybindingTransfer", "quickloot:QLIE_KeybindingTransferGamepad", "", 0 },
        { "LootUse", "lootwindow", "$SKYB_settings_hotkey_loot_use", -1, 279, 2, "", "quickloot:QLIE_KeybindingUseGamepad", "", 0 },
        { "HudToggle", "hud", "$SKYB_settings_hotkey_hud_toggle", -1, -1, 1, "global:AHZHotKey", "", "", 0 },
    } };
}
