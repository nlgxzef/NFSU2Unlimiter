#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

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

// UNPAINTABLE = 0 makes a part paintable at any upgrade level. A part without the attribute follows the game's upgrade level rules.
bool CarPart_IsPaintableAtAnyLevel(CarPart* car_part)
{
    return car_part && CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("UNPAINTABLE"), 1) == 0;
}

// RANDOM = 0 prevents a part from being picked at random. A part without the attribute can be picked.
bool CarPart_CanBeRandom(DWORD* car_part)
{
    return !car_part || CarPart_GetAppliedAttributeUParam(car_part, CT_bStringHash("RANDOM"), 1) != 0;
}

// Per-part unlock conditions, like UnlockCondition in _PresetCars.ini, but read from the part's own attributes:
//   UNLOCK_TYPE = 1: unlocked from the start
//   UNLOCK_TYPE = 2: unlocked once the career event named by UNLOCK_EVENT (for example S5_CIRCUIT_36) is completed
//   UNLOCK_TYPE = 3: unlocked from career stage UNLOCK_AT on (the stage the player is in, 1-5)
// They replace the game's unlock by group and upgrade level. A part without them follows the game's.
// 2 and 3 match the preset conditions (PRESET_UNLOCK_*). There is no UNLOCK_HASH: U2's part lists hide locked parts.
#define CARPART_UNLOCK_INITIALLY 1

enum CarPartUnlockState
{
    CARPART_UNLOCK_BY_GAME = -1, // no condition on the part
    CARPART_LOCKED = 0,
    CARPART_UNLOCKED = 1
};

CarPartUnlockState CarPart_GetUnlockState(CarPart* car_part)
{
    if (!car_part) return CARPART_UNLOCK_BY_GAME;

    unsigned int Type = CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("UNLOCK_TYPE"), 0);

    if (Type == CARPART_UNLOCK_INITIALLY) return CARPART_UNLOCKED;

    if (Type == PRESET_UNLOCK_EVENT)
    {
        unsigned int Event = CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("UNLOCK_EVENT"), 0); // the event name's hash
        if (!Event) return CARPART_UNLOCK_BY_GAME;
        return PlayerCareerState_HasCompletedEvent((DWORD*)ThePlayerCareer, Event) ? CARPART_UNLOCKED : CARPART_LOCKED;
    }

    if (Type == PRESET_UNLOCK_STAGE)
    {
        int Stage = (int)CarPart_GetAppliedAttributeUParam((DWORD*)car_part, CT_bStringHash("UNLOCK_AT"), 0);
        if (!Stage) return CARPART_UNLOCK_BY_GAME;
        return PlayerCareerState_CurrentStage >= Stage ? CARPART_UNLOCKED : CARPART_LOCKED; // PlayerCareerState::NotifyStageCleared(n) moves it to n + 1
    }

    return CARPART_UNLOCK_BY_GAME;
}

// The unlock state for a list that asks with the given filter, CARPART_UNLOCK_BY_GAME if the game should decide.
// Filter 2 alone is the career garage, which asks for owned parts: an unlocked part has to be bought first.
CarPartUnlockState CarPart_GetUnlockStateForFilter(int UnlockFilter, CarPart* car_part)
{
    if (*(bool*)_UnlockAllThings) return CARPART_UNLOCK_BY_GAME; // unlocks these too

    CarPartUnlockState State = CarPart_GetUnlockState(car_part);
    return State == CARPART_UNLOCKED && UnlockFilter == 2 ? CARPART_UNLOCK_BY_GAME : State;
}
