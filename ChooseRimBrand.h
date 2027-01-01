#pragma once
#include "stdio.h"
#include "InGameFunctions.h"

char RimBrandName[64];

#define dword_838970 *(DWORD*)0x838970
#define _RimsCategory_vtbl 0x79BE44

void __fastcall ChooseRimBrand_AddSameAsRimCategory(ChooseRimBrand* screen, void* EDX_Unused, DWORD brand, DWORD icon, DWORD text)
{
    // A RimsCategory the way ChooseRimBrand::AddRimCategory builds one, without the rims list
    RimsCategory* option = (RimsCategory*)j__malloc(sizeof(RimsCategory));

    if (option)
    {
        option->vtbl = (void*)_RimsCategory_vtbl;
        option->Item = icon;
        option->FEngObject = nullptr;
        option->XPos = 0.0f;
        option->YPos = 0.0f;
        option->IsGreyOut = false;
        option->IsFlashable = true;
        option->Locked = false;
        option->field_23 = false;
        option->NameHash = text;
        option->DescHash = 0;
        option->fScaleToPcnt = 1.0f;
        option->fScaleStartSecs = 1.0f;
        option->fScaleDurSecs = 1.0f;
        option->fScaleAtStart = 1.0f;
        option->bAnimComplete = true;
        option->bReactImmediately = false;
        option->RimBrand = brand;
        option->RimsList.InitList();
    }

    FEObject* icn = IconPanel_AddOption(&screen->Options, option);
    if (icn && icn->Handle != icon)
    {
        icn->Handle = icon;
        icn->Flags |= 0x400000u;
    }
}

