#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"

enum CarSlotAnimLocation : BYTE
{
    None = 0xFF,
    Hood = 0,
    Trunk = 1,
    LeftDoor = 2,
    RightDoor = 3
};

struct CarSlotAnim
{
    CarSlotAnimLocation primary;
    CarSlotAnimLocation secondary;
};

struct CarSlotAnimHookup
{
    CarSlotAnim slots[CARSLOTID_NUM];
};

CarSlotAnimHookup* CarSlotAnimHookupTable;
CarSlotAnimHookup CarSlotAnimHookupTable_ExtraAttachments;

void CarSlotAnimHookup_InitForExtraAttachments()
{
	// Copy old hookup table to new one
	memcpy(&CarSlotAnimHookupTable_ExtraAttachments, CarSlotAnimHookupTable, sizeof(CarSlotAnimHookup));
    
    for (int i = 0; i < 6; i++)
    {
        CarSlotAnimHookupTable_ExtraAttachments.slots[ExtraAttachmentSlots[i]].primary = CarSlotAnimLocation::None;
        CarSlotAnimHookupTable_ExtraAttachments.slots[ExtraAttachmentSlots[i]].secondary = CarSlotAnimLocation::None;
	}
}

// Unused

struct CarSlotAnimHide
{
    BYTE data[0x80];
};

CarSlotAnimHide* CarSlotAnimHideOpenTable;
CarSlotAnimHide* CarSlotAnimHideClosedTable;

void DoFEPartAnim(int location, bool on, float amount)
{
	int state = FEGetAnimationState(location);

	if (on && state != 0)
	{
		FEDoCarPartAnimNow(location, on, amount);
	}
	if (!on && (state == 0 || state == 2)) // close it even if it hasn't finished opening
	{
		FEDoCarPartAnimNow(location, on, amount);
	}
}

void GetAndDoFEPartAnim(int CarSlotID, bool on, float amount)
{
	DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
	int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
	int CarTypeNameHash = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 8))(FECarConfig);

	int location = CarConfigs[CarTypeID].Animations.AnimationType[CarSlotID];
	bool loaded = IsCarPartsAnimLoadedForCar(CarTypeNameHash);

	if (loaded)
	{
		if (location == 6) // Both hood and trunk
		{
			DoFEPartAnim(0, on, amount);
			DoFEPartAnim(1, on, amount);
		}
		else if (location == 5) // Both doors
		{
			DoFEPartAnim(2, on, amount);
			DoFEPartAnim(3, on, amount);
		}
		else if (location == 4) // Explode (all)
		{
			DoFEPartAnim(0, on, amount);
			DoFEPartAnim(1, on, amount);
			DoFEPartAnim(2, on, amount);
			DoFEPartAnim(3, on, amount);
		}
		else if (location >= 0 && location <= 3) // Not none
		{
			DoFEPartAnim(location, on, amount);
		}
	}
}

#define PARTANIM_LOCATIONS 4

DWORD* (*CAnimCarPartsScene_Find)(DWORD CarHash) = (DWORD * (*)(DWORD))0x433A30;
DWORD* (__thiscall* CAnimCarPartsScene_GetCarPartEntity)(DWORD* Scene, int Location, int Variant) = (DWORD * (__thiscall*)(DWORD*, int, int))0x433AD0;
void (*GetCarPartPivotMatrix)(DWORD CarHash, int Location, bMatrix4* Matrix, int Variant) = (void(*)(DWORD, int, bMatrix4*, int))0x433F40;
void (*GetCarPartAnimMatrix)(DWORD CarHash, int Location, bMatrix4* Matrix, int Piece) = (void(*)(DWORD, int, bMatrix4*, int))0x434190;
void (*GetCarPartInitAnimMatrix)(DWORD CarHash, int Location, bMatrix4* Matrix, int Piece) = (void(*)(DWORD, int, bMatrix4*, int))0x434460;

#define OffsetOfCarPartEntityAnim 0x10 // left null by the entity's Init when its tracks were not found

