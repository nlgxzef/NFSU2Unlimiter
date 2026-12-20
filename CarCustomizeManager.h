#include "stdio.h"
#include "InGameFunctions.h"

struct CarCustomizeManager
{
	BYTE _pad000[0x48];
	bTList<SelectablePart> PartsInSetup;
	BYTE _pad050[0x8F0];
	BYTE PreviewRideInfoData[0x8F0];
	RideInfo* GetPreviewRideInfo() { return (RideInfo*)PreviewRideInfoData; }
};
static_assert(sizeof(CarCustomizeManager) == 0x1230, "CarCustomizeManager size");
static_assert(offsetof(CarCustomizeManager, PartsInSetup) == 0x48, "CarCustomizeManager::PartsInSetup");
static_assert(offsetof(CarCustomizeManager, PreviewRideInfoData) == 0x940, "CarCustomizeManager::PreviewRideInfo");

bool __fastcall CarCustomizeManager_IsEnginePaintable(CarCustomizeManager* manager, void* EDX_Unused)
{
	CarPart* Part = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_ENGINE);

    if (!CarPart_GetAppliedAttributeUParam((DWORD*)Part, CT_bStringHash("UNPAINTABLE"), 1)) return true;

    return (Part->GroupNumber_UpgradeLevel >> 5) > 2u;
}

bool __fastcall CarCustomizeManager_IsTrunkPaintable(CarCustomizeManager* manager, void* EDX_Unused)
{
    CarPart* Part = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_TRUNK_AUDIO);

    if (!CarPart_GetAppliedAttributeUParam((DWORD*)Part, CT_bStringHash("UNPAINTABLE"), 1)) return true;

    return (Part->GroupNumber_UpgradeLevel >> 5) > 2u;
}

bool __fastcall CarCustomizeManager_AreBrakesPaintable(CarCustomizeManager* manager, void* EDX_Unused)
{
    CarPart* FPart = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_FRONT_BRAKE);
    CarPart* RPart = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_REAR_BRAKE);

    if (!CarPart_GetAppliedAttributeUParam((DWORD*)FPart, CT_bStringHash("UNPAINTABLE"), 1)
        || !CarPart_GetAppliedAttributeUParam((DWORD*)RPart, CT_bStringHash("UNPAINTABLE"), 1)) return true;

    return (FPart->GroupNumber_UpgradeLevel >> 5) > 0 // FRONT_BRAKE
        || (RPart->GroupNumber_UpgradeLevel >> 5) > 0; // REAR_BRAKE
}

