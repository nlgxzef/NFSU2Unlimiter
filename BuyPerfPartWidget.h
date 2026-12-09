#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall BuyPerfPartWidget_Draw(BuyPerfPartWidget* widget, DWORD* EDX_Unused)
{
    PerfPart* ThePart = widget->ThePart;
    
    // Part name
    FEngSetLanguageHash_obj((DWORD*)widget->pTitle, GetPerfPartNameHash(ThePart));

    if (PhysicsUpgradeSpecification_IsPerfPartInstalled((BYTE*)0x8395B0, ThePart->Index))
    {
        FEngSetLanguageHash_obj((DWORD*)widget->pData, CT_bStringHash("INSTALLED"));
        FEngSetScript_Obj((DWORD*)widget->pData, "Purchased", 1);
        return;
    }
    if (*(int*)_FEDatabase == 1)
    {
        if (CarCustomizeManager_IsPerfPartPurchased((DWORD*)gCarCustomizeManager, (int)ThePart))
        {
            FEngSetLanguageHash_obj((DWORD*)widget->pData, CT_bStringHash("OWNED"));
            FEngSetScript_Obj((DWORD*)widget->pData, "Purchased", 1);
            return;
        }
        FEngSetScript_Obj((DWORD*)widget->pData, "Unhighlight", 1);
        FEngPrintf((DWORD*)widget->pData, "%$d", ThePart->Cost); // Cost
    }
    else
    {
        FEngSetLanguageHash_obj((DWORD*)widget->pData, CT_bStringHash("NOT_INSTALLED"));
        FEngSetScript_Obj((DWORD*)widget->pData, "Unhighlight", 1);
    }
}