const DWORD PartAnim_SetAttributes[PARTANIM_LOCATIONS][2] =
{
	{ CT_bStringHash("ANIM_HOOD"),       CT_bStringHash("ANIM_HOOD2") },
	{ CT_bStringHash("ANIM_TRUNK"),      CT_bStringHash("ANIM_TRUNK2") },
	{ CT_bStringHash("ANIM_LEFT_DOOR"),  CT_bStringHash("ANIM_LEFT_DOOR2") },
	{ CT_bStringHash("ANIM_RIGHT_DOOR"), CT_bStringHash("ANIM_RIGHT_DOOR2") },
};

const int PartAnim_OwnSlots[PARTANIM_LOCATIONS] = { CARSLOTID_HOOD, CARSLOTID_TRUNK, CARSLOTID_DOOR_LEFT, CARSLOTID_DOOR_RIGHT };

// The slot and piece CarRenderInfo::Render is drawing, from its anim location code cave (0x623458).
DWORD* PartAnim_RenderCarRenderInfo = 0;
int PartAnim_RenderSlotPiece = 0; // CarSlotID * 2 + piece

// The set to take the animation and the pivot from, while the render asks for a part's matrices.
DWORD PartAnim_SetHash = 0;

DWORD PartAnim_FindSet(DWORD* RideInfo, int Location, int CarSlotID, int Piece)
{
	if (!RideInfo || Location < 0 || Location >= PARTANIM_LOCATIONS) return 0;

	int Slots[3] = { PartAnim_OwnSlots[Location], Location >= CarSlotAnimLocation::LeftDoor ? CARSLOTID_DOOR_STYLE : -1, CARSLOTID_BODY };
	bool SecondPiece = Piece == 1 && CarSlotID == PartAnim_OwnSlots[Location];

	for (int Attribute = SecondPiece ? 1 : 0; Attribute >= 0; Attribute--)
	{
		for (int s : Slots)
		{
			if (s < 0) continue;

			DWORD* Part = RideInfo_GetPart((::RideInfo*)RideInfo, s);
			if (!Part) continue;

			DWORD Set = CarPart_GetAppliedAttributeUParam(Part, PartAnim_SetAttributes[Location][Attribute], 0);
			if (Set && CAnimCarPartsScene_Find(Set)) return Set;
		}
	}

	return 0;
}

DWORD PartAnim_FindRenderSet(int Location, int Piece)
{
	DWORD* CarRenderInfo = PartAnim_RenderCarRenderInfo;
	if (!CarRenderInfo) return 0;

	return PartAnim_FindSet((DWORD*)CarRenderInfo[1], Location, PartAnim_RenderSlotPiece / 2, Piece); // RideInfo
}

// 0x6235C4 CarRenderInfo::Render
void PartAnim_GetCarPartInitAnimMatrix(DWORD CarHash, int Location, bMatrix4* Matrix, int Piece)
{
	PartAnim_SetHash = PartAnim_FindRenderSet(Location, Piece);
	GetCarPartInitAnimMatrix(CarHash, Location, Matrix, Piece);
	PartAnim_SetHash = 0;
}

// 0x6235F5 CarRenderInfo::Render
void PartAnim_GetCarPartAnimMatrix(DWORD CarHash, int Location, bMatrix4* Matrix, int Piece)
{
	PartAnim_SetHash = PartAnim_FindRenderSet(Location, Piece);
	GetCarPartAnimMatrix(CarHash, Location, Matrix, Piece);
	PartAnim_SetHash = 0;
}

// 0x434273 GetCarPartAnimMatrix, 0x434518 GetCarPartInitAnimMatrix
// Both ask for the animation before the pivot, so a set without a usable animation for this
// location and variant hands the pivot back to the car too.
DWORD* __fastcall PartAnim_GetCarPartEntity(DWORD* Scene, void* EDX_Unused, int Location, int Variant)
{
	if (PartAnim_SetHash)
	{
		DWORD* SetScene = CAnimCarPartsScene_Find(PartAnim_SetHash);
		DWORD* Entity = SetScene ? CAnimCarPartsScene_GetCarPartEntity(SetScene, Location, Variant) : 0;

		if (Entity && *(DWORD*)((BYTE*)Entity + OffsetOfCarPartEntityAnim)) return Entity;

		PartAnim_SetHash = 0;
	}

	return CAnimCarPartsScene_GetCarPartEntity(Scene, Location, Variant);
}

