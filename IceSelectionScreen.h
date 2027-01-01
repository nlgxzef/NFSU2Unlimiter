#include "stdio.h"
#include "InGameFunctions.h"
#include "UnlockSystem.h"

DWORD GetCarTypeNameHashFromFECarConfig()
{
	DWORD* FECarConfig = (DWORD*)*(DWORD*)_FECarConfigRef;
	return (DWORD)(*(int(__thiscall**)(DWORD*))(*(DWORD*)FECarConfig + 8))(FECarConfig);
}

void __fastcall IceSelectionScreen_DoSpecialScroll(IceSelectionScreen* screen, void* EDX_Unused, IceSelectionThing* option, bool on)
{
	IceSelectionScreen_DoSpecialScroll_Game(screen, option, on);

	if (option)
	{
		GetAndDoFEPartAnim(option->SlotID, on, 1.0f);
	}
}

#define ICE_HELPBAR_BUTTON1_MASK 0x80409
#define ICE_HELPBAR_BUTTON1_BIT 0x80000
#define ICE_HELPBAR_TEXT_EXHAUST_FLAME CT_bStringHash("HELP_BAR_TEST_EXHAUST_FLAME") // new string
#define ICE_HELPBAR_TEXT_TIRE_SMOKE CT_bStringHash("HELP_BAR_TEST_TIRE_SMOKE")       // new string

DWORD IceHelpBarButton1Text = 0; // label override, 0 = stock label
bool IceHelpBarButton1Clicked = false;
bool IceSpecialEffectLooping = false;

void IceSelectionScreen_ForwardHelpBarButton1(DWORD message, char const* pkg)
{
	IceHelpBarButton1Clicked = true;
	FEngSendMessageToPackage(message, pkg);
	IceHelpBarButton1Clicked = false;
}

int(__thiscall* HelpBar_GetButtonText_Game)(DWORD* HelpBar, int flag) = (int(__thiscall*)(DWORD*, int))0x52D330;

int __fastcall HelpBar_GetButtonText(DWORD* HelpBar, void* EDX_Unused, int flag)
{
	if (IceHelpBarButton1Text && (flag & ICE_HELPBAR_BUTTON1_BIT))
	{
		char const* HelpBarPackage = *(char const**)((BYTE*)HelpBar + 88);
		if (HelpBarPackage && !_stricmp(HelpBarPackage, "UI_ICEMAIN.fng")) return IceHelpBarButton1Text;
	}

	return HelpBar_GetButtonText_Game(HelpBar, flag);
}

void __fastcall IceSelectionScreen_StartBrowsingParts(IceSelectionScreen* screen, void* EDX_Unused)
{
	IceHelpBarButton1Text = 0;
	IceSpecialEffectLooping = false;

	IceSelectionScreen_StartBrowsingParts_Game(screen);

	IceSelectionThing* option = (IceSelectionThing*)screen->Options.pCurrentNode;
	if (!option) return;

	DWORD Text = 0;
	switch (option->SlotID)
	{
	case CARSLOTID_UL_EXHAUST_FLAME:
		Text = ICE_HELPBAR_TEXT_EXHAUST_FLAME;
		break;
	case CARSLOTID_UL_TIRE_SMOKE:
		Text = ICE_HELPBAR_TEXT_TIRE_SMOKE;
		break;
	default:
		return;
	}

	IceHelpBarButton1Text = Text;
	IceSelectionScreen_SetExtraFunctionTextVisibility(screen, 1);
	FEngSetLanguageHash(screen->PackageName, CT_bStringHash("CUSTOMIZE"), Text);
	sub_54E6E0(*(DWORD**)0x8384D8, ICE_HELPBAR_BUTTON1_MASK, "UI_ICEMAIN.fng");
}

void __fastcall IceSelectionScreen_StopBrowsingParts(IceSelectionScreen* screen, void* EDX_Unused)
{
	IceHelpBarButton1Text = 0;
	IceSpecialEffectLooping = false;
	IceSelectionScreen_StopBrowsingParts_Game(screen);
}

