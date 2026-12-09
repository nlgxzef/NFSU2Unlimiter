#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall ChooseDecalCategory_Setup(ChooseDecalCategory* screen, void* EDX_Unused)
{
	int LayoutID;
	int v3;
	DWORD* WideBodyPart;
	DWORD* QuarterPart;
	int v5;
	int ChooseDecalCategoryPackage;
	int PaintSetupPrice;
	int NumDecalSlots;
	char DecalMenuTexture[64];
	char DecalMenuString[64];

	screen->uiHelpHash = CT_bStringHash("HELP_GRAPHICS_SHOP_DECAL_SELECT_CATEGORY");
	if (screen->Options.Options.IsEmpty())
	{
		LayoutID = screen->LayoutID;
		
		switch (LayoutID)
		{
		case 0x20006: // Left Quarter Layout 1
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 57); // DECAL_LEFT_QUARTER
			if (!NumDecalSlots) NumDecalSlots = 1;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 136 + i, 1, CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"), bStringHash(DecalMenuString));
			}

			break;

		case 0x20007: // Left Quarter Layout 2
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 57); // DECAL_LEFT_QUARTER
			if (!NumDecalSlots) NumDecalSlots = 2;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_LREAR_QP_L1_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 136 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}

			break;

		case 0x20008: // Right Quarter Layout 1
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 58); // DECAL_RIGHT_QUARTER
			if (!NumDecalSlots) NumDecalSlots = 1;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 144 + i, 1, CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"), bStringHash(DecalMenuString));
			}

			break;

		case 0x20009: // Right Quarter Layout 2
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 58); // DECAL_RIGHT_QUARTER
			if (!NumDecalSlots) NumDecalSlots = 2;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_RREAR_QP_L1_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 144 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}

			break;

		case 0x2000A: // Hood Layout 1
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 52); // DECAL_HOOD
			if (!NumDecalSlots) NumDecalSlots = 4;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_HOOD_L1_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 96 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}

			break;

		case 0x2000B: // Hood Layout 2
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 52); // DECAL_HOOD
			if (!NumDecalSlots) NumDecalSlots = 4;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_HOOD_L2_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 96 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}

			break;

		case 0x10001: // Left Door
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 55); // DECAL_LEFT_DOOR
			if (!NumDecalSlots) NumDecalSlots = 6;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_LEFTDOOR_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 120 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}

			break;

		case 0x10002: // Right Door
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 56); // DECAL_RIGHT_DOOR
			if (!NumDecalSlots) NumDecalSlots = 6;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuTexture, "DECAL_RIGHTDOOR_SLOT%d", i);
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 128 + i, 1, bStringHash(DecalMenuTexture), bStringHash(DecalMenuString));
			}
			break;


		case 0x10003: // Left Panel Layout Selection
			ChooseDecalCategory_AddCategoryOption(screen, 0x20006, 0, CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"), CT_bStringHash("DECAL_LAYOUT1"));
			WideBodyPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 6);
			if (!WideBodyPart)
				ChooseDecalCategory_AddCategoryOption(screen, 0x20007, 0, CT_bStringHash("DECAL_LREAR_QP_LAYOUT1"), CT_bStringHash("DECAL_LAYOUT2"));
			else if ((((CarPart*)WideBodyPart)->GroupNumber_UpgradeLevel & 0xE0) == 0)
				ChooseDecalCategory_AddCategoryOption(screen, 0x20007, 0, CT_bStringHash("DECAL_LREAR_QP_LAYOUT1"), CT_bStringHash("DECAL_LAYOUT2"));
			screen->uiHelpHash = CT_bStringHash("HELP_DECAL_SUBMENU");
			break;

		case 0x10004: // Right Panel Layout Selection
			ChooseDecalCategory_AddCategoryOption(screen, 0x20008, 0, CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"), CT_bStringHash("DECAL_LAYOUT1"));
			WideBodyPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 6);
			if (!WideBodyPart)
				ChooseDecalCategory_AddCategoryOption(screen, 0x20009, 0, CT_bStringHash("DECAL_RREAR_QP_LAYOUT1"), CT_bStringHash("DECAL_LAYOUT2"));
			else if ((((CarPart*)WideBodyPart)->GroupNumber_UpgradeLevel & 0xE0) == 0)
				ChooseDecalCategory_AddCategoryOption(screen, 0x20009, 0, CT_bStringHash("DECAL_RREAR_QP_LAYOUT1"), CT_bStringHash("DECAL_LAYOUT2"));
			screen->uiHelpHash = CT_bStringHash("HELP_DECAL_SUBMENU");
			break;

		case 0x10005: // Hood Layout Selection
			ChooseDecalCategory_AddCategoryOption(screen, 0x2000A, 0, CT_bStringHash("DECAL_HOOD_LAYOUT1"), CT_bStringHash("DECAL_LAYOUT1"));
			ChooseDecalCategory_AddCategoryOption(screen, 0x2000B, 0, CT_bStringHash("DECAL_HOOD_LAYOUT2"), CT_bStringHash("DECAL_LAYOUT2"));
			screen->uiHelpHash = CT_bStringHash("HELP_DECAL_SUBMENU");
			break;

		case 0x10006: // Windshield
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 53); // DECAL_FRONT_WINDOW
			if (!NumDecalSlots) NumDecalSlots = 1;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 104 + i, 1, CT_bStringHash("DECAL_ZONE_WINDSHIELD"), bStringHash(DecalMenuString));
			}
			screen->uiHelpHash = CT_bStringHash("HELP_DECAL_SUBMENU");
			break;

		case 0x10007: // Rear Window
			NumDecalSlots = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, 54); // DECAL_REAR_WINDOW
			if (!NumDecalSlots) NumDecalSlots = 1;

			for (int i = 1; i <= NumDecalSlots; i++)
			{
				sprintf(DecalMenuString, "DECAL_SLOT%d", i);
				ChooseDecalCategory_AddCategoryOption(screen, 112 + i, 1, CT_bStringHash("DECAL_ZONE_REARWINDOW"), bStringHash(DecalMenuString));
			}
			screen->uiHelpHash = CT_bStringHash("HELP_DECAL_SUBMENU");
			break;

		case 0: // Decals Main
		default:
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10006, 0, CT_bStringHash("DECAL_ZONE_WINDSHIELD"), CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10007, 0, CT_bStringHash("DECAL_ZONE_REARWINDOW"), CT_bStringHash("DECAL_ZONE_REARWINDOW"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10005, 0, CT_bStringHash("DECAL_ZONE_HOOD"), CT_bStringHash("DECAL_ZONE_HOOD"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10001, 0, CT_bStringHash("DECAL_ZONE_LEFTDOOR"), CT_bStringHash("DECAL_ZONE_LEFTDOOR"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10002, 0, CT_bStringHash("DECAL_ZONE_RIGHTDOOR"), CT_bStringHash("DECAL_ZONE_RIGHTDOOR"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10003, 0, CT_bStringHash("DECAL_ZONE_LEFTPANEL"), CT_bStringHash("DECAL_ZONE_LEFTPANEL"));
			ChooseDecalCategory_AddCategoryOptionLock(screen, 0x10004, 0, CT_bStringHash("DECAL_ZONE_RIGHTPANEL"), CT_bStringHash("DECAL_ZONE_RIGHTPANEL"));
			break;
		}

		// the high word of LayoutID is the menu depth; field_164 keeps the selected option per depth
		IconPanel_SetInitialPos(&screen->Options, (BYTE)screen->field_164[(__int16)(screen->LayoutID >> 16)]);
		if (*(DWORD*)0x850078 == 1)
		{
			ChooseDecalCategory_ShowTotalPaintCost(screen);
			ChooseDecalCategory_UpdateTotalPaintCost(screen);
		}
		else
		{
			ChooseDecalCategory_HideTotalPaintCost(screen);
		}
		MenuScreen_RefreshHeader(screen);

		// Hide the scroll arrow on the side the selection can't go any further
		IconScroller& options = screen->Options;
		FEScrollBar& arrows = options.ScrollBar;
		if (options.pCurrentNode == (IconOption*)ThumbnailNode::FromLink(options.Options.GetHead()))
		{
			FEngSetInvisible((DWORD*)arrows.pFirstArrow);
		}
		else if (options.pCurrentNode == (IconOption*)ThumbnailNode::FromLink(options.Options.GetTail()))
		{
			FEngSetInvisible((DWORD*)arrows.pSecondArrow);
		}
		else
		{
			FEngSetVisible((DWORD*)arrows.pFirstArrow);
			FEngSetVisible((DWORD*)arrows.pSecondArrow);
		}
	}
}