DWORD* __fastcall CarCustomizeManager_GetLayoutPart(CarCustomizeManager* manager, void* EDX_Unused, int CarSlotID, int LayoutID)
{
    CarPart* WideBodyPart; // eax
    CarPart* QuarterPart; // eax
    CarPart* HoodPart; // eax
    int CarTypeID; // edi
    DWORD* TheCarPart; // eax
    int CarPartID; // [esp+14h] [ebp+8h]
    char NameBuf[64];
    DWORD NamePartialHash;
    DWORD PartHash;

    if (CarSlotID >= CARSLOTID_DECAL_HOOD && CarSlotID <= CARSLOTID_WIDEBODY_DECAL_RIGHT_QUARTER)
    {
        CarPartID = GetCarPartFromSlot(CarSlotID);
        DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
        CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

        WideBodyPart = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_WIDE_BODY);
        QuarterPart = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_QUARTER);
        HoodPart = (CarPart*)RideInfo_GetPart(manager->GetPreviewRideInfo(), CARSLOTID_HOOD);

        if (WideBodyPart)
        {
            if (WideBodyPart->GroupNumber_UpgradeLevel >> 5)
                CarSlotID = CarCustomizeManager_TranslateToWidebodyLayoutSlotIfNecessary(CarSlotID);
        }
        if (QuarterPart && (CarSlotID == CARSLOTID_DECAL_LEFT_QUARTER || CarSlotID == CARSLOTID_DECAL_RIGHT_QUARTER))
        {
            for (int i = 0; i <= 99; i++)
            {
                if (i == 0) sprintf(NameBuf, "%s_", GetCarTypeName(CarTypeID));
                else sprintf(NameBuf, "%s_KIT%02d_", GetCarTypeName(CarTypeID), i);

                NamePartialHash = bStringHash(NameBuf);
                PartHash = bStringHash2("QUARTER", NamePartialHash);
                
                if (QuarterPart->PartNameHash == PartHash)
                {
                    switch (CarSlotID)
                    {
                    case CARSLOTID_DECAL_LEFT_QUARTER: // DECAL_LEFT_QUARTER
                        TheCarPart = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CARSLOTID_DECAL_LEFT_QUARTER, bStringHash2(LayoutID == 1 ? "DECAL_LEFT_QUARTER_RECT_MEDIUM" : "DECAL_LEFT_QUARTER_RECT_SMALL", NamePartialHash), 0, -1);
                        break;
                    case CARSLOTID_DECAL_RIGHT_QUARTER: // DECAL_RIGHT_QUARTER
                        TheCarPart = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CARSLOTID_DECAL_RIGHT_QUARTER, bStringHash2(LayoutID == 1 ? "DECAL_RIGHT_QUARTER_RECT_MEDIUM" : "DECAL_RIGHT_QUARTER_RECT_SMALL", NamePartialHash), 0, -1);
                        break;
                    default:
                        TheCarPart = 0;
                        break;
                    }

                    if (TheCarPart) return TheCarPart;

                    break; // this kit ships no quarter layout of its own, so use the shared one
                }
            }
        }
        if (HoodPart && CarSlotID == CARSLOTID_DECAL_HOOD)
        {
            for (int i = 0; i <= 99; i++)
            {
                if (i == 0) sprintf(NameBuf, "%s_", GetCarTypeName(CarTypeID));
                else sprintf(NameBuf, "%s_STYLE%02d_", GetCarTypeName(CarTypeID), i);
                NamePartialHash = bStringHash(NameBuf);
                PartHash = bStringHash2("HOOD", NamePartialHash);

                if (HoodPart->PartNameHash == PartHash)
                {
                    TheCarPart = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CARSLOTID_DECAL_HOOD, bStringHash2(LayoutID == 1 ? "DECAL_HOOD_RECT_MEDIUM" : "DECAL_HOOD_RECT_SMALL", NamePartialHash), 0, -1);
                    if (TheCarPart) return TheCarPart;
                    break;
                }
            }
        }
        
        TheCarPart = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, -1);
        for (int i = 1; TheCarPart; TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1))
        {
            if (((CarPart*)TheCarPart)->PartID == CarPartID)
            {
                if (i == LayoutID)
                    return TheCarPart;
                ++i;
            }
        }
    }
    return 0;
}

DWORD* __fastcall CarCustomizeManager_GetLayoutInSetup(CarCustomizeManager* manager, void* EDX_Unused, int slot)
{
    if (slot < CARSLOTID_DECAL_HOOD || slot > CARSLOTID_WIDEBODY_DECAL_RIGHT_QUARTER)
        return 0;

    for (SelectablePart* sp = manager->PartsInSetup.GetHead(); sp != manager->PartsInSetup.EndOfList(); sp = sp->GetNext())
    {
        if (sp->field_0C == slot)
            return (DWORD*)sp->ThePart;
    }
    return 0;
}

// The part waiting for a slot in the paint setup. Its ThePart is null when the setup takes the slot's paint off (Stock paint group).
SelectablePart* CarCustomizeManager_FindInPaintSetup(CarCustomizeManager* manager, int slot)
{
    for (SelectablePart* sp = manager->PartsInSetup.GetHead(); sp != manager->PartsInSetup.EndOfList(); sp = sp->GetNext())
        if (sp->field_0C == slot) return sp;
    return nullptr;
}

// 0x563B78: ChoosePaintScreen::NotificationMessage, adds the highlighted swatch to the paint setup.
// AddPaintShopPart ignores empty parts, the rest of the setup (price, preview, install) handles them.
void __fastcall CarCustomizeManager_AddPaintDatumToSetup(CarCustomizeManager* manager, void* EDX_Unused, PaintDatum* datum)
{
    if (!datum) return;

    int slot = datum->field_0C;
    if (datum->ThePart)
    {
        CarCustomizeManager_AddPaintShopPart((DWORD*)manager, slot, (DWORD*)datum->ThePart);
        return;
    }

    while (SelectablePart* sp = CarCustomizeManager_FindInPaintSetup(manager, slot))
        j__free(sp->Remove());

    if (!RideInfo_GetPart(manager->GetPreviewRideInfo(), slot)) return; // there's no paint to take off

    SelectablePart* sp = (SelectablePart*)j__malloc(sizeof(SelectablePart));
    if (!sp) return;
    sp->ThePart = nullptr;
    sp->field_0C = slot;
    manager->PartsInSetup.AddTail(sp);
}
