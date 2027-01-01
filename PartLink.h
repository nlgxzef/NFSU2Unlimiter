#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"

// ---------------------------------------------------------------------------------------------
// Part links
//
// Lets one installed part govern another slot, the way the widebody block in
// RideInfo_UpdatePartsEnabled already does for a single hardcoded case. Everything is authored in
// Binary's Car Parts Editor as Custom attributes on a part; there is no ini.
//
//   HIDESLOT_<SLOT>			Boolean   remove that slot while this part is installed
//   HIDE_MENU & HIDEMENU		Boolean   this part is never listed, it can only be pulled in
//   SWAPSLOT_<SLOT>			Key       ValueKey = Filter for the part to put in that slot
//   SWAPSLOT_FILTER			Key       ValueKey = Filter to match the one from the main part before applying the swap
//   SWAPSLOT_FILTER_<num>		Key       ValueKey = same as above, but allows multiple filters to be listed. The part is swapped if any of them match.
//
// The target slot lives in the attribute NAME, matching CUSTOM_FRONT_BUMPER / CUSTOM_SKIRT /
// CUSTOM_FENDER in the widebody block. Slot names are the game's own CAR_SLOT_ID names, not
// the CarPartGroupID list Binary shows when authoring a part; they agree up to ID 26 and diverge
// after, so BRAKE is FRONT_BRAKE / REAR_BRAKE here and WHEEL is FRONT_WHEEL / REAR_WHEEL.
//
//
// Type matters. Binary stores only the field matching Type, so a Boolean SWAPSLOT stores the
// boolean and ignores ValueKey. HIDESLOT does not care, only its presence is checked.
//
// Attributes are read through CarPart_GetAppliedAttributeUParam (0x61B500) only, the accessor
// CarPart_GetExcludeDecal uses. Nothing iterates repeated attributes via
// CarPart_GetNextAppliedAttribute (0x60FEF0) with a non-null previous node: that overload is used
// nowhere else in this tree and faulted when tried.
// ---------------------------------------------------------------------------------------------

// Presence probe sentinel. What value a Boolean attribute carries is up to the authoring tool, so
// ask for a default no real value collides with and treat anything else as present.
#define PARTLINK_ABSENT 0xDEADBEEF
#define PARTLINK_FILTER_MAX 9
#define PARTLINK_FILTER_NUM PARTLINK_FILTER_MAX + 2 // To include numberless and 0

DWORD PartLinkHideSlotHashes[CARSLOTID_NUM]; // "HIDESLOT_<slot>"
DWORD PartLinkSwapSlotHashes[CARSLOTID_NUM]; // "SWAPSLOT_<slot>"

DWORD PartLinkSwapSlotFilterHashes[PARTLINK_FILTER_NUM]; // "SWAPSLOT_FILTER" & "SWAPSLOT_FILTER_<num>"

bool PartLinkSlotHidden[CARSLOTID_NUM];
DWORD PartLinkSwapTarget[CARSLOTID_NUM];
bool PartLinkRevert[CARSLOTID_NUM];

void PartLink_BuildHashTables(); // defined below
bool PartLink_EnabledForRide(DWORD* RideInfo); // defined below

void PartLink_MarkReverts(DWORD* RideInfo, DWORD* PreviousPart, DWORD* NewPart)
{
	if (!PartLink_EnabledForRide(RideInfo)) return;

	memset(PartLinkRevert, 0, sizeof(PartLinkRevert));
	if (!PreviousPart || PreviousPart == NewPart) return;

	PartLink_BuildHashTables();

	for (int target = CARSLOTID_MODEL_FIRST; target < CARSLOTID_NUM; target++)
	{
		DWORD Old = CarPart_GetAppliedAttributeUParam(PreviousPart, PartLinkSwapSlotHashes[target], PARTLINK_ABSENT);
		if (Old == PARTLINK_ABSENT) continue;

		DWORD New = NewPart ? CarPart_GetAppliedAttributeUParam(NewPart, PartLinkSwapSlotHashes[target], PARTLINK_ABSENT) : PARTLINK_ABSENT;
		if (New != Old) PartLinkRevert[target] = true;
	}
}

void PartLink_ClearReverts(DWORD *RideInfo)
{
	if (!PartLink_EnabledForRide(RideInfo)) return;
	memset(PartLinkRevert, 0, sizeof(PartLinkRevert));
}

// Which slots any link on this car type has ever driven. Keyed by car type, not by RideInfo:
// link definitions live on the parts, so two RideInfos of the same car share the same set. This
// is the only thing remembered, and both restores below are self limiting, so nothing can be
// applied to the wrong car or stomp a part the player picked.
int PartLinkGovernedCarType = -1;
bool PartLinkGoverned[CARSLOTID_NUM];


