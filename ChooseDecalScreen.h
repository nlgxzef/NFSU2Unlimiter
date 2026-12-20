#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#define DECAL_INITIAL_ALL '?'
#define DECAL_INITIAL_START '@'
#define DECAL_INITIAL_END 'Z'

BYTE DecalInitial = DECAL_INITIAL_START;

void ScrollDecalInitial(int direction)
{
	DecalInitial += direction;
	if (DecalInitial > DECAL_INITIAL_END)
	{
		DecalInitial = FilterDecalsByInitials == 2 ? DECAL_INITIAL_ALL : DECAL_INITIAL_START;
	}
	if (DecalInitial < (FilterDecalsByInitials == 2 ? DECAL_INITIAL_ALL : DECAL_INITIAL_START))
	{
		DecalInitial = DECAL_INITIAL_END;
	}
}

BYTE GetDecalInitial(DWORD* part)
{
	char const* name = CarPart_GetName(part);
	return *(BYTE*)name;
}

bool IsDecalInitial(DWORD* part)
{
	if (DecalInitial == DECAL_INITIAL_ALL) return true;
	
	BYTE intl = GetDecalInitial(part);
	if (DecalInitial == DECAL_INITIAL_START)
	{
		return intl <= DECAL_INITIAL_START || intl > DECAL_INITIAL_END;
	}
	return intl == DecalInitial;
}

void __fastcall ChooseDecalScreen_RefreshHeader(ChooseDecalScreen* screen, void* EDX_Unused)
{
	ChooseDecalScreen_RefreshHeader_Game(screen);

	RefreshDetailsPane(screen->PackageName, &screen->Parts);

	if (FilterDecalsByInitials)
	{
		if (DecalInitial != DECAL_INITIAL_ALL) FEPrintf(screen->PackageName, CT_bStringHash("INITIAL"), "%c", DecalInitial);
		else FEPrintf(screen->PackageName, CT_bStringHash("INITIAL"), "*");
	}
	else
	{
		FEngSetInvisible_Pkg(screen->PackageName, CT_bStringHash("INITIAL_GROUP"));
		FEngSetInvisible_Pkg(screen->PackageName, CT_bStringHash("PC_LTRIGGER_ICON"));
		FEngSetInvisible_Pkg(screen->PackageName, CT_bStringHash("PC_RTRIGGER_ICON"));
	}
}

bool IsDecalWhite(DWORD* part)
{
	DWORD name = CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("NAME"), 0);
	DWORD brand_name = CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("BRAND_NAME"), 0);

	return name != brand_name;
}

bool IsDecalAvailable(DWORD* Part, DWORD IsWhite)
{
	bool result = 0;
	
	result = IsWhite != IsDecalWhite(Part);
	if (result && FilterDecalsByInitials) result = IsDecalInitial(Part);

	return result;
}

int GetDecalsList(int CarSlotID, bTList<SelectablePart> *DecalsList, DWORD IsWhite)
{
	int result = 0;

	if (CarSlotID >= CARSLOTID_DECAL_HOOD_TEX0 && CarSlotID <= CARSLOTID_DECAL_RIGHT_QUARTER_TEX7)
	{
		DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
		int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
		int CarPartID = GetCarPartFromSlot(CarSlotID);

		for (DWORD *Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, 0, -1);
			Part;
			Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, Part, -1))
		{

			if (IsDecalAvailable(Part, IsWhite))
			{
				SelectablePart* newPart = (SelectablePart*)j__malloc(sizeof(SelectablePart));
				if (newPart)
				{
					newPart->ThePart = (CarPart*)Part;
					newPart->field_0C = 0; // the game leaves it 0 too

					DecalsList->AddTail(newPart);

					result++;
				}
			}
			
		}
	}
	
	return result;
}

void(__thiscall* ChooseDecalScreen_Setup)(ChooseDecalScreen* screen) = (void(__thiscall*)(ChooseDecalScreen*))0x560250;

void __fastcall ChooseDecalScreen_ScrollInitials(ChooseDecalScreen* screen, void* EDX_Unused, int direction)
{
	ScrollDecalInitial(direction);
	
	ChooseDecalScreen_Setup(screen);
	ChooseDecalScreen_RefreshHeader(screen, EDX_Unused);
}

// The game's check uses the icon's own position, so the icon must not be inside a group in the FNG
bool ChooseDecalScreen_IsIconClicked(ChooseDecalScreen* screen, DWORD icon_hash)
{
	return sub_52D100((DWORD*)FEngFindObject(screen->PackageName, icon_hash));
}

void ChooseDecalScreen_HandleMouseChanged(ChooseDecalScreen* screen, void* EDX_Unused)
{
	// Not ready yet, closing or a dialog is open
	if (!screen->field_111 || screen->field_110 || FEngIsPackagePushed("GenericDialog_SMALL.fng")) return;

	DWORD icon_hash;
	int direction;
	if (ChooseDecalScreen_IsIconClicked(screen, CT_bStringHash("PC_LTRIGGER_ICON")))
	{
		icon_hash = CT_bStringHash("PC_LTRIGGER_ICON");
		direction = -1;
	}
	else if (ChooseDecalScreen_IsIconClicked(screen, CT_bStringHash("PC_RTRIGGER_ICON")))
	{
		icon_hash = CT_bStringHash("PC_RTRIGGER_ICON");
		direction = 1;
	}
	else return;

	ChooseDecalScreen_ScrollInitials(screen, EDX_Unused, direction);
	FEngSetScript_Pkg(screen->PackageName, icon_hash, "BLINK", true);
	MakeFrontendSound(direction < 0 ? 4 : 5, screen->SoundOwner); // same sounds as the scroll bar arrows
}

void __fastcall ChooseDecalScreen_NotificationMessage(ChooseDecalScreen* screen, void* EDX_Unused, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2)
{
	switch (message)
	{
		// TODO: Add message responses to FNGs
	case CT_bStringHash("PAD_LTRIGGER"):
		ChooseDecalScreen_ScrollInitials(screen, EDX_Unused, -1);
		break;
	case CT_bStringHash("PAD_RTRIGGER"):
		ChooseDecalScreen_ScrollInitials(screen, EDX_Unused, 1);
		break;
	case CT_bStringHash("PAD_BUTTON1"):
	case CT_bStringHash("PAD_BUTTON1_RELEASED"):
		ChooseDecalScreen_ToggleColors_Game((DWORD*)screen);
		break;
	case CT_bStringHash("FEMSG_MOUSE_CHANGED"):
		ChooseDecalScreen_NotificationMessage_Game((DWORD*)screen, message, fe_obj, param1, param2);
		ChooseDecalScreen_HandleMouseChanged(screen, EDX_Unused);
		break;
	default:
		ChooseDecalScreen_NotificationMessage_Game((DWORD*)screen, message, fe_obj, param1, param2);
		break;
	}
}

// 0x56BE1D
void __declspec(naked) ChooseDecalScreen_NotificationMessage_DoubleMessageFixCodeCave()
{
	_asm
	{
		cmp eax, edi
		jnz loc_56BE22 // 2nd message has different eax and edi values

		call ChooseDecalScreen_ToggleColors_Game

		loc_56BE22 :
		push 0x56BE22
			retn
	}
}