#include "stdio.h"
#include "InGameFunctions.h"
#include "ChooseRimBrand.h"

#define _BrandNameHash 0x839BBC

void __fastcall RimsBrowser_NotificationMessage(RimsBrowser* browser, void* EDX_Unused, DWORD MessageHash, DWORD* fe_obj, DWORD param1, DWORD param2)
{
    RimsBrowser_NotificationMessage_Game(browser, MessageHash, fe_obj, param1, param2);
    if (MessageHash == CT_bStringHash("PAD_LEFT") || MessageHash == CT_bStringHash("PAD_RIGHT"))
        SetDetailsPaneVisibility(browser->PackageName, 0);
}

void __fastcall RimsBrowser_RefreshHeader(RimsBrowser* browser, void* EDX_Unused)
{
    int CurrentNodeIndex; // eax
    DWORD* TheCarPart; // edi MAPDST
    const char* PartName; // ebx MAPDST
    unsigned int PartNameLanguageHash; // eax
    const char* PartNameFromHash; // eax
    const char* BrandName; // eax
    BOOL HasLanguageHash; // eax
    const char* RimsBrowserPackage; // ebx MAPDST
    int Cost; // eax
    int InnerRadius; // [esp-4h] [ebp-10h]

    CurrentNodeIndex = ThumbnailScroller_GetCurrenNodeIndex(&browser->Parts);
    FEScrollBar_Update(&browser->ScrollBar, 1, browser->NumParts, CurrentNodeIndex);
    RimsCategory* category = (RimsCategory*)browser->Options.pCurrentNode; // the brand; its first rim names the header
    TheCarPart = (DWORD*)category->RimsList.GetHead()->ThePart;
    PartName = (const char*)CarPart_GetName(TheCarPart);

    if (CarPart_HasAppliedAttribute(TheCarPart, CT_bStringHash("LANGUAGEHASH"))) // LANGUAGEHASH
    {
        PartNameLanguageHash = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("LANGUAGEHASH"), 0); // LANGUAGEHASH
        PartNameFromHash = GetLocalizedString(PartNameLanguageHash);
        PartName = PartNameFromHash;
    }

    DWORD BrandNameHash = *(DWORD*)_BrandNameHash;
    if (IsNoBrandName(BrandNameHash))
    {
        FEngPrintf((DWORD*)browser->pOptionName, "%s", PartName);
    }
    else
    {
        BrandName = CarCustomizeManager_GetBrandNameFromHash((DWORD*)gCarCustomizeManager, BrandNameHash);
        FEngPrintf((DWORD*)browser->pOptionName, "%s %s", BrandName, PartName);
    }

    if (!browser->Parts.NodeList.IsEmpty())
    {
        TheCarPart = (DWORD*)((PartNode*)browser->Parts.CurrentNode)->ThePart;
        HasLanguageHash = CarPart_HasAppliedAttribute(TheCarPart, CT_bStringHash("LANGUAGEHASH"));// LANGUAGEHASH
        RimsBrowserPackage = browser->PackageName;

        if (HasLanguageHash)
        {
            InnerRadius = (char)CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("INNER_RADIUS"), 0);// INNER_RADIUS
            PartName = (const char*)CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("LANGUAGEHASH"), 0);// LANGUAGEHASH
        }
        else
        {
            InnerRadius = (char)CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("INNER_RADIUS"), 0);// INNER_RADIUS
            PartName = (const char*)CarPart_GetName(TheCarPart);
        }

        FEPrintf(RimsBrowserPackage, CT_bStringHash("PART_NAME"), "%s %d\"", PartName, InnerRadius);

        if (*(int*)_FEDatabase == 1)
        {
            Cost = PlayerCareerState_GetCarPartCost_Game((DWORD*)ThePlayerCareer, CARSLOTID_FRONT_WHEEL, TheCarPart);
            FEPrintf(RimsBrowserPackage, CT_bStringHash("PRICE"), "%d", Cost);
        }
        else
        {
            FEngSetInvisible_Pkg(RimsBrowserPackage, CT_bStringHash("PRICE"));
        }
    }

    RefreshDetailsPane(browser->PackageName, &browser->Parts);
}

void __fastcall RimsBrowser_StartBrowsingRims(RimsBrowser* browser, void* EDX_Unused)
{
    RimsBrowser_StartBrowsingRims_Game(browser);

    SetDetailsPaneVisibility(browser->PackageName, 1);
}

void __fastcall RimsBrowser_StopBrowsingRims(RimsBrowser* browser, void* EDX_Unused, bool ass)
{
    RimsBrowser_StopBrowsingRims_Game(browser, ass);

    SetDetailsPaneVisibility(browser->PackageName, 0);
}