void __fastcall ChooseRimBrand_Setup(ChooseRimBrand* screen, void* EDX_Unused)
{
    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    
    char const* ChooseRimBrandPackage = screen->PackageName;

    // Add stock
    ChooseRimBrand_AddRimCategory(screen, CT_bStringHash("STOCK"), CT_bStringHash("VISUAL_RIMS_BRAND_STOCK"), CT_bStringHash("RIMS_BRAND_STOCK"));// STOCK

    CarPart* Part = (CarPart*)RideInfo_GetPart((RideInfo*)gTheRideInfo, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
    CarPart* OtherPart = (CarPart*)RideInfo_GetPart((RideInfo*)gTheRideInfo, RimsToCustomize == -1 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
    CarPart* StockPart = (CarPart*)CarCustomizeManager_GetStockCarPart_Game((DWORD*)gCarCustomizeManager, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);

    // Add same as front/rear
    if (Part && OtherPart && StockPart)
    {
        switch (RimsToCustomize)
        {
        case -1:
            ChooseRimBrand_AddSameAsRimCategory(screen, EDX_Unused, CT_bStringHash("SAME_AS_FRONT"), CT_bStringHash("VISUAL_RIMS_BRAND_STOCK"), CT_bStringHash("RIMS_BRAND_SAME_AS_FRONT")); // Same as front
            break;
        case 1:
            ChooseRimBrand_AddSameAsRimCategory(screen, EDX_Unused, CT_bStringHash("SAME_AS_REAR"), CT_bStringHash("VISUAL_RIMS_BRAND_STOCK"), CT_bStringHash("RIMS_BRAND_SAME_AS_REAR")); // Same as rear
            break;
        }
    }

    // Read brand from ini
    bool HasNoCustomRims = CarConfigs[CarTypeID].BodyShop.RimsCustom == 0;

    int RimBrandsCount = RimBrands.size();
    DWORD RimBrandIconHash = -1;
    DWORD RimBrandNameHash = -1;

    for (int i = 0; i < RimBrandsCount; i++)
    {
        if (i == 0)
        {
            if (HasNoCustomRims) continue;

            RimBrandIconHash = CarConfigs[CarTypeID].Icons.BodyShopRimsCustom;
            RimBrandNameHash = CarConfigs[CarTypeID].Names.BodyShopRimsCustom;

            if (RimBrandIconHash == -1) RimBrandIconHash = RimBrands[i].TextureHash;
            if (RimBrandNameHash == -1) RimBrandNameHash = RimBrands[i].StringHash;
        }
        else
        {
            RimBrandIconHash = RimBrands[i].TextureHash;
            RimBrandNameHash = RimBrands[i].StringHash;
        }

        if (RemoveRimSizeRestrictions || (IsSUV(CarTypeID) && RimBrands[i].AvailableForSUVs) || (!IsSUV(CarTypeID) && RimBrands[i].AvailableForRegularCars))
        ChooseRimBrand_AddRimCategory(screen, RimBrands[i].BrandNameHash, RimBrandIconHash, RimBrandNameHash);
    }

    // Check installed part
    int LastButton = FEngGetLastButton(ChooseRimBrandPackage); // returns hash

    if (Part)
    {
        unsigned int BrandNameHash = LastButton ? LastButton : CarPart_GetAppliedAttributeUParam((DWORD*)Part, CT_bStringHash("BRAND_NAME"), 0);

        if (BrandNameHash)
        {
            bList& options = screen->Options.Options;
            bNode* link = options.GetHead();
            for (int i = 1; i < RimBrandsCount && link != options.EndOfList(); i++, link = link->GetNext())
            {
                if (((RimsCategory*)ThumbnailNode::FromLink(link))->RimBrand == BrandNameHash)
                {
                    LastButton = i; // get number
                    break;
                }
            }
        }
    }

    IconPanel_SetInitialPos(&screen->Options, LastButton);

    MenuScreen_RefreshHeader(screen);
}

int GetRimBrandIDFromHash(DWORD BrandNameHash)
{
    int RimBrandsCount = RimBrands.size();
    if (RimBrandsCount == -1) return 0;

    for (int i = 0; i <= RimBrandsCount; i++)
    {
        if (BrandNameHash == RimBrands[i].BrandNameHash)
        {
            return i;
        }
    }

    return 0;
}

bool IsNoRimSize(DWORD BrandNameHash)
{
    if (BrandNameHash == CT_bStringHash("SPINNER")) return 0;

    return RimBrands[GetRimBrandIDFromHash(BrandNameHash)].NoRimSize != 0;
}

bool IsNoBrandName(DWORD BrandNameHash)
{
    return RimBrands[GetRimBrandIDFromHash(BrandNameHash)].HideBrandName != 0;
}

bool IsRimAvailable(int CarTypeID, DWORD* CarPart, DWORD BrandNameHash)
{
    bool IsAvailable = 1; // al MAPDST
    bool IsStock = 1; // al MAPDST
    DWORD* CarTypeInfo; // esi
    int RimOuterRadius; // esi
    int UnlockFilter; // eax

    if (!CarPart)
        return 0;

    // Rear-only rims (<rim>_REAR) are set by the rim they belong to, never picked on their own
    if (CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("REAR"), 0))
        return 0;

    // The spinner screen builds its own list, so the part links are checked here for it
    if (BrandNameHash == CT_bStringHash("SPINNER") && !PartLink_IsPartListed(CarPart, CarTypeID, CARSLOTID_FRONT_WHEEL))
        return 0;

    CarTypeInfo = GetCarTypeInfo(CarTypeID);

    if ((((::CarPart*)CarPart)->GroupNumber_UpgradeLevel & 0xE0) != 0 || (BrandNameHash != CT_bStringHash("STOCK")))
        IsStock = 0;

    DWORD PartBrandNameHash = CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("BRAND_NAME"), 0);
    DWORD CustomBrandNameHash = RimBrands[0].BrandNameHash;
    bool MatchesFilter = 0;

    if (BrandNameHash == CT_bStringHash("") || BrandNameHash == CustomBrandNameHash)
        MatchesFilter = (PartBrandNameHash == CT_bStringHash("") || PartBrandNameHash == CustomBrandNameHash);
    else MatchesFilter = PartBrandNameHash == BrandNameHash;

    if (MatchesFilter)
    {
        RimOuterRadius = (BYTE)((::CarTypeInfo*)CarTypeInfo)->WheelOuterRadius;
        if ((CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("OUTER_RADIUS"), 0) == RimOuterRadius) || (IsNoRimSize(BrandNameHash)) || RemoveRimSizeRestrictions)
        {
            UnlockFilter = CarCustomizeManager_GetPartUnlockFilter();
            if (UnlockSystem_IsCarPartUnlocked(UnlockFilter, CARSLOTID_FRONT_WHEEL, CarPart, *(int*)0x8389B0))
                return IsStock | 1;
        }
    }
    return 0;
}