bool PartLinkHashesReady = false;

void PartLink_BuildHashTables()
{
	if (PartLinkHashesReady) return;

	char NameBuf[80];

	for (int i = 0; i < CARSLOTID_NUM; i++)
	{
		char const* SlotName = GetCarSlotIDName(i);

		sprintf(NameBuf, "HIDESLOT_%s", SlotName);
		PartLinkHideSlotHashes[i] = bStringHash(NameBuf);

		sprintf(NameBuf, "SWAPSLOT_%s", SlotName);
		PartLinkSwapSlotHashes[i] = bStringHash(NameBuf);
	}

	for (int i = 0; i < PARTLINK_FILTER_NUM; i++)
	{
		if (i == 0) sprintf(NameBuf, "SWAPSLOT_FILTER");
		else sprintf(NameBuf, "SWAPSLOT_FILTER_%d", i - 1);
		PartLinkSwapSlotFilterHashes[i] = bStringHash(NameBuf);
	}

	PartLinkHashesReady = true;
}

// This code reads 680 bytes past the pointer it is given, so a small integer means a caller passed
// something that is not a pointer. It happened once, when SetupBodyShop dereferenced gTheRideInfo
// and handed over the car type instead of the struct.
bool PartLink_ValidRideInfo(DWORD* RideInfo)
{
	uintptr_t v = (uintptr_t)RideInfo;
	return v >= 0x00010000 && v <= 0xC0000000 && !(v & 3);
}

bool PartLink_EnabledForCarType(int CarType)
{
	if (CarType < 0 || CarType >= CarCount) return false;
	return CarConfigs[CarType].PartLinking.Enabled;
}

bool PartLink_EnabledForRide(DWORD *RideInfo)
{
	if (!PartLink_ValidRideInfo(RideInfo)) return false;
	int CarType = (int)*RideInfo;
	return PartLink_EnabledForCarType(CarType);
}

DWORD PartLinkCachedSignature = 0;
bool PartLinkCacheValid = false;

