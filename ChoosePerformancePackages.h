#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define _ChoosePerformancePackages_bBrowsingIndividualParts 0x83855D
#define _ChoosePerformancePackages_CurrentPackageType 0x838994

#define _PPCustomizePackage_vtbl 0x79B604
#define _PPPackage_vtbl 0x79B60C
#define _PPReturnToStock_vtbl 0x79B614

#define _PerformancePackageList 0x8383F8
#define _NumPerfPackages 0x8383FC

DWORD __fastcall ChoosePerformancePackages_GetIconForPackageType(ChoosePerformancePackages* screen, void* EDX_Unused, int type)
{
    DWORD result = 0; // eax

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    switch (type)
    {
    case 0: // Weight Reduction
        result = CarConfigs[CarTypeID].Icons.PerformanceWeightReduction;
        break;
    case 1: // Transmission
        result = CarConfigs[CarTypeID].Icons.PerformanceTransmission;
        break;
    case 2: // NOS
        result = CarConfigs[CarTypeID].Icons.PerformanceNitrous;
        break;
    case 3: // Engine
        result = CarConfigs[CarTypeID].Icons.PerformanceEngine;
        break;
    case 4: // Induction
        result = UsesSupercharger(CarTypeID)
            ? CarConfigs[CarTypeID].Icons.PerformanceSupercharger
            : CarConfigs[CarTypeID].Icons.PerformanceTurbo;
        break;
    case 5: // Chassis
        result = CarConfigs[CarTypeID].Icons.PerformanceChassis;
        break;
    case 6: // Brakes
        result = CarConfigs[CarTypeID].Icons.PerformanceBrakes;
        break;
    case 7: // ECU
        result = CarConfigs[CarTypeID].Icons.PerformanceECU;
        break;
    case 8: // Tires
        result = CarConfigs[CarTypeID].Icons.PerformanceTires;
        break;
    case 9: // Aerodynamics
        result = CarConfigs[CarTypeID].Icons.PerformanceAerodynamics;
        break;
    }
    return result;
}

DWORD __fastcall ChoosePerformancePackages_GetLangHashForPackageType(ChoosePerformancePackages* screen, void* EDX_Unused, int type)
{
    DWORD result = 0; // eax

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    switch (type)
    {
    case 0: // Weight Reduction
        result = CarConfigs[CarTypeID].Names.PerformanceWeightReduction;
        break;
    case 1: // Transmission
        result = CarConfigs[CarTypeID].Names.PerformanceTransmission;
        break;
    case 2: // NOS
        result = CarConfigs[CarTypeID].Names.PerformanceNitrous;
        break;
    case 3: // Engine
        result = CarConfigs[CarTypeID].Names.PerformanceEngine;
        break;
    case 4: // Induction
        result = UsesSupercharger(CarTypeID) 
            ? CarConfigs[CarTypeID].Names.PerformanceSupercharger
            : CarConfigs[CarTypeID].Names.PerformanceTurbo;
        break;
    case 5: // Chassis
        result = CarConfigs[CarTypeID].Names.PerformanceChassis;
        break;
    case 6: // Brakes
        result = CarConfigs[CarTypeID].Names.PerformanceBrakes;
        break;
    case 7: // ECU
        result = CarConfigs[CarTypeID].Names.PerformanceECU;
        break;
    case 8: // Tires
        result = CarConfigs[CarTypeID].Names.PerformanceTires;
        break;
    case 9: // Aerodynamics
        result = CarConfigs[CarTypeID].Names.PerformanceAerodynamics;
        break;
    }
    return result;
}

