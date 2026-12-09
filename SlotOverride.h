#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

#define SLOTOVERRIDE_ABSENT 0xDEADBEEF

DWORD SlotOverrideMainHashes[CARSLOTID_NUM];  // "MAINOVERRIDE_<slot>"
DWORD SlotOverrideStockHashes[CARSLOTID_NUM]; // "STOCKOVERRIDE_<slot>"
bool SlotOverrideHashesReady = false;

DWORD SlotMainOverride[CARSLOTID_NUM];  // bStringHash of the collection, 0 = no override
DWORD SlotStockOverride[CARSLOTID_NUM];
int SlotOverrideCarType = -1;           // the car type they were resolved for

bool SlotOverrideRevert[CARSLOTID_NUM]; // set by RideInfo_SetPart while an override is being taken away

DWORD SlotOverrideCachedSignature = 0;
bool SlotOverrideCacheValid = false;

void SlotOverride_BuildHashTables()
{
	if (SlotOverrideHashesReady) return;

	char NameBuf[80];

	for (int i = 0; i < CARSLOTID_NUM; i++)
	{
		char const* SlotName = GetCarSlotIDName(i);

		sprintf(NameBuf, "MAINOVERRIDE_%s", SlotName);
		SlotOverrideMainHashes[i] = bStringHash(NameBuf);

		sprintf(NameBuf, "STOCKOVERRIDE_%s", SlotName);
		SlotOverrideStockHashes[i] = bStringHash(NameBuf);
	}

	SlotOverrideHashesReady = true;
}

// Same check as PartLink_ValidRideInfo: the RideInfo is read 680 bytes deep
bool SlotOverride_ValidRideInfo(DWORD* RideInfo)
{
	uintptr_t v = (uintptr_t)RideInfo;
	return v >= 0x00010000 && v <= 0xC0000000 && !(v & 3);
}

int* (__cdecl* GetTypesFromSlot_Game)(int CarSlotID, int CarType) = (int* (__cdecl*)(int, int))0x6101E0;
DWORD SlotOverrideTypes[2]; // returned instead of the game's table while an override applies

// Replaces the call at 0x61B991 (CarPartDatabase::NewGetCarPart). Returns { main, stock }: the
// game's answer with the installed parts' overrides on top.
int* __cdecl SlotOverride_GetTypesFromSlot(int CarSlotID, int CarType)
{
	int* Types = GetTypesFromSlot_Game(CarSlotID, CarType);

	if (CarType != SlotOverrideCarType || CarSlotID < 0 || CarSlotID >= CARSLOTID_NUM) return Types;

	DWORD Main = SlotMainOverride[CarSlotID];
	DWORD Stock = SlotStockOverride[CarSlotID];
	if (!Main && !Stock) return Types;

	// Same shape as the game's TempSlotTable (0x8A0380): a static pair NewGetCarPart reads right away
	SlotOverrideTypes[0] = Main ? Main : (DWORD)Types[0];
	SlotOverrideTypes[1] = Stock ? Stock : (DWORD)Types[1];

	if (SlotOverrideTypes[1] == SlotOverrideTypes[0]) SlotOverrideTypes[1] = 0;

	return (int*)SlotOverrideTypes;
}

bool SlotOverride_PartFitsSlot(int CarType, int CarSlotID, DWORD* Part)
{
	if (!Part) return true;

	DWORD* TypeNameHashes = *(DWORD**)0x8A1CB8; // CarPartTypeNameHashTable
	DWORD PartType = TypeNameHashes[((CarPart*)Part)->CarTypeNameHashIndex]; // CarPart::CarTypeNameHashIndex

	int* Types = SlotOverride_GetTypesFromSlot(CarSlotID, CarType);
	return PartType == (DWORD)Types[0] || PartType == (DWORD)Types[1];
}