void __fastcall ChooseDecalCategory_InstallNeededLayoutPart(ChooseDecalCategory* screen, void *EDX_Unused)
{
	DWORD* LayoutPart; // eax
	int LayoutID = 2; // [esp+0h] [ebp-4h]

	int location = CARSLOTID_LAST_NONRENDER;
	int slot = CARSLOTID_LAST_NONRENDER;

	switch (((DecalCategoryOption*)screen->Options.pCurrentNode)->OptionID)
	{
	case 0x20006: // Left Quarter Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_LEFT_QUARTER;
		slot = CARSLOTID_DECAL_LEFT_QUARTER_TEX0;
		break;

	case 0x20007: // Left Quarter Layout 2
		location = CARSLOTID_DECAL_LEFT_QUARTER;
		slot = CARSLOTID_DECAL_LEFT_QUARTER_TEX0;
		break;
		
	case 0x20008: // Right Quarter Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_RIGHT_QUARTER;
		slot = CARSLOTID_DECAL_RIGHT_QUARTER_TEX0;
		break;

	case 0x20009: // Right Quarter Layout 2
		location = CARSLOTID_DECAL_RIGHT_QUARTER;
		slot = CARSLOTID_DECAL_RIGHT_QUARTER_TEX0;
		break;

	case 0x2000A: // Hood Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_HOOD;
		slot = CARSLOTID_DECAL_HOOD_TEX0;
		break;

	case 0x2000B: // Hood Layout 2
		location = CARSLOTID_DECAL_HOOD;
		slot = CARSLOTID_DECAL_HOOD_TEX0;
		break;

	default:
		break;
	}

	LayoutPart = CarCustomizeManager_GetLayoutPart((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused, location, LayoutID);

	if (LayoutPart)
	{
		// Remove decals if new layout does not have enough slots
		int NumDecalSlots = CarPart_GetAppliedAttributeUParam(LayoutPart, CT_bStringHash("NUM_DECALS"), 0);

		for (int i = NumDecalSlots; i < 8; i++)
		{
			CarCustomizeManager_RemoveDecal((DWORD*)gCarCustomizeManager, slot + i);
		}

		// Finally install new layout part
		CarCustomizeManager_AddPaintShopPart((DWORD*)gCarCustomizeManager, location, LayoutPart);
	}
		
	CarCustomizeManager_ResetPreviewToPaintSetup((DWORD*)gCarCustomizeManager);
}

bool __fastcall ChooseDecalCategory_NeedsNewLayoutPart(ChooseDecalCategory* screen, void* EDX_Unused)
{
	DWORD* LayoutPart, *InstalledPart; // eax
	int LayoutID = 2; // [esp+0h] [ebp-4h]

	int location = CARSLOTID_LAST_NONRENDER;

	switch (((DecalCategoryOption*)screen->Options.pCurrentNode)->OptionID)
	{
	case 0x20006: // Left Quarter Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_LEFT_QUARTER;
		break;

	case 0x20007: // Left Quarter Layout 2
		location = CARSLOTID_DECAL_LEFT_QUARTER;
		break;

	case 0x20008: // Right Quarter Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_RIGHT_QUARTER;
		break;

	case 0x20009: // Right Quarter Layout 2
		location = CARSLOTID_DECAL_RIGHT_QUARTER;
		break;

	case 0x2000A: // Hood Layout 1
		LayoutID = 1;
		location = CARSLOTID_DECAL_HOOD;
		break;

	case 0x2000B: // Hood Layout 2
		location = CARSLOTID_DECAL_HOOD;
		break;

	default:
		break;
	}

	LayoutPart = CarCustomizeManager_GetLayoutPart((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused, location, LayoutID);
	if (!LayoutPart) return CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, location) != 0;

	InstalledPart = CarCustomizeManager_GetLayoutInSetup((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused, location);
	if (!InstalledPart)	InstalledPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, location);
	if (!InstalledPart) return true;

	int NumDecalSlots = CarPart_GetAppliedAttributeUParam(LayoutPart, CT_bStringHash("NUM_DECALS"), 0);
	int NumDecalSlotsInstalled = CarCustomizeManager_GetNumDecalsForInstalledLayoutPart((DWORD*)gCarCustomizeManager, location);

	return NumDecalSlots != NumDecalSlotsInstalled || *LayoutPart != *InstalledPart;
}