// 0x43441D GetCarPartAnimMatrix, 0x434531 GetCarPartInitAnimMatrix
void PartAnim_GetCarPartPivotMatrix(DWORD CarHash, int Location, bMatrix4* Matrix, int Variant)
{
	GetCarPartPivotMatrix(PartAnim_SetHash ? PartAnim_SetHash : CarHash, Location, Matrix, Variant);
}

// Sets in files of their own
//
// A set can also be a file of its own next to the car's, CARS\<CAR>\PARTS_ANIMATIONS_<ANYTHING>.BIN,
// which PartAnimatorulator opens as it opens the car's. Those are loaded right after the car's own
// file starts loading (CarLoader::LoadPartsAnim, 0x61C600) and unloaded right before it, at each of
// the four places the game unloads it: every one goes on to remove all the parts animation scenes
// left (0x438140 with 0), which would leave a set's header without its scene if the set's file
// were unloaded later. UnloadResourceFile (0x580E90) waits for a file still loading.

#define PARTANIM_MAX_SET_FILES 8

DWORD* (*LoadResourceFile)(const char* Filename, int, int, int, void(*Callback)(void*), void* Param) = (DWORD * (*)(const char*, int, int, int, void(*)(void*), void*))0x57CFB0;
void (*UnloadResourceFile)(DWORD* File) = (void(*)(DWORD*))0x580E90;

DWORD* PartAnim_SetFiles[PARTANIM_MAX_SET_FILES];
char PartAnim_SetFileNames[PARTANIM_MAX_SET_FILES][MAX_PATH]; // kept while the files load, as the car's own name is

void PartAnim_SetFileLoaded(void*)
{
}

void PartAnim_UnloadSetFiles()
{
	for (int i = 0; i < PARTANIM_MAX_SET_FILES; i++)
	{
		if (PartAnim_SetFiles[i]) UnloadResourceFile(PartAnim_SetFiles[i]);
		PartAnim_SetFiles[i] = 0;
	}
}

