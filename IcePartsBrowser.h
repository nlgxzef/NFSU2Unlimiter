#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

bool ShouldShowColorValuesInsteadOfName(int CarSlotID)
{
	bool result = 0;

	switch (CarSlotID)
	{
	case CARSLOTID_UL_TIRE_SMOKE:
	case CARSLOTID_UL_EXHAUST_FLAME:
		result = 1;
		break;
	default:
		result = 0;
		break;
	}

	return result;
}

bool ShouldShowPaintedIcons(int CarSlotID)
{
	bool result = 0;

	switch (CarSlotID)
	{
	case CARSLOTID_UL_TIRE_SMOKE:
	case CARSLOTID_UL_EXHAUST_FLAME:
	case CARSLOTID_HEADLIGHT_BULB:
		result = 1;
		break;
	default:
		result = 0;
		break;
	}

	return result;
}

// The slot of the category a parts browser was opened for (IceSelectionThing::SlotID), or -1
int PartsBrowser_GetCarSlotID(PartsBrowserScreen* browser)
{
	IceSelectionThing* category = (IceSelectionThing*)browser->Category;
	return category ? category->SlotID : -1;
}

void __fastcall IcePartsBrowser_RefreshHeader(IcePartsBrowser* browser, void* EDX_Unused)
{
	//IcePartsBrowser_RefreshHeader_Game(browser);

	char const* FEPkg = browser->PackageName;
	int CarSlotID = PartsBrowser_GetCarSlotID(browser);

	if (!browser->Parts.NodeList.IsEmpty())
	{
		PartNode* CurSelPart = (PartNode*)browser->Parts.CurrentNode;

		if (CurSelPart)
		{
			CarPart* part = CurSelPart->ThePart;

			if (part)
			{
				if (ShouldShowColorValuesInsteadOfName(CarSlotID))
				{
					Color clr;
					clr.r = CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("RED"), 0) % 256;
					clr.g = CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("GREEN"), 0) % 256;
					clr.b = CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("BLUE"), 0) % 256;

					if (part->PartNameHash == CT_bStringHash("VINYL_L1_COLOR01"))
						FEngSetLanguageHash(FEPkg, CT_bStringHash("PART_NAME"), CT_bStringHash("STOCK"));
					else FEPrintf(FEPkg, CT_bStringHash("PART_NAME"), "%d, %d, %d (0x%0.6x)", clr.r, clr.g, clr.b, clr.rgba);
				}
				else
				{
					DWORD LanguageHash = CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("LANGUAGEHASH"), 0);

					if (LanguageHash) FEngSetLanguageHash(FEPkg, CT_bStringHash("PART_NAME"), LanguageHash);
					else FEPrintf(FEPkg, CT_bStringHash("PART_NAME"), CarPart_GetName((DWORD*)part));
				}
				
			}
			else FEPrintf(FEPkg, CT_bStringHash("PART_NAME"), "None");
		}

		int CurrentNodeIndex = ThumbnailScroller_GetCurrenNodeIndex(&browser->Parts);
		FEScrollBar_Update(&browser->ScrollBar, 1, browser->NumParts, CurrentNodeIndex);

		if (*(int*)_FEDatabase != 1 || *(int*)0x83898C == 1)
		{
			FEngSetInvisible_Pkg(FEPkg, CT_bStringHash("PRICE"));
		}
		else if (CurSelPart)
		{
			int Cost = PlayerCareerState_GetCarPartCost_Game((DWORD*)ThePlayerCareer, CarSlotID, (DWORD*)CurSelPart->ThePart);
			FEPrintf(FEPkg, CT_bStringHash("PRICE"), "%d", Cost);
		}
	}

	RefreshDetailsPane(FEPkg, &browser->Parts);
}

void __fastcall IcePartsBrowser_Scroll_RefreshHeader(IcePartsBrowser* browser, void* EDX_Unused)
{
	int CarSlotID = PartsBrowser_GetCarSlotID(browser);
	if (CarSlotID == CARSLOTID_UL_EXHAUST_FLAME || CarSlotID == CARSLOTID_UL_TIRE_SMOKE)
		AcidEffectSystem_KillAllActiveEffects((void*)0x8357E0); // WorldEffects

	IcePartsBrowser_RefreshHeader(browser, EDX_Unused);
}

void __fastcall IcePartsBrowser_DoTheAnimation(IcePartsBrowser* browser, void* EDX_Unused, int location, bool on)
{
	// Do custom animations
	if (!browser->Category) return;

	int CarSlotID = PartsBrowser_GetCarSlotID(browser);
	if (CarSlotID == CARSLOTID_HOOD)
	{
		IcePartsBrowser_DoTheAnimation_Game(browser, location, on);
		return;
	}

	GetAndDoFEPartAnim(CarSlotID, on, 1.0f);
}

void(__thiscall* IcePartsBrowser_BuildPartsList_Game)(IcePartsBrowser* browser) = (void(__thiscall*)(IcePartsBrowser*))0x5606E0;
void __fastcall IcePartsBrowser_BuildPartsList_2(IcePartsBrowser* browser, void* EDX_Unused)
{
	IcePartsBrowser_BuildPartsList_Game(browser);

	// Colorize Part icons
	int CarSlotID = PartsBrowser_GetCarSlotID(browser);
	if (CarSlotID == CARSLOTID_UL_TIRE_SMOKE || CarSlotID == CARSLOTID_UL_EXHAUST_FLAME)
	{
		bList& nodes = browser->Parts.NodeList;
		for (bNode* link = nodes.GetHead(); link != nodes.EndOfList(); link = link->GetNext())
		{
			ThumbnailNode* node = ThumbnailNode::FromLink(link);
			DWORD* Part = (DWORD*)node->Item;
			Color* clr = (Color*)&node->OriginalColor; // different format, channels swapped on purpose
			clr->b = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("RED"), 0) % 256;
			clr->g = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("GREEN"), 0) % 256;
			clr->r = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("BLUE"), 0) % 256;
		}
	}
}

