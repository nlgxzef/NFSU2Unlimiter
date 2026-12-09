#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#pragma pack(push, 1)

struct CarPart
{
    DWORD PartNameHash;
    BYTE PartID;
    BYTE GroupNumber_UpgradeLevel;
    BYTE BaseModelNameHashSelector;
    BYTE CarTypeNameHashIndex;
    WORD NameOffset;
    WORD AttributeTableOffset;
    WORD ModelNameHashTableOffset;
};

#pragma pack(pop)

static_assert(offsetof(CarPart, PartID) == 4, "CarPart::PartID");
static_assert(offsetof(CarPart, GroupNumber_UpgradeLevel) == 5, "CarPart::GroupNumber_UpgradeLevel");
static_assert(offsetof(CarPart, AttributeTableOffset) == 0xA, "CarPart::AttributeTableOffset");
static_assert(offsetof(CarPart, CarTypeNameHashIndex) == 7, "CarPart::CarTypeNameHashIndex");

struct CarPartAttribute
{
    unsigned int NameHash;
    union { int iParam; unsigned int uParam; float fParam; };
};

float __fastcall CarPart_GetAppliedAttributeFParam(CarPart* car_part, void* EDX_Unused, DWORD namehash, float default_value)
{
    if (car_part)
    {
        CarPartAttribute* Attribute = (CarPartAttribute*)CarPart_GetNextAppliedAttribute((DWORD*)car_part, namehash, 0);
        if (Attribute) return Attribute->fParam;
    }
    return default_value;
}

int __fastcall CarPart_TrunkAudioSlotAvailable(CarPart* car_part, void* EDX_Unused, int CarSlotID)
{
    int result = 0;
    
    if (!car_part) return result;

    // Unlimiter NUMSLOTS attribute
	result = CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("NUMSLOTS"), -1);
    if (result != -1) return CarSlotID <= CARSLOTID_TRUNK_AUDIO + result;

    // Vanilla implementation
    BYTE UpgradeLevel = car_part->GroupNumber_UpgradeLevel >> 5;
    if (!UpgradeLevel) return 0;

	DWORD CarTypeNameHash = CarPart_GetCarTypeNameHash((DWORD*)car_part);

    switch (UpgradeLevel)
    {
    case 3:
        switch (CarTypeNameHash)
        {
		case CT_bStringHash("CIVIC"):
		case CT_bStringHash("CELICA"):
		case CT_bStringHash("SUPRA"):
		case CT_bStringHash("RSX"):
		case CT_bStringHash("350Z"):
		case CT_bStringHash("GTO"):
		case CT_bStringHash("MUSTANGGT"):
		case CT_bStringHash("LANCEREVO8"):
		case CT_bStringHash("IMPREZAWRX"):
			result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_5; // 6 slots
            break;
        case CT_bStringHash("HUMMER"):
        case CT_bStringHash("NAVIGATOR"):
        case CT_bStringHash("ESCALADE"):
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_11; // 12 slots
            break;
        default:
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_4; // 5 slots
            break;
        }
        break;
    case 2:
        switch (CarTypeNameHash)
        {
        case CT_bStringHash("HUMMER"):
        case CT_bStringHash("NAVIGATOR"):
        case CT_bStringHash("ESCALADE"):
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_5; // 6 slots
            break;
        default:
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_3; // 4 slots
            break;
        }
        break;
    case 1:
        switch (CarTypeNameHash)
        {
        case CT_bStringHash("HUMMER"):
        case CT_bStringHash("NAVIGATOR"):
        case CT_bStringHash("ESCALADE"):
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_3; // 4 slots
            break;
        default:
            result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_1; // 2 slots
            break;
        }
        break;
    default:
		result = CarSlotID <= CARSLOTID_TRUNK_AUDIO_COMP_0; // 1 slot
        break;
    }

    return result;
}

bool __fastcall CarPart_HasExcludeDecal(CarPart* car_part, void* EDX_Unused, int CarSlotID)
{
	DWORD SlotNameHash = CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("EXCLUDEDECAL"), 0);
	if (!SlotNameHash) return false;

    return SlotNameHash == bStringHash(GetCarSlotIDName(CarSlotID));
}

int __fastcall CarPart_GetExcludeDecal(CarPart* car_part, void* EDX_Unused)
{
    int slot = -1;
    DWORD SlotNameHash = CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("EXCLUDEDECAL"), 0);
    if (!SlotNameHash) return slot;

    for (int i = CARSLOTID_MODEL_FIRST; i < CARSLOTID_NUM; i++)
    {
        if (SlotNameHash == bStringHash(GetCarSlotIDName(i)))
        {
            slot = i;
            break;
        }
	}

    return slot;
}