int GetIcePartsList(int CarSlotID, bTList<SelectablePart>* PartsList, unsigned int Unk)
{
	int PartsCount = 0; // eax MAPDST
	bool FirstCandidate = true;

	PartLink_Resolve((DWORD*)gTheRideInfo); // the installed car, not the preview

	int SomethingUnk = *(int*)0x8389B0;
	DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
	int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
	int CarPartID = GetCarPartFromSlot(CarSlotID);

	DWORD* TheCarPart = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, -1);

	switch (CarSlotID)
	{
	case CARSLOTID_HOOD: // Split Hoods
		FirstCandidate = true;
		while (TheCarPart)
		{
			if (((CarPart*)TheCarPart)->PartID == CarPartID && (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) == 5
				&& IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate)
				&& PartLink_IsPartListed(TheCarPart, CarTypeID, CarSlotID))
			{
				if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	case CARSLOTID_FRONT_WHEEL: // SPINNER
	case CARSLOTID_REAR_WHEEL:
		FirstCandidate = true;
		while (TheCarPart)
		{
			if (((CarPart*)TheCarPart)->PartID == CarPartID && IsRimAvailable(CarTypeID, TheCarPart, CT_bStringHash("SPINNER"))
				&& IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate))
			{
				if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	default:
		FirstCandidate = true;

		while (TheCarPart)
		{
			if (IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate)
				&& PartLink_IsPartListed(TheCarPart, CarTypeID, CarSlotID))
			{
				if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
			}
			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	
	case CARSLOTID_NEON_ENGINE: // Hide LED neons from other categories as they aren't supposed to render tubes
	case CARSLOTID_NEON_TRUNK:
	case CARSLOTID_NEON_CABIN:
		FirstCandidate = true;
		while (TheCarPart)
		{
			if (((CarPart*)TheCarPart)->PartID == CarPartID && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("LED"), 0) == 0))
			{
				if (IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate)
					&& ((((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) != 22)
					&& PartLink_IsPartListed(TheCarPart, CarTypeID, CarSlotID))
				{
					if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
				}
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	}
	return PartsCount;
}

void __fastcall IceSelectionScreen_RefreshHeader(IceSelectionScreen* screen, void* EDX_Unused)
{
	// Installing a part can change what the links leave for the other categories while the menu is open
	IceSelectionThing* option = (IceSelectionThing*)screen->Options.pCurrentNode;
	if (option && *(int*)0x838998 == 0 && option->SlotID != CARSLOTID_CABIN_NEON_FRAME // Neon has its own check
		&& PartLink_EnabledForRide((DWORD*)gTheRideInfo))
		option->Locked = IceCategoryIsLocked(option->SlotID);

	IceSelectionScreen_RefreshHeader_Game(screen);
}

void __fastcall IceSelectionScreen_Setup(IceSelectionScreen* screen, void* EDX_Unused)
{
	// Read Part Options for the car
	DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
	int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
	char const* IceSelectionScreenPackage = screen->PackageName;
	IceMainPackageName = IceSelectionScreenPackage;

	PartLink_Resolve((DWORD*)gTheRideInfo); // the installed car, not the preview

	FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CT_bStringHash("CUSTOMIZE_TITLE_INTERIORS_SHOP"));

	DWORD TrunkSlotIcons[12] = {
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot1,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot2,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot3,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot4,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot5,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot6,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot7,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot8,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot9,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot10,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot11,
		CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioSlot12
	};
	DWORD TrunkSlotNames[12] = {
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot1,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot2,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot3,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot4,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot5,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot6,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot7,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot8,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot9,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot10,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot11,
		CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioSlot12
	};

	switch (*(int*)0x838998)
	{
	case 0:
		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			DoFEPartAnim(0, 0, 1.0f);
			DoFEPartAnim(1, 0, 1.0f);
			DoFEPartAnim(2, 0, 1.0f);
			DoFEPartAnim(3, 0, 1.0f);
		}
		screen->uiHelpHash = CT_bStringHash("HELP_CARSPECIALTIES_SHOP_MAIN");

		if ((*(int*)0x83898C != 1) && (CarConfigs[CarTypeID].Specialties.CustomGauges))
			IceSelectionScreen_AddSelection(
				screen, 
				CARSLOTID_CUSTOM_HUD, 
				CarConfigs[CarTypeID].Icons.SpecialtiesCustomGauges,
				CarConfigs[CarTypeID].Names.SpecialtiesCustomGauges,
				-1, 
				"UI_CustomHUDOverlay.fng");

		if (IsSpecialtyOffered(SPEC_Neon, CarConfigs[CarTypeID].Specialties.Neon))
		{
			IceCategoryThing* option = (IceCategoryThing*)j__malloc(sizeof(IceCategoryThing));
			if (option)
			{
				IceCategoryThing_Create(
					option, 
					7, 
					CARSLOTID_CABIN_NEON_FRAME, 
					CarConfigs[CarTypeID].Icons.SpecialtiesNeon,
					CarConfigs[CarTypeID].Names.SpecialtiesNeon);
				option->Locked = IsNeonCompletelyLocked();
				option->field_23 = 1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}
		
		if (IsSpecialtyOffered(SPEC_WindowTint, CarConfigs[CarTypeID].Specialties.WindowTint))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_WINDOW_TINT, 
					CarConfigs[CarTypeID].Icons.SpecialtiesWindowTint,
					CarConfigs[CarTypeID].Names.SpecialtiesWindowTint,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}
		
		if (IsSpecialtyOffered(SPEC_HeadlightColor, CarConfigs[CarTypeID].Specialties.HeadlightColor))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_HEADLIGHT_BULB, 
					CarConfigs[CarTypeID].Icons.SpecialtiesHeadlightColor,
					CarConfigs[CarTypeID].Names.SpecialtiesHeadlightColor,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}
		
		if (IsSpecialtyOffered(SPEC_NosPurge, CarConfigs[CarTypeID].Specialties.NosPurge))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(option,
					CARSLOTID_NOS_PURGE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesNosPurge,
					CarConfigs[CarTypeID].Names.SpecialtiesNosPurge,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_ExhaustFlame, CarConfigs[CarTypeID].Specialties.ExhaustFlame))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(option,
					CARSLOTID_UL_EXHAUST_FLAME,
					CarConfigs[CarTypeID].Icons.SpecialtiesExhaustFlame,
					CarConfigs[CarTypeID].Names.SpecialtiesExhaustFlame,
					0,
					0,
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_TireSmoke, CarConfigs[CarTypeID].Specialties.TireSmoke))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(option,
					CARSLOTID_UL_TIRE_SMOKE,
					CarConfigs[CarTypeID].Icons.SpecialtiesTireSmoke,
					CarConfigs[CarTypeID].Names.SpecialtiesTireSmoke,
					0,
					0,
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_Hydraulics, CarConfigs[CarTypeID].Specialties.Hydrualics))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option,
					CARSLOTID_HYDRAULICS, 
					CarConfigs[CarTypeID].Icons.SpecialtiesHydraulics,
					CarConfigs[CarTypeID].Names.SpecialtiesHydraulics,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}
		
		if (IsSpecialtyOffered(SPEC_TrunkAudio, CarConfigs[CarTypeID].Specialties.TrunkAudio))
		{
			IceCategoryTrunkThing* option = (IceCategoryTrunkThing*)j__malloc(sizeof(IceCategoryTrunkThing));
			if (option)
			{
				IceCategoryTrunkThing_Create(
					option,
					EDX_Unused,
					CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudio,
					CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_Spinners, CarConfigs[CarTypeID].Specialties.Spinners))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_FRONT_WHEEL, 
					CarConfigs[CarTypeID].Icons.SpecialtiesSpinners,
					CarConfigs[CarTypeID].Names.SpecialtiesSpinners,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_SplitHoods, CarConfigs[CarTypeID].Specialties.SplitHoods))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_HOOD, 
					CarConfigs[CarTypeID].Icons.SpecialtiesSplitHoods,
					CarConfigs[CarTypeID].Names.SpecialtiesSplitHoods,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = 0;
				IconScrollerMenu_AddOption(screen, option);
			}
		}
		
		if (IsSpecialtyOffered(SPEC_Doors, CarConfigs[CarTypeID].Specialties.Doors))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_DOOR_STYLE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesDoors,
					CarConfigs[CarTypeID].Names.SpecialtiesDoors,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = 2;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		if (IsSpecialtyOffered(SPEC_LicensePlate, CarConfigs[CarTypeID].Specialties.LicensePlate))
		{
			IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
			if (option)
			{
				IceSelectionThing_Create(
					option, 
					CARSLOTID_LICENSE_PLATE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesLicensePlate,
					CarConfigs[CarTypeID].Names.SpecialtiesLicensePlate,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				option->AnimLocation = -1;
				IconScrollerMenu_AddOption(screen, option);
			}
		}

		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		break;

	case 2:
	{
		FEngSetVisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetVisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);

		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			//FEDoCarPartAnimNow(1, 1, 1.0f);
			GetAndDoFEPartAnim(CARSLOTID_TRUNK_AUDIO, 1, 1.0f);
		}
		screen->field_168 = 1;
		screen->uiHelpHash = bStringHash("HELP_CARSPECIALTIES_SHOP_TRUNKLAYOUT_SELECT");

		IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
		if (option)
		{
			IceSelectionThing_Create(
				option, 
				CARSLOTID_TRUNK_AUDIO, 
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioLayout,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioLayout,
				0, 
				1, 
				*(char const**)gIceSideBarOverlayName);
			option->AnimLocation = -1;
			IconScrollerMenu_AddOption(screen, option);
			IceSelectionScreen_StartBrowsingParts(screen, EDX_Unused);
		}
		break;
	}

	case 3:
	{
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);

		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			//FEDoCarPartAnimNow(1, 1, 1.0f);
			GetAndDoFEPartAnim(CARSLOTID_TRUNK_AUDIO, 1, 1.0f);
		}
		screen->field_168 = 1;
		screen->uiHelpHash = bStringHash("HELP_CARSPECIALTIES_SHOP_TRUNKLAYOUT_OR_COMPONENTS_SELECT");

		IceCategoryThing* option = (IceCategoryThing*)j__malloc(sizeof(IceCategoryThing));
		if (option)
		{
			IceCategoryThing_Create(
				option, 
				4, 
				CARSLOTID_TRUNK_AUDIO_COMP_0, 
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioComponents,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioComponents);
			IconScrollerMenu_AddOption(screen, option);
		}

		IceSelectionThing* layout = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
		if (layout)
		{
			IceSelectionThing_Create(
				layout, 
				CARSLOTID_TRUNK_AUDIO,
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioLayout,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioLayout,
				0, 
				1, 
				*(char const**)gIceSideBarOverlayName);
			layout->AnimLocation = -1;
			IconScrollerMenu_AddOption(screen, layout);
		}
		else
		{
			IconScrollerMenu_AddOption(screen, nullptr);
		}
		break;
	}

	case 4:
	case 5:
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);

		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			//FEDoCarPartAnimNow(1, 1, 1.0f);
			GetAndDoFEPartAnim(CARSLOTID_TRUNK_AUDIO, 1, 1.0f);
		}
		screen->field_168 = 1;
		screen->uiHelpHash = bStringHash("HELP_CARSPECIALTIES_SHOP_AUDIOCOMPONENTS_SELECT");

		for (int i = CARSLOTID_TRUNK_AUDIO_COMP_0; i <= CARSLOTID_TRUNK_AUDIO_COMP_11; ++i)
		{
			if (RideInfo_TrunkAudioSlotAvailable((RideInfo*)gTheRideInfo, 0, i))
			{
				IceSelectionThing* option = (IceSelectionThing*)j__malloc(sizeof(IceSelectionThing));
				if (option)
				{
					IceSelectionThing_Create(
						option, 
						i, 
						TrunkSlotIcons[i - CARSLOTID_TRUNK_AUDIO_COMP_0],
						TrunkSlotNames[i - CARSLOTID_TRUNK_AUDIO_COMP_0],
						0, 
						1, 
						*(char const**)gIceSideBarOverlayName);
					option->AnimLocation = -1;
					IconScrollerMenu_AddOption(screen, option);
				}
				else
				{
					IconScrollerMenu_AddOption(screen, nullptr);
				}
			}
		}
		break;

	default:
		break;
	}

	DWORD LastButton = FEngGetLastButton(IceSelectionScreenPackage);
	if (*(int*)0x838998 == 0 && IceMainLastButtonSaved) // back from Trunk Audio
	{
		LastButton = IceMainLastButton;
		FEngSetLastButton(IceSelectionScreenPackage, LastButton);
		IceMainLastButtonSaved = false;
	}
	IconPanel_SetInitialPos(&screen->Options, LastButton);
	IceSelectionScreen_SetExtraFunctionTextVisibility(screen, 0);
}