void __fastcall IcePartsBrowser_BuildPartsList(IcePartsBrowser* browser, void* EDX_Unused)
{
	int CarSlotID = PartsBrowser_GetCarSlotID(browser);

	PartSelectionScreen_ResetCategories(&browser->Parts);

	browser->NumParts = 0;

	// Get parts list
	bTList<SelectablePart> PartList;
	PartList.InitList();
	GetIcePartsList(CarSlotID, &PartList, 0);

	if (PartList.IsEmpty())
	{
		sub_4DEF30(&PartList);
		return;
	}

	for (SelectablePart* selPart = PartList.GetHead();
		selPart != (SelectablePart*)PartList.EndOfList();
		selPart = selPart->GetNext())
	{
		PartNode* node = PartNode_New(selPart->ThePart);
		if (!node) continue;

		Color clr(0xFFFFFFFF);

		if (node->ThePart && ShouldShowPaintedIcons(CarSlotID))
		{
			DWORD* Part = (DWORD*)node->ThePart;
			if (node->ThePart->PartNameHash != CT_bStringHash("VINYL_L1_COLOR01"))
			{
				clr.b = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("RED"), 0) % 256;
				clr.g = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("GREEN"), 0) % 256;
				clr.r = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("BLUE"), 0) % 256;
			}
		}

		FEObject* nodeFEObj = ThumbnailScroller_AddNode(&browser->Parts, node, 1, clr);

		// Icon and color
		if (nodeFEObj)
		{
			if (selPart->ThePart)
				nodeFEObj->Handle = CarPart_GetAppliedAttributeUParam((DWORD*)selPart->ThePart, CT_bStringHash("TEXTUREHASH"), CT_bStringHash("GENERIC_ICON_PARTS")); // Icon via attribute
			else
				nodeFEObj->Handle = CT_bStringHash("GENERIC_ICON_PARTS");

			nodeFEObj->Flags |= 0x400000u; // requires refresh
		}

		++browser->NumParts;
	}

	if (browser->Parts.NodeList.IsEmpty())
	{
		sub_4DEF30(&PartList);
		return;
	}

	// Find and snap to installed part
	DWORD* Part = RideInfo_GetPart((RideInfo*)gTheRideInfo, CarSlotID);
	ThumbnailNode* SnapTo = (Part && CarSlotID != CARSLOTID_FRONT_WHEEL) ? ThumbnailScroller_FindNode(&browser->Parts, (DWORD)Part) : nullptr;
	if (!SnapTo) SnapTo = browser->Parts.GetHead();

	ThumbnailScroller_SnapToNode(&browser->Parts, SnapTo);
	if (Part && CarSlotID != CARSLOTID_FRONT_WHEEL) browser->Parts.NodeList.TraversebList(nullptr); // as the game does after FindNode

	browser->Parts.field_2F = 1;
	ThumbnailScroller_SetVisibility(&browser->Parts, 1);

	PartNode* cur = (PartNode*)browser->Parts.CurrentNode;
	if (cur && cur->ThePart)
		CarCustomizeManager_PreviewPart((DWORD*)gCarCustomizeManager, CarSlotID, (DWORD*)cur->ThePart);

	CarViewer_SetLookAtPart(CarSlotID, 0, 0, 0); // doesn't reference this??

	sub_4DEF30(&PartList);
}

void IcePartsBrowser_TriggerSpecialEffect(int CarSlotID)
{
	switch (CarSlotID)
	{
	case CARSLOTID_UL_EXHAUST_FLAME:
		FETriggerCarEffect(CARFX_NITRO, 1.0f, TERRAIN_TYPE_NONE);
		break;
	case CARSLOTID_UL_TIRE_SMOKE:
		for (int pos = CARFXPOS_TIRE_FL; pos <= CARFXPOS_TIRE_RL; pos++)
		{
			FETriggerCarEffect(CARFX_SKID_SMOKE, 1.0f, TERRAIN_TYPE_ROAD | (pos << 16));
			FETriggerCarEffect(CARFX_TIRE_SPEW, 1.0f, TERRAIN_TYPE_ROAD | (pos << 16));
		}
		break;
	}
}

void __fastcall IcePartsBrowser_NotificationMessage(IcePartsBrowser* browser, void* EDX_Unused, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2)
{
	int CarSlotID = PartsBrowser_GetCarSlotID(browser);

	if (CarSlotID == CARSLOTID_UL_EXHAUST_FLAME || CarSlotID == CARSLOTID_UL_TIRE_SMOKE)
	{
		if (message == CT_bStringHash("PAD_BUTTON1"))
		{
			if (IceHelpBarButton1Clicked) IceSpecialEffectLooping = !IceSpecialEffectLooping; // help bar button: on/off
			else if (IceSpecialEffectLooping) IceSpecialEffectLooping = false;                // C while on: off, like NOS Purge
			else IcePartsBrowser_TriggerSpecialEffect(CarSlotID);                             // C: one shot
		}
		else if (message == 0xC98356BA) // browser tick: NOS Purge re-triggers its effect here (0x5692DB)
		{
			if (browser->IsLeaving) IceSpecialEffectLooping = false; // the browser is leaving
			else if (IceSpecialEffectLooping) IcePartsBrowser_TriggerSpecialEffect(CarSlotID);
		}
	}

	IcePartsBrowser_NotificationMessage_Game(browser, message, fe_obj, param1, param2);
}