DWORD __fastcall ChoosePerformancePackages_GetIconForPackageLevel(ChoosePerformancePackages* screen, void* EDX_Unused, int type, int level)
{
    DWORD result = 0; // eax

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    switch (type)
    {
    case 0: // Weight Reduction
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceWeightReductionLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceWeightReductionLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceWeightReductionLevel3;
            break;
        }
        break;
    case 1: // Transmission
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceTransmissionLevel3;
            break;
        }
        break;
    case 2: // NOS
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceNitrousLevel3;
            break;
        }
        break;
    case 3: // Engine
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceEngineLevel3;
            break;
        }
        break;
    case 4: // Induction
        switch (level)
        {
        case 1:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel1
                : CarConfigs[CarTypeID].Icons.PerformanceTurboLevel1;
            break;
        case 2:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel2
                : CarConfigs[CarTypeID].Icons.PerformanceTurboLevel2;
            break;
        case 3:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Icons.PerformanceSuperchargerLevel3
                : CarConfigs[CarTypeID].Icons.PerformanceTurboLevel3;
            break;
        }
        break;
    case 5: // Chassis
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceChassisLevel3;
            break;
        }
        break;
    case 6: // Brakes
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceBrakesLevel3;
            break;
        }
        break;
    case 7: // ECU
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceECULevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceECULevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceECULevel3;
            break;
        }
        break;
    case 8: // Tires
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceTiresLevel3;
            break;
        }
        break;
    case 9: // Aerodynamics
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Icons.PerformanceAerodynamicsLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Icons.PerformanceAerodynamicsLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Icons.PerformanceAerodynamicsLevel3;
            break;
        }
        break;
    }
    return result;
}

DWORD __fastcall ChoosePerformancePackages_GetLangHashForPackageLevel(ChoosePerformancePackages* screen, void* EDX_Unused, int type, int level)
{
    DWORD result = 0; // eax

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    switch (type)
    {
    case 0: // Weight Reduction
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceWeightReductionLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceWeightReductionLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceWeightReductionLevel3;
            break;
        }
        break;
    case 1: // Transmission
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceTransmissionLevel3;
            break;
        }
        break;
    case 2: // NOS
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceNitrousLevel3;
            break;
        }
        break;
    case 3: // Engine
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceEngineLevel3;
            break;
        }
        break;
    case 4: // Induction
        switch (level)
        {
        case 1:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel1
                : CarConfigs[CarTypeID].Names.PerformanceTurboLevel1;
            break;
        case 2:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel2
                : CarConfigs[CarTypeID].Names.PerformanceTurboLevel2;
            break;
        case 3:
            result = UsesSupercharger(CarTypeID)
                ? CarConfigs[CarTypeID].Names.PerformanceSuperchargerLevel3
                : CarConfigs[CarTypeID].Names.PerformanceTurboLevel3;
            break;
        }
        break;
    case 5: // Chassis
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceChassisLevel3;
            break;
        }
        break;
    case 6: // Brakes
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceBrakesLevel3;
            break;
        }
        break;
    case 7: // ECU
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceECULevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceECULevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceECULevel3;
            break;
        }
        break;
    case 8: // Tires
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceTiresLevel3;
            break;
        }
        break;
    case 9: // Aerodynamics
        switch (level)
        {
        case 1:
            result = CarConfigs[CarTypeID].Names.PerformanceAerodynamicsLevel1;
            break;
        case 2:
            result = CarConfigs[CarTypeID].Names.PerformanceAerodynamicsLevel2;
            break;
        case 3:
            result = CarConfigs[CarTypeID].Names.PerformanceAerodynamicsLevel3;
            break;
        }
        break;
    }
    return result;
}

int GetEndPerfPackageEnum()
{
    if (*(int*)0x863444 && *(int*)0x86344C && *(DWORD*)(*(int*)0x86344C + 56) == CT_bStringHash("CC_MEGALOW")) return 3;
    return 4;
}

void __fastcall ChoosePerformancePackages_AddIndividualPartsOption(ChoosePerformancePackages* screen, void* EDX_Unused, DWORD icon, DWORD text)
{
    PPCustomizePackage* option = (PPCustomizePackage*)j__malloc(sizeof(PPCustomizePackage));

    if (option)
    {
        IconOption_Init(option, _PPCustomizePackage_vtbl, icon, text, 0, false, true);
        option->OptionKind = 0;
    }
    IconScrollerMenu_AddOption(screen, option);
}