void PartLink_Resolve(DWORD* RideInfo)
{
	if (!PartLink_ValidRideInfo(RideInfo) || !PartLink_EnabledForRide(RideInfo))
	{
		memset(PartLinkSlotHidden, 0, sizeof(PartLinkSlotHidden));
		memset(PartLinkSwapTarget, 0, sizeof(PartLinkSwapTarget));
		PartLinkCacheValid = false;
		return;
	}

	PartLink_BuildHashTables();

	// The scan below probes two attribute names per slot per installed part. Fine once, not on
	// every part scroll, so skip it while nothing has moved.
	DWORD Signature = (DWORD)*RideInfo + 1;

	for (int slot = CARSLOTID_MODEL_FIRST; slot <= CARSLOTID_MODEL_LAST; slot++)
		Signature = Signature * 0x21 + (DWORD)RideInfo[356 + slot];

	if (PartLinkCacheValid && Signature == PartLinkCachedSignature) return;

	PartLinkCachedSignature = Signature;
	PartLinkCacheValid = true;

	memset(PartLinkSlotHidden, 0, sizeof(PartLinkSlotHidden));
	memset(PartLinkSwapTarget, 0, sizeof(PartLinkSwapTarget));

	DWORD* WideBodyPart = (DWORD*)RideInfo[356 + CARSLOTID_WIDE_BODY];
	bool HasWidebody = WideBodyPart && ((((CarPart*)WideBodyPart)->GroupNumber_UpgradeLevel & 0xE0) != 0);

	for (int slot = CARSLOTID_MODEL_FIRST; slot <= CARSLOTID_MODEL_LAST; slot++)
	{
		DWORD* Part = (DWORD*)RideInfo[356 + slot];
		if (!Part) continue;

		// Widebody hides FRONT_BUMPER by zeroing the visibility byte but leaves the part in the
		// slot, so a front swap bumper would otherwise go on driving its hood and fenders from
		// under the widebody. Only skip for that reason: a blanket "invisible means inactive"
		// rule kills every link the moment anything else zeroes a byte, which is exactly what
		// stopped front swaps from working after they already did.
		if (HasWidebody && !*((BYTE*)RideInfo + 2104 + slot)) continue;

		for (int target = CARSLOTID_MODEL_FIRST; target < CARSLOTID_NUM; target++)
		{
			if (target == slot) continue;
			
			DWORD h = CarPart_GetAppliedAttributeUParam(Part, PartLinkHideSlotHashes[target], PARTLINK_ABSENT);

			if (h != PARTLINK_ABSENT) PartLinkSlotHidden[target] = true;

			DWORD v = CarPart_GetAppliedAttributeUParam(Part, PartLinkSwapSlotHashes[target], PARTLINK_ABSENT);

			if (v == PARTLINK_ABSENT) continue;

			// A part name hash is never a small number. Under 0x10000 means the attribute was
			// typed Boolean or Integer, so what got stored is that field rather than ValueKey.
			//if (v < 0x10000) continue;

			PartLinkSwapTarget[target] = v;
		}
	}

	// Governed set, per car type
	if ((int)*RideInfo != PartLinkGovernedCarType)
	{
		PartLinkGovernedCarType = (int)*RideInfo;
		memset(PartLinkGoverned, 0, sizeof(PartLinkGoverned));
	}

	// Hiding a hood has to take the hood's own parts with it. The game groups them the same way:
	// the ENGINE case in UpdatePartsEnabled sets HOOD, HOOD_UNDER and DECAL_HOOD visible in one
	// go. Headlights have nothing hanging off them, which is why HIDESLOT looked like it worked
	// there and not on a hood: the hood went, its underside and decal stayed, and what was left
	// still read as a hood.
	static const int Assembly[][3] =
	{
		{ CARSLOTID_HOOD,       CARSLOTID_HOOD_UNDER,        CARSLOTID_DECAL_HOOD },
		{ CARSLOTID_TRUNK,      CARSLOTID_TRUNK_UNDER,       CARSLOTID_INVALID },
		{ CARSLOTID_DOOR_LEFT,  CARSLOTID_DOOR_PANEL_LEFT,   CARSLOTID_DOOR_SILL_LEFT },
		{ CARSLOTID_DOOR_RIGHT, CARSLOTID_DOOR_PANEL_RIGHT,  CARSLOTID_DOOR_SILL_RIGHT },
	};

	for (int a = 0; a < (int)(sizeof(Assembly) / sizeof(Assembly[0])); a++)
	{
		if (!PartLinkSlotHidden[Assembly[a][0]]) continue;

		for (int k = 1; k < 3; k++)
		{
			int Slot = Assembly[a][k];

			// A slot something else is already driving keeps its own answer
			if (Slot < 0 || PartLinkSwapTarget[Slot]) continue;

			PartLinkSlotHidden[Slot] = true;
		}
	}

	for (int i = 0; i < CARSLOTID_NUM; i++)
		if (PartLinkSlotHidden[i] || PartLinkSwapTarget[i]) PartLinkGoverned[i] = true;
}

// Runs at the very end of RideInfo_UpdatePartsEnabled, after the widebody and showengine blocks,
// which push some slots back to visible.
bool PartLink_IsHiddenFromMenu(DWORD* CarPart); // defined below
DWORD* PartLink_GetPartWithFilter(int CarTypeID, int CarSlotID, DWORD* CurrentPart, DWORD Filter);

void PartLink_ApplyVisibility(DWORD* RideInfo)
{
	if (!PartLink_ValidRideInfo(RideInfo) || !PartLink_EnabledForRide(RideInfo)) return;

	int CarType = *RideInfo;

	for (int i = 0; i < CARSLOTID_NUM; i++)
	{
		// If PartLink hides the part
		if (PartLinkSlotHidden[i])
		{
			// Runs after the whole slot loop, so this is the last word on the byte. The ENGINE
			// case in UpdatePartsEnabled sets HOOD, HOOD_UNDER and DECAL_HOOD back to 1 whenever
			// an engine part is fitted and the game flow is the front end, and would otherwise
			// undo this every time the car is rebuilt.
			*((BYTE*)RideInfo + 2104 + i) = 0;

			// Animated parts ignore the byte, so take the part away as well
			RideInfo[356 + i] = 0;
			continue;
		}
		else // Find and apply the first available part with the filter.
		{
			DWORD* Current = (DWORD*)(RideInfo[356 + i]);
			DWORD* Start = (!Current && PartLinkGoverned[i]) ? CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarType, i, 0, 0, -1) : Current;
			DWORD* Wanted = PartLink_GetPartWithFilter(CarType, i, Start, PartLinkSwapTarget[i]);
			bool MayReplace = !Current || PartLinkSwapTarget[i] || PartLinkRevert[i];
			if (MayReplace && Current != Wanted) RideInfo[356 + i] = (DWORD)Wanted;

			// Make the part visible again
			if (PartLinkGoverned[i]) *((BYTE*)RideInfo + 2104 + i) = 1;

			//continue;
		}
	}
}

