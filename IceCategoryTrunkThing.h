#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define IceCategoryTrunkThing_vTable 0x79BE54

void __fastcall IceCategoryTrunkThing_Create(IceCategoryTrunkThing* option, void *EDX_Unused, DWORD TextureHash, DWORD StringHash)
{
	IceSelectionThing_Create(
		option,
		CARSLOTID_TRUNK_AUDIO, 
		TextureHash,
		StringHash,
		0,
		0,
		0);

	option->vtbl = (void*)IceCategoryTrunkThing_vTable;
	option->IceCategory = -1;
	option->Locked = IceCategoryIsLocked(CARSLOTID_TRUNK_AUDIO);
	option->field_23 = 1;
}

char const* IceMainPackageName = 0;
DWORD IceMainLastButton = 0;
bool IceMainLastButtonSaved = false;

void(__thiscall* IceCategoryTrunkThing_React_Game)(DWORD* IceCategoryTrunkThing, char const* pkg, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2) = (void(__thiscall*)(DWORD*, char const*, DWORD, DWORD*, DWORD, DWORD))0x55BFB0;

void __fastcall IceCategoryTrunkThing_React(DWORD* IceCategoryTrunkThing, void* EDX_Unused, char const* pkg, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2)
{
	if (message == CT_bStringHash("BUTTON_PRESSED") && *(int*)0x838998 == 0 && IceMainPackageName)
	{
		IceMainLastButton = FEngGetLastButton(IceMainPackageName);
		IceMainLastButtonSaved = true;
	}

	IceCategoryTrunkThing_React_Game(IceCategoryTrunkThing, pkg, message, fe_obj, param1, param2);
}