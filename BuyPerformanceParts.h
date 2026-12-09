#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define _BuyPerfPartWidget_vtbl 0x79B620
#define _NoPerfPartsWidgy_vtbl 0x79B660

// A FEStatWidget the way BuyPerformanceParts::Setup builds one (malloc, ctor, vtable, backing offset)
FEStatWidget* BuyPerformanceParts_NewStatWidget(BuyPerformanceParts* screen, size_t size, unsigned int vtbl)
{
    FEStatWidget* widget = (FEStatWidget*)j__malloc(size);
    if (!widget) return nullptr;

    FEStatWidget_FEStatWidget(widget, &screen->vStatTopLeft.x, &screen->vStatSize.x, &screen->vStatMaxDataSize.x, &screen->vStatDataPos.x, 1);
    widget->vtbl = (void*)vtbl;
    widget->vBackingOffset.x = -271.0f; // 0xC3878000
    widget->vBackingOffset.y = -10.0f;  // 0xC1200000
    return widget;
}

void __fastcall BuyPerformanceParts_Setup(BuyPerformanceParts* screen, void* EDX_Unused)
{
    for (int i = 1; i < GetEndPerfPackageEnum(); i++)
    {
        PerformancePackage* package = GetPerformancePackage_Type_Level(*(int*)_ChoosePerformancePackages_CurrentPackageType, i);

        for (int p = 0; p < (int)package->NumParts && p < 4; p++)
        {
            PerfPart* part = package->GetPart(p);
            if (!UnlockSystem_IsPerfPartUnlocked(CarCustomizeManager_GetPartUnlockFilter(), part->Index, *(int*)0x8389B0))
                continue;

            BuyPerfPartWidget* widget = (BuyPerfPartWidget*)BuyPerformanceParts_NewStatWidget(screen, sizeof(BuyPerfPartWidget), _BuyPerfPartWidget_vtbl);
            if (widget) widget->ThePart = part;
            UIWidgetMenu_AddStatOption(screen, widget);
        }
    }
    if (screen->Options.IsEmpty())
    {
        screen->field_1E5 = 1;
        UIWidgetMenu_AddStatOption(screen, BuyPerformanceParts_NewStatWidget(screen, sizeof(NoPerfPartsWidgy), _NoPerfPartsWidgy_vtbl));
    }
    UIWidgetMenu_SetInitialOption(screen, 0);
    BuyPerformanceParts_RefreshHeader(screen);
}