// Used by PartSelectionScreen_SetupBodyShop to drop a category from the strip.
// Set by RideInfo_UpdatePartsEnabled, read by the menu. If UpdatePartsEnabled has not run for
// the car being looked at, this is the state of whatever car it ran for last, which in the body
// shop is the car on screen.
bool PartLink_IsSlotHidden(int CarSlotID)
{
	if (CarSlotID < 0 || CarSlotID >= CARSLOTID_NUM) return false;

	return PartLinkSlotHidden[CarSlotID];
}

// Parts that only ever arrive by being pulled in, never by being picked. Generalises a rule the
// game hardcodes one line below where this is called:
//
//     && (CarSlotID != 9 || (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) != 5)    "hood style 5 is never listed"
//
// Widebody doors already behave this way: <CAR>_KITW%02d_DOOR_LEFT is in no category and exists
// only because the widebody part drags it in.
bool PartLink_IsHiddenFromMenu(DWORD* CarPart)
{
	if (!CarPart) return false;

	// Both spellings: HIDE_MENU is moses' name for the same idea, HIDEMENU matches the other
	// attributes in this file. Reading one and not the other is a silent no-op on existing data.
	if (CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("HIDE_MENU"), 0) != 0)
		return true;

	return CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("HIDEMENU"), 0) != 0;
}

// Checks if a part has a swapped or hidden slot.
// Used to show an icon in the details pane.
bool PartLink_HasLink(DWORD* CarPart)
{
	if (!CarPart) return false;

	for (int i = 0; i < CARSLOTID_NUM; i++)
	{
		if (CarPart_HasAppliedAttribute(CarPart, PartLinkSwapSlotHashes[i])
			|| CarPart_HasAppliedAttribute(CarPart, PartLinkHideSlotHashes[i]))
			return true;
	}

	return false;
}

// Checks if a part matches the given swap filter
bool PartLink_MatchesFilter(DWORD* CarPart, DWORD FilterKey)
{
	bool HasFilter = false;
	
	if (!CarPart) return false;

	// SWAPSLOT_FILTER & SWAPSLOT_FILTER_<num>
	for (int i = 0; i < PARTLINK_FILTER_NUM; i++)
	{
		// Continue if the part doesn't have this attribute
		if (!CarPart_HasAppliedAttribute(CarPart, PartLinkSwapSlotFilterHashes[i])) continue;

		HasFilter = true;

		// If the part has this attribute, check if it matches the filter key
		if (CarPart_GetAppliedAttributeUParam(CarPart, PartLinkSwapSlotFilterHashes[i], 0) == FilterKey)
			return true;
	}

	// Vanilla/unlinked part has no SWAPSLOT_FILTER attributes and the filter key is 0, so it matches
	if (!HasFilter && !FilterKey) return true;
	
	// No matching filter found
	return false;
}

// Returns the current part if it matches the filter, otherwise returns the first part in the database that matches the filter
DWORD *PartLink_GetPartWithFilter(int CarTypeID, int CarSlotID, DWORD *CurrentPart, DWORD Filter)
{
	// If there is no current part, it cannot have a filter, so return 0
	if (!CurrentPart) return 0;

	// Check if the current part matches the filter, if so return it
	if (PartLink_MatchesFilter(CurrentPart, Filter)) return CurrentPart;

	// Otherwise, find the first available part in the database that matches the filter
	DWORD* Part;

	// Loop through all parts in the database for the given car type and slot
	for (Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, 0, -1);
		Part;
		Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, Part, -1))
	{
		if (PartLink_MatchesFilter(Part, Filter)) return Part;
	}

	// No matching part found, return 0
	return 0;
}

bool PartLink_IsPartFiltered(DWORD* CarPart, int CarTypeID, int CarSlotID)
{
	if (!PartLink_EnabledForCarType(CarTypeID)) return true;

	if (!CarPart) return false;
	DWORD FilterKey = PartLinkSwapTarget[CarSlotID];
	return PartLink_MatchesFilter(CarPart, FilterKey);
}

// Whether the links of the installed parts allow this part to be listed for the slot. PartLink_Resolve must have run first.
bool PartLink_IsPartListed(DWORD* CarPart, int CarTypeID, int CarSlotID)
{
	if (CarSlotID < 0 || CarSlotID >= CARSLOTID_NUM) return true;

	return !PartLink_IsHiddenFromMenu(CarPart) && !PartLink_IsSlotHidden(CarSlotID)
		&& PartLink_IsPartFiltered(CarPart, CarTypeID, CarSlotID);
}

// Called from DoUnlimiterStuffCodeCave.
void LoadPartLinks()
{
	PartLink_BuildHashTables();
}