void SlotOverride_Resolve(DWORD* RideInfo)
{
	if (!SlotOverride_ValidRideInfo(RideInfo)) return;

	int CarType = (int)*RideInfo;
	if (CarType < 0 || CarType >= CarCount) return;

	SlotOverride_BuildHashTables();

	// Two attribute probes per slot per installed part: skip while nothing has moved
	DWORD Signature = (DWORD)CarType + 1;
	for (int slot = CARSLOTID_MODEL_FIRST; slot <= CARSLOTID_MODEL_LAST; slot++)
		Signature = Signature * 0x21 + (DWORD)RideInfo[356 + slot];

	if (SlotOverrideCacheValid && Signature == SlotOverrideCachedSignature && CarType == SlotOverrideCarType) return;

	SlotOverrideCachedSignature = Signature;
	SlotOverrideCacheValid = true;
	SlotOverrideCarType = CarType;

	memset(SlotMainOverride, 0, sizeof(SlotMainOverride));
	memset(SlotStockOverride, 0, sizeof(SlotStockOverride));

	// A part a widebody hides stays in its slot with its visibility byte at 0; it shouldn't keep
	// driving other slots from under the widebody (the same rule PartLink_Resolve uses)
	DWORD* WideBodyPart = (DWORD*)RideInfo[356 + CARSLOTID_WIDE_BODY];
	bool HasWidebody = WideBodyPart && ((((CarPart*)WideBodyPart)->GroupNumber_UpgradeLevel & 0xE0) != 0);

	for (int slot = CARSLOTID_MODEL_FIRST; slot <= CARSLOTID_MODEL_LAST; slot++)
	{
		DWORD* Part = (DWORD*)RideInfo[356 + slot];
		if (!Part) continue;
		if (HasWidebody && !*((BYTE*)RideInfo + 2104 + slot)) continue;

		for (int target = CARSLOTID_MODEL_FIRST; target < CARSLOTID_NUM; target++)
		{
			if (target == slot) continue; // a part can't move its own slot to another collection

			DWORD m = CarPart_GetAppliedAttributeUParam(Part, SlotOverrideMainHashes[target], SLOTOVERRIDE_ABSENT);
			if (m != SLOTOVERRIDE_ABSENT) SlotMainOverride[target] = m;

			DWORD s = CarPart_GetAppliedAttributeUParam(Part, SlotOverrideStockHashes[target], SLOTOVERRIDE_ABSENT);
			if (s != SLOTOVERRIDE_ABSENT) SlotStockOverride[target] = s;
		}
	}
}

// ---------------------------------------------------------------------------------------------
// Apply: a part from a collection the slot no longer uses is swapped for the first part of the new
// ones (main first), when an override is on, or was just taken away by a SetPart. Runs right after
// SlotOverride_Resolve, before part linking, so a SWAPSLOT_ filter then picks within the new
// collection.
// ---------------------------------------------------------------------------------------------

void SlotOverride_Apply(DWORD* RideInfo)
{
	if (!SlotOverride_ValidRideInfo(RideInfo)) return;

	int CarType = (int)*RideInfo;
	if (CarType != SlotOverrideCarType) return;

	for (int i = CARSLOTID_MODEL_FIRST; i < CARSLOTID_NUM; i++)
	{
		if (!SlotMainOverride[i] && !SlotStockOverride[i] && !SlotOverrideRevert[i]) continue;

		DWORD* Current = (DWORD*)RideInfo[356 + i];
		if (!Current || SlotOverride_PartFitsSlot(CarType, i, Current)) continue;

		RideInfo[356 + i] = (DWORD)CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarType, i, 0, 0, -1);
	}
}

// ---------------------------------------------------------------------------------------------
// Reverts: RideInfo_SetPart marks the slots whose override the old part had and the new one drops or
// changes, for the length of its UpdatePartsEnabled call.
// ---------------------------------------------------------------------------------------------

void SlotOverride_MarkReverts(DWORD* PreviousPart, DWORD* NewPart)
{
	memset(SlotOverrideRevert, 0, sizeof(SlotOverrideRevert));
	if (!PreviousPart || PreviousPart == NewPart) return;

	SlotOverride_BuildHashTables();

	DWORD* Hashes[2] = { SlotOverrideMainHashes, SlotOverrideStockHashes };

	for (int target = CARSLOTID_MODEL_FIRST; target < CARSLOTID_NUM; target++)
	{
		for (int k = 0; k < 2; k++)
		{
			DWORD Old = CarPart_GetAppliedAttributeUParam(PreviousPart, Hashes[k][target], SLOTOVERRIDE_ABSENT);
			if (Old == SLOTOVERRIDE_ABSENT) continue;

			DWORD New = NewPart ? CarPart_GetAppliedAttributeUParam(NewPart, Hashes[k][target], SLOTOVERRIDE_ABSENT) : SLOTOVERRIDE_ABSENT;
			if (New != Old) SlotOverrideRevert[target] = true;
		}
	}
}

void SlotOverride_ClearReverts()
{
	memset(SlotOverrideRevert, 0, sizeof(SlotOverrideRevert));
}
