#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall ChooseCustomizeCategory_Setup(ChooseCustomizeCategory* screen, void* EDX_Unused)
{
    CustomizeCategoryThing* CCT;

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    if (*(int*)_FEDatabase == 256 && *(int*)0x836338) // Online Car Lot
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(CCT,
                5,
                CT_bStringHash("SHOP_ICON_CAR_LOT"),
                CT_bStringHash("CAREER_CAR_LOT_TITLE"),
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);
    }

    if (CarConfigs[CarTypeID].Category.BodyShop && !IsMenuEmpty_BodyShop(CarTypeID))
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(
                CCT,
                0,
                CarConfigs[CarTypeID].Icons.BodyShop,
                CarConfigs[CarTypeID].Names.BodyShop,
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);
    }

    if (CarConfigs[CarTypeID].Category.Performance && !IsMenuEmpty_Performance(CarTypeID))
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(
                CCT,
                1,
                CarConfigs[CarTypeID].Icons.Performance,
                CarConfigs[CarTypeID].Names.Performance,
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);
    }
    
    if ((CarConfigs[CarTypeID].Category.Paint) && (*(int*)0x83898C != 1) && !IsMenuEmpty_Paint(CarTypeID))
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(
                CCT,
                2,
                CarConfigs[CarTypeID].Icons.Paint,
                CarConfigs[CarTypeID].Names.Paint,
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);
    }

    if (CarConfigs[CarTypeID].Category.Specialties && !IsMenuEmpty_Specialties(CarTypeID))
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(
                CCT,
                3,
                CarConfigs[CarTypeID].Icons.Specialties,
                CarConfigs[CarTypeID].Names.Specialties,
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);
    }

    if (((*(int*)0x83898C == 3 || *(int*)0x83898C == 2 || *(int*)0x83898C == 4) && *(int*)_FEDatabase != 512)
        && CarConfigs[CarTypeID].Performance.TestDyno)
    {
        PerfMenuStartTuning* PMST = (PerfMenuStartTuning*)j__malloc(sizeof(PerfMenuStartTuning));
        if (PMST)
            PerfMenuStartTuning_IconOption(
                PMST,
                CarConfigs[CarTypeID].Icons.PerformanceTestDyno,
                CarConfigs[CarTypeID].Names.PerformanceTestDyno,
                0);
        else
            PMST = 0;
        IconScrollerMenu_AddOption(screen, PMST);
    }
    
    // Debug Car Customize
    if (ShowDebugCarCustomize)
    {
        CCT = (CustomizeCategoryThing*)j__malloc(sizeof(CustomizeCategoryThing));
        if (CCT)
            CustomizeCategoryThing_IconOption(
                CCT,
                4,
                CT_bStringHash("UI_ICON_DEBUG"),
                CT_bStringHash("OPT_DEBUG"),
                0);
        else
            CCT = 0;
        IconScrollerMenu_AddOption(screen, CCT);

    }
    
    unsigned int LastButton = FEngGetLastButton(screen->PackageName);

    IconPanel_SetInitialPos(&screen->Options, LastButton);
    MenuScreen_RefreshHeader(screen);
}