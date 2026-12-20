#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define UnlockablePartsDataList *(int*)0x83845C

#define UNLOCKABLE_CUSTOM_HUD 23
#define UNLOCKABLE_DECAL      76

int __fastcall PlayerCareerState_GetCarPartCost(DWORD *PlayerCareerState, void *EDX_Unused, int slot, DWORD* part)
{
    int unlockable; // eax
    char UpgradeLevel; // cl
    int v5; // edx
    int v6; // eax
    int result = 0; // eax

    if (!part) return 0;

    unlockable = MapCarPartToUnlockable(slot, part);
    UpgradeLevel = ((CarPart*)part)->GroupNumber_UpgradeLevel >> 5;

    v5 = UpgradeLevel;
    if (UpgradeLevel == 4)
        goto ZeroCost;
    if (UpgradeLevel)
    {
        if (unlockable <= 0 || unlockable >= 87)
            goto ZeroCost;
    }
    else
    {
        bool PricedAtTierZero = (unlockable == UNLOCKABLE_DECAL) || (unlockable == UNLOCKABLE_CUSTOM_HUD);

        if (!PricedAtTierZero)
            goto ZeroCost;
        v5 = 1;
    }
    v6 = 5 * unlockable;
    if (UnlockablePartsDataList + 8 * v6 == 40)
        goto ZeroCost;
    result = *((__int16*)UnlockablePartData_GetLevel((BYTE*)(UnlockablePartsDataList + 8 * v6 - 40), v5) + 1);
    if (result == -1)
        goto ZeroCost;
    goto GetCost;

ZeroCost:
    result = 0;
    
GetCost:
	return CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("COST"), result);
}

int __fastcall PlayerCareerState_GetCarPartRep(DWORD* PlayerCareerState, void* EDX_Unused, int type, int slot, DWORD* part)
{
    int unlockable; // eax
    int result; // eax

    unlockable = MapCarPartToUnlockable(slot, part);
    result = GetUnlockablePartRep(unlockable, ((CarPart*)part)->GroupNumber_UpgradeLevel >> 5);
    if (slot == CARSLOTID_BASE_PAINT && ((CarPart*)part)->PartNameHash == ((CarTypeInfo*)*(DWORD*)_CarTypeInfoArray)[type].DefaultBasePaint || result == -1)
		return 0; // stock paint
    return CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("REP"), result);
}

void __declspec(naked) PlayerCareerState_BuildUnlockedCareerCarList_CarLotFixWriteCodeCave()
{
	_asm
	{
		cmp ecx, 256
		jae Skip

		mov byte ptr ds : [CarLotUnlockData + ecx] , 0
		
			Skip:
		push 0x513CDA
		retn
	}
}

void __declspec(naked) PlayerCareerState_BuildUnlockedCareerCarList_CarLotFixReadCodeCave()
{
	_asm
	{
		cmp esi, 256
		jae OutOfRange
		
		mov al, [CarLotUnlockData + esi]
		jmp Done

			OutOfRange :
		xor al, al          // a bogus index reads as locked rather than as garbage

			Done :
		test al, al
		push 0x513CF6
		retn
	}
}
