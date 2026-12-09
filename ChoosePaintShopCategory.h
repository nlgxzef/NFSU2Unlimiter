#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define _PaintShopCategoryOption_vtbl 0x79B6E4
#define _PSPurchaseSetup_vtbl 0x79B6EC

void __fastcall ChoosePaintShopCategory_AddPaintShopCategoryOption(ChoosePaintShopCategory* screen, void* EDX_Unused, DWORD icon, DWORD text, DWORD PaintCategory, DWORD field_4C, BYTE locked)
{
    PaintShopCategoryOption* option = (PaintShopCategoryOption*)j__malloc(sizeof(PaintShopCategoryOption));

    if (option)
    {
        IconOption_Init(option, _PaintShopCategoryOption_vtbl, icon, text, 0, locked, false);
        option->PaintCategory = PaintCategory;
        option->field_4C = field_4C;
    }
    IconScrollerMenu_AddOption(screen, option);
}

void __fastcall ChoosePaintShopCategory_AddPSPurchaseSetupOption(ChoosePaintShopCategory* screen, void* EDX_Unused, DWORD icon, DWORD text, DWORD desc)
{
    PSPurchaseSetup* option = (PSPurchaseSetup*)j__malloc(sizeof(PSPurchaseSetup));

    if (option)
    {
        IconOption_Init(option, _PSPurchaseSetup_vtbl, icon, text, desc, false, true);
    }
    IconScrollerMenu_AddOption(screen, option);
}

void __fastcall ChoosePaintShopCategory_Setup(ChoosePaintShopCategory* screen, void* EDX_Unused)
{
    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    
    if (CarConfigs[CarTypeID].Paint.Paint)
        ChoosePaintShopCategory_AddPaintShopCategoryOption(
        screen,
        EDX_Unused,
        CarConfigs[CarTypeID].Icons.PaintPaint, // VISUAL_PART_PAINT
        CarConfigs[CarTypeID].Names.PaintPaint, // PAINT_CATEGORY_PAINTS
        2,
        0,
        0); 

    if (CarConfigs[CarTypeID].Paint.Vinyls)
        ChoosePaintShopCategory_AddPaintShopCategoryOption(
        screen,
        EDX_Unused,
        CarConfigs[CarTypeID].Icons.PaintVinyls, // VISUAL_PART_VINYL
        CarConfigs[CarTypeID].Names.PaintVinyls, // PAINT_CATEGORY_VINYLS
        0,
        1,
        0);
    
    bool IsDecalsLocked = *(int*)_FEDatabase == 1
        ? !(*(bool*)_UnlockAllThings || UnlockSystem_AreAnyDecalsUnlocked(2)) 
        : 0;

    if (CarConfigs[CarTypeID].Paint.Decals)
    ChoosePaintShopCategory_AddPaintShopCategoryOption(
        screen,
        EDX_Unused,
        CarConfigs[CarTypeID].Icons.PaintDecals, // VISUAL_PART_DECALS
        CarConfigs[CarTypeID].Names.PaintDecals, // PAINT_CATEGORY_DECALS
        1,
        2,
        IsDecalsLocked);
    
    ChoosePaintShopCategory_AddPSPurchaseSetupOption(
        screen,
        EDX_Unused,
        *(int*)_FEDatabase == 1 ? CarConfigs[CarTypeID].Icons.PaintPurchaseSetup : CarConfigs[CarTypeID].Icons.PaintInstallSetup, // GENERIC_ICON_PURCHASE
        *(int*)_FEDatabase == 1 ? CarConfigs[CarTypeID].Names.PaintPurchaseSetup : CarConfigs[CarTypeID].Names.PaintInstallSetup, // PAINT_CATEGORY_PURCHASE_SETUP / PAINT_CATEGORY_INSTALL_SETUP
        0);
    
    unsigned int LastButton = FEngGetLastButton(screen->PackageName);

    IconPanel_SetInitialPos(&screen->Options, LastButton);
    MenuScreen_RefreshHeader(screen);

    if (*(int*)_FEDatabase == 1)
    {
        ChooseDecalCategory_ShowTotalPaintCost(screen);
        int PaintSetupPrice = CarCustomizeManager_GetPaintSetupPrice((DWORD*)gCarCustomizeManager);
        FEPrintf(screen->PackageName, CT_bStringHash("TRADE_IN_CASH"), "%$d", PaintSetupPrice);
    }
    else
    {
        ChooseDecalCategory_HideTotalPaintCost(screen);
    }
}