void __fastcall ChoosePerformancePackages_AddPackageOption(ChoosePerformancePackages* screen, void* EDX_Unused, DWORD icon, DWORD text, PerformancePackage* package, int upgrade_level)
{
    PPPackage* option = (PPPackage*)j__malloc(sizeof(PPPackage)); // 0x50

    if (option)
    {
        IconOption_Init(option, _PPPackage_vtbl, icon, text, 0, false, true);
        option->OptionKind = 1;
        option->ThePackage = package;

        if (package) option->Locked = UnlockSystem_IsPerfPackageUnlocked(CarCustomizeManager_GetPartUnlockFilter(), package->Type, upgrade_level, *(int*)0x8389B0) == 0;
    }
    IconScrollerMenu_AddOption(screen, option);
}

void __fastcall ChoosePerformancePackages_AddReturnToStockOption(ChoosePerformancePackages* screen, void* EDX_Unused, DWORD icon, DWORD text)
{
    PPReturnToStock* option = (PPReturnToStock*)j__malloc(sizeof(PPReturnToStock));

    if (option)
    {
        IconOption_Init(option, _PPReturnToStock_vtbl, icon, text, 0, false, true);
        option->OptionKind = 2;
    }
    IconScrollerMenu_AddOption(screen, option);
}

void __fastcall ChoosePerformancePackages_Setup(ChoosePerformancePackages* screen, void* EDX_Unused)
{
    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    //char buf[64];
    //DWORD Icon, Text;

    ChoosePerformancePackages_AddIndividualPartsOption(
        screen,
        EDX_Unused,
        ChoosePerformancePackages_GetIconForPackageType(screen, EDX_Unused, *(int*)_ChoosePerformancePackages_CurrentPackageType), // PERFORMANCE_ICON_CHOOSE_SPECIFIC_PARTS
        CT_bStringHash("PERFORMANCE_CHOOSE_SPECIFIC"));

    bool PacksAvailable = 1;

    if (*(int*)_FEDatabase == 1 && *(int*)0x83898C == 1)
    {
        PacksAvailable = 0;
        screen->field_162 = 1;
    }
    *(int*)_ChoosePerformancePackages_bBrowsingIndividualParts = 1;

    if (PacksAvailable)
    {
        for (int i = 1; i < GetEndPerfPackageEnum(); i++)
        {
            PerformancePackage* PerfPack = GetPerformancePackage_Type_Level(*(int*)_ChoosePerformancePackages_CurrentPackageType, i);

            //if (PerfPack)
            {
                /*snprintf(buf, sizeof(buf) - 1, "PERFORMANCE_PACKAGE_%d", i);
                Text = bStringHash(buf);
                snprintf(buf, sizeof(buf) - 1, "PERFORMANCE_ICON_PACKAGE_%d", i);
                Icon = bStringHash(buf);
                */
                ChoosePerformancePackages_AddPackageOption(
                    screen,
                    EDX_Unused,
                    ChoosePerformancePackages_GetIconForPackageLevel(screen, EDX_Unused, *(int*)_ChoosePerformancePackages_CurrentPackageType, i),
                    ChoosePerformancePackages_GetLangHashForPackageLevel(screen, EDX_Unused, *(int*)_ChoosePerformancePackages_CurrentPackageType, i),
                    PerfPack,
                    i);
            }
        }
    }

    ChoosePerformancePackages_AddReturnToStockOption(
        screen,
        EDX_Unused,
        CT_bStringHash("GENERIC_STOCK"),
        CT_bStringHash("PERFORMANCE_RETURN_TO_STOCK"));

    screen->field_160 = 1;
    screen->field_161 = 1;

    FEngShowPackage(*(char const**)_gCC_BUY_PERF_PARTS, screen->PackageName, 0xFF, 0); // UI_BuyPerformanceParts.fng
    IconPanel_SetInitialPos(&screen->Options, 1);

    DWORD* FEObject = (DWORD*)FEngFindObject(screen->PackageName, CT_bStringHash("NON_INTERACTIVE_GROUP_2"));
    FEngSetInvisible(FEObject);

    MenuScreen_RefreshHeader(screen); // ChoosePerformancePackages::RefreshHeader
}