void PartAnim_LoadSetFiles(const char* CarFile)
{
	PartAnim_UnloadSetFiles();

	// CARS\<CAR>\ from the car's own file, looked for next to the game's exe
	const char* Slash = strrchr(CarFile, '\\');
	if (!Slash) return;
	std::string Folder(CarFile, Slash + 1 - CarFile);

	char GamePath[MAX_PATH];
	DWORD Length = GetModuleFileNameA(NULL, GamePath, MAX_PATH);
	char* GameSlash = (Length && Length < MAX_PATH) ? strrchr(GamePath, '\\') : 0;
	if (!GameSlash) return;
	GameSlash[1] = 0;

	std::string Pattern = std::string(GamePath) + Folder + "PARTS_ANIMATIONS_*.BIN";

	WIN32_FIND_DATAA Found;
	HANDLE Find = FindFirstFileA(Pattern.c_str(), &Found);
	if (Find == INVALID_HANDLE_VALUE) return;

	int Count = 0;

	do
	{
		if (Found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
		if (Folder.size() + strlen(Found.cFileName) >= MAX_PATH) continue;

		sprintf(PartAnim_SetFileNames[Count], "%s%s", Folder.c_str(), Found.cFileName);
		PartAnim_SetFiles[Count] = LoadResourceFile(PartAnim_SetFileNames[Count], 0, 0, 1, PartAnim_SetFileLoaded, 0);
		Count++;
	} while (Count < PARTANIM_MAX_SET_FILES && FindNextFileA(Find, &Found));

	FindClose(Find);
}

// 0x61C6D6 CarLoader::LoadPartsAnim
DWORD* PartAnim_LoadPartsAnimFile(const char* Filename, int a2, int a3, int a4, void(*Callback)(void*), void* Param)
{
	DWORD* File = LoadResourceFile(Filename, a2, a3, a4, Callback, Param);
	PartAnim_LoadSetFiles(Filename);
	return File;
}

// 0x61C5C2, 0x61C61F, 0x6379E5, 0x63B0F8, where the car's parts animations are unloaded
void PartAnim_UnloadPartsAnimFile(DWORD* File)
{
	PartAnim_UnloadSetFiles();
	UnloadResourceFile(File);
}

// ANIM_LOCATION / ANIM_LOCATION2: the animation location a part follows, overriding every slot rule
const DWORD PartAnim_LocationAttributes[2] = { CT_bStringHash("ANIM_LOCATION"), CT_bStringHash("ANIM_LOCATION2") };

#define PARTANIM_LOCATION_UNKNOWN -2 // no attribute (or an unknown value): keep what the slot rules decided

// Key value -> CarSlotAnimLocation (-1 = none), or PARTANIM_LOCATION_UNKNOWN
int PartAnim_LocationFromKey(DWORD Key)
{
	switch (Key)
	{
	case CT_bStringHash("NONE"):       return -1;
	case CT_bStringHash("HOOD"):       return CarSlotAnimLocation::Hood;
	case CT_bStringHash("TRUNK"):      return CarSlotAnimLocation::Trunk;
	case CT_bStringHash("LEFT_DOOR"):  return CarSlotAnimLocation::LeftDoor;
	case CT_bStringHash("RIGHT_DOOR"): return CarSlotAnimLocation::RightDoor;
	default:                           return PARTANIM_LOCATION_UNKNOWN;
	}
}

int PartAnim_GetPartAnimLocation(DWORD* Part, int Piece)
{
	if (!Part) return PARTANIM_LOCATION_UNKNOWN;

	for (int Attribute = Piece == 1 ? 1 : 0; Attribute >= 0; Attribute--)
	{
		DWORD Key = CarPart_GetAppliedAttributeUParam(Part, PartAnim_LocationAttributes[Attribute], 0);
		if (!Key) continue;

		int PartLocation = PartAnim_LocationFromKey(Key);
		if (PartLocation != PARTANIM_LOCATION_UNKNOWN) return PartLocation;

		bReleasePrintf("PartAnim_GetPartAnimLocation: part %08X has an unknown %s value %08X, ignored\n",
			*Part, Attribute ? "ANIM_LOCATION2" : "ANIM_LOCATION", Key);
	}

	return PARTANIM_LOCATION_UNKNOWN;
}

void InitPartAnimations()
{
	injector::MakeCALL(0x61C6D6, PartAnim_LoadPartsAnimFile, true); // CarLoader::LoadPartsAnim
	injector::MakeCALL(0x61C5C2, PartAnim_UnloadPartsAnimFile, true); // CarLoader, 0x61C5B0
	injector::MakeCALL(0x61C61F, PartAnim_UnloadPartsAnimFile, true); // CarLoader::LoadPartsAnim
	injector::MakeCALL(0x6379E5, PartAnim_UnloadPartsAnimFile, true);
	injector::MakeCALL(0x63B0F8, PartAnim_UnloadPartsAnimFile, true);

	injector::MakeCALL(0x6235C4, PartAnim_GetCarPartInitAnimMatrix, true); // CarRenderInfo::Render
	injector::MakeCALL(0x6235F5, PartAnim_GetCarPartAnimMatrix, true); // CarRenderInfo::Render

	injector::MakeCALL(0x434273, PartAnim_GetCarPartEntity, true); // GetCarPartAnimMatrix
	injector::MakeCALL(0x434518, PartAnim_GetCarPartEntity, true); // GetCarPartInitAnimMatrix
	injector::MakeCALL(0x43441D, PartAnim_GetCarPartPivotMatrix, true); // GetCarPartAnimMatrix
	injector::MakeCALL(0x434531, PartAnim_GetCarPartPivotMatrix, true); // GetCarPartInitAnimMatrix
}