void __fastcall ChooseRimBrand_NotificationMessage(ChooseRimBrand* screen, void* EDX_Unused, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2)
{
    RimsCategory* category = (RimsCategory*)screen->Options.pCurrentNode;
    DWORD BrandHash = 0;
    if (category) BrandHash = category->RimBrand;

    CarPart* Part = (CarPart*)RideInfo_GetPart((RideInfo*)gTheRideInfo, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);
    CarPart* OtherPart = (CarPart*)RideInfo_GetPart((RideInfo*)gTheRideInfo, RimsToCustomize == -1 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL);
    CarPart* StockPart = (CarPart*)CarCustomizeManager_GetStockCarPart_Game((DWORD*)gCarCustomizeManager, RimsToCustomize == -1 ? CARSLOTID_REAR_WHEEL : CARSLOTID_FRONT_WHEEL);

    switch (message)
    {
    case CT_bStringHash("SAME_AS_FRONT"):
        IconScrollerMenu_NotificationMessage(screen, message, fe_obj, param1, param2);
        CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, CARSLOTID_REAR_WHEEL, (DWORD*)OtherPart);
        IconScrollerMenu_StopDim(screen);
        break;
    case CT_bStringHash("SAME_AS_REAR"):
        IconScrollerMenu_NotificationMessage(screen, message, fe_obj, param1, param2);
        CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, CARSLOTID_FRONT_WHEEL, RideInfo_GetFrontWheelPart((RideInfo*)gTheRideInfo, (DWORD*)OtherPart));
        IconScrollerMenu_StopDim(screen);
        break;
    case CT_bStringHash("BUTTON_PRESSED"):
        IconScrollerMenu_NotificationMessage(screen, message, fe_obj, param1, param2);
        switch (BrandHash)
        {
        case CT_bStringHash("STOCK"): // Stock
            if (Part == StockPart)
            {
                DialogInterface_ShowOk(screen->PackageName, "", CT_bStringHash("CUSTOMIZE_CONFIRM_PART_ALREADY_INSTALLED"));
                dword_838970 = 0x34DC1BEC;
            }
            else
            {
                DialogInterface_ShowTwoButtons(
                    screen->PackageName,
                    "",
                    CT_bStringHash("YES"),
                    CT_bStringHash("NO"),
                    0xD05FC3A3,
                    0x1FAB5998,
                    0x1FAB5998,
                    1,
                    CT_bStringHash("CUSTOMIZE_CONFIRM_RESET_TO_STOCK"));
                dword_838970 = 0x1FAB5998;
            }
            IconScrollerMenu_StartDim(screen);
            break;
        case CT_bStringHash("SAME_AS_FRONT"): // Rear -> Same as front
            if (Part == OtherPart)
            {
                DialogInterface_ShowOk(screen->PackageName, "", CT_bStringHash("CUSTOMIZE_CONFIRM_PART_ALREADY_INSTALLED"));
                dword_838970 = 0x34DC1BEC;
            }
            else
            {
                DialogInterface_ShowTwoButtons(
                    screen->PackageName,
                    "",
                    CT_bStringHash("YES"),
                    CT_bStringHash("NO"),
                    CT_bStringHash("SAME_AS_FRONT"),
                    0x1FAB5998,
                    0x1FAB5998,
                    1,
                    CT_bStringHash("CUSTOMIZE_CONFIRM_SAME_AS_FRONT"));
                dword_838970 = 0x1FAB5998;
            }
            IconScrollerMenu_StartDim(screen);
            break;
        case CT_bStringHash("SAME_AS_REAR"): // Front -> Same as rear
            if (Part == OtherPart)
            {
                DialogInterface_ShowOk(screen->PackageName, "", CT_bStringHash("CUSTOMIZE_CONFIRM_PART_ALREADY_INSTALLED"));
                dword_838970 = 0x34DC1BEC;
            }
            else
            {
                DialogInterface_ShowTwoButtons(
                    screen->PackageName,
                    "",
                    CT_bStringHash("YES"),
                    CT_bStringHash("NO"),
                    CT_bStringHash("SAME_AS_REAR"),
                    0x1FAB5998,
                    0x1FAB5998,
                    1,
                    CT_bStringHash("CUSTOMIZE_CONFIRM_SAME_AS_REAR"));
                dword_838970 = 0x1FAB5998;
            }
            IconScrollerMenu_StartDim(screen);
            break;
        default:
            //goto vanilla;
            if (!FEngIsScriptRunning_Pkg(screen->PackageName, CT_bStringHash("_EVENT_HANDLER_"), CT_bStringHash("FORWARD"))
                && !category->Locked)
            {
                FEngSetScript_Pkg_Hsh(screen->PackageName, CT_bStringHash("_EVENT_HANDLER_"), CT_bStringHash("FORWARD"), 1);
            }
            break;
        }
        break;
    default:
    vanilla:
        ChooseRimBrand_NotificationMessage_Game(screen, message, fe_obj, param1, param2);
        break;
    }
}