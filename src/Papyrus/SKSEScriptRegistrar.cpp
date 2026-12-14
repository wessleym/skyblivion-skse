#include "SKSEScriptRegistrar.h"
#include "FormUtility.h"
#include "GameUtility.h"
#include "ObjectReferenceUtility.h"
#include "QuestUtility.h"
#ifndef SKYBLIVION_TRANSPILED
#include "FileUtility.h"
#include "MenuDataUtility.h"
#include "MouseUtility.h"
#include "SkillUtility.h"
#include "UILauncher.h"
#include "Achievements/AchievementService.h"
#include "UIs/Scaleform/ScrollCraft/ScrollRecipeStore.h"
#endif

namespace Papyrus
{
    static bool RegisterFuncs(RE::BSScript::Internal::VirtualMachine* vm) {
        Log::INFO("SKSEScriptRegistrar: Registering Custom Functions...");
        //The natives the transpiled scripts call: SKYBFormUtility, SKYBGameUtility, SKYBObjectReferenceUtility and SKYBQuestUtility.
        FormUtility::Register(vm);
        GameUtility::Register(vm);
        ObjectReferenceUtility::Register(vm);
        QuestUtility::Register(vm);
#ifndef SKYBLIVION_TRANSPILED
        FileUtility::Register(vm);
        //SKYBMenuData.BaseValues / TuningValues: a menu's opening values in one call each.
        MenuDataUtility::Register(vm);
        MouseUtility::Register(vm);
        SkillUtility::Register(vm);
        UILauncher::Register(vm);
        //SKYBAchievements.Unlock, its only native (Source\Scripts\SKYBAchievements.psc).
        Achievements::AchievementService::RegisterPapyrus(vm);
        //SKYBScrollCraftData.GetStatus and the rest: the scroll recipes from recipes.json (Source\Scripts\SKYBScrollCraftData.psc).
        ScrollCraft::ScrollRecipeStore::RegisterPapyrus(vm);
#endif
        Log::INFO("SKSEScriptRegistrar: Registering Custom Functions Complete");
        return true;
    }

    bool SKSEScriptRegistrar::Initialize() {
        if (!SKSE::GetPapyrusInterface()->Register(RegisterFuncs)) {
            Log::CRITICAL("SKSEScriptRegistrar: Failed to Invoke SKSE::GetPapyrusInterface()->Register");
            return false;
        }
        return true;
    }

    RE::SCRIPT_FUNCTION* SKSEScriptRegistrar::LocateFunction(std::string_view functionName) {
        RE::SCRIPT_FUNCTION* function = RE::SCRIPT_FUNCTION::LocateScriptCommand(functionName);
        if (function != nullptr) {
            Log::INFO("SKSEScriptRegistrar: Found {} Function", functionName);
        } else {
            Log::ERROR("SKSEScriptRegistrar: Could Not Find {} Function", functionName);
        }
        return function;
    }
}
