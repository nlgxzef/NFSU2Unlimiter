#include "stdio.h"
#include "InGameFunctions.h"
#include "GarageFilter.h"

DWORD GetCarTypeNameHashFromFECarConfig()
{
	DWORD* FECarConfig = (DWORD*)*(DWORD*)_FECarConfigRef;
	return (DWORD)(*(int(__thiscall**)(DWORD*))(*(DWORD*)FECarConfig + 8))(FECarConfig);
}

void __fastcall IceSelectionScreen_DoSpecialScroll(DWORD* IceSelectionScreen, void* EDX_Unused, DWORD* CategoryNode, bool on)
{
	IceSelectionScreen_DoSpecialScroll_Game(IceSelectionScreen, CategoryNode, on);

	if (CategoryNode)
	{
		GetAndDoFEPartAnim(CategoryNode[18], on, 1.0f);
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

void __fastcall IceSelectionScreen_StartBrowsingParts(DWORD* IceSelectionScreen, void* EDX_Unused)
{
	IceHelpBarButton1Text = 0;
	IceSpecialEffectLooping = false;

	IceSelectionScreen_StartBrowsingParts_Game(IceSelectionScreen);

	DWORD* CategoryNode = (DWORD*)IceSelectionScreen[22];
	if (!CategoryNode) return;

	DWORD Text = 0;
	switch (CategoryNode[18])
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
	IceSelectionScreen_SetExtraFunctionTextVisibility(IceSelectionScreen, 1);
	FEngSetLanguageHash((char const*)IceSelectionScreen[1], 0xA936C3A2, Text);
	sub_54E6E0(*(DWORD**)0x8384D8, ICE_HELPBAR_BUTTON1_MASK, "UI_ICEMAIN.fng");
}

void __fastcall IceSelectionScreen_StopBrowsingParts(DWORD* IceSelectionScreen, void* EDX_Unused)
{
	IceHelpBarButton1Text = 0;
	IceSpecialEffectLooping = false;
	IceSelectionScreen_StopBrowsingParts_Game(IceSelectionScreen);
}

int GetIcePartsList(int CarSlotID, DWORD* PartsBList, unsigned int Unk)
{
	DWORD* NewBNode; // eax MAPDST
	DWORD* BTail; // ecx MAPDST
	int PartsCount = 0; // eax MAPDST
	bool FirstCandidate = true;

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
			if (*((char*)TheCarPart + 4) == CarPartID && (*((BYTE*)TheCarPart + 5) & 0x1F) == 5
				&& IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate))
			{
				NewBNode = (DWORD*)j__malloc(0x10u);
				if (NewBNode)
				{
					NewBNode[2] = (DWORD)TheCarPart;
					NewBNode[3] = 0;

					BTail = (DWORD*)PartsBList[1];
					*BTail = (DWORD)NewBNode;
					PartsBList[1] = (DWORD)NewBNode;
					NewBNode[1] = (DWORD)BTail;
					*NewBNode = (DWORD)PartsBList;

					++PartsCount;
				}
				else
				{
					NewBNode = 0;
				}
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	case CARSLOTID_FRONT_WHEEL: // SPINNER
	case CARSLOTID_REAR_WHEEL:
		FirstCandidate = true;
		while (TheCarPart)
		{
			if (*((char*)TheCarPart + 4) == CarPartID && IsRimAvailable(CarTypeID, TheCarPart, CT_bStringHash("SPINNER"))
				&& IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate))
			{
				NewBNode = (DWORD*)j__malloc(0x10u);
				if (NewBNode)
				{
					NewBNode[2] = (DWORD)TheCarPart;
					NewBNode[3] = 0;

					BTail = (DWORD*)PartsBList[1];
					*BTail = (DWORD)NewBNode;
					PartsBList[1] = (DWORD)NewBNode;
					NewBNode[1] = (DWORD)BTail;
					*NewBNode = (DWORD)PartsBList;

					++PartsCount;
				}
				else
				{
					NewBNode = 0;
				}
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	default:
		while (TheCarPart)
		{
			FirstCandidate = true;
			if (IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate))
			{
				NewBNode = (DWORD*)j__malloc(0x10u);
				if (NewBNode)
				{
					NewBNode[2] = (DWORD)TheCarPart;
					NewBNode[3] = 0;

					BTail = (DWORD*)PartsBList[1];
					*BTail = (DWORD)NewBNode;
					PartsBList[1] = (DWORD)NewBNode;
					NewBNode[1] = (DWORD)BTail;
					*NewBNode = (DWORD)PartsBList;

					++PartsCount;
				}
				else
				{
					NewBNode = 0;
				}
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
			if (*((char*)TheCarPart + 4) == CarPartID && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("LED"), 0) == 0))
			{
				if (IsIcePartOffered(CarSlotID, TheCarPart, FirstCandidate)
					&& ((*((BYTE*)TheCarPart + 5) & 0x1F) != 22))
				{
					NewBNode = (DWORD*)j__malloc(0x10u);
					if (NewBNode)
					{
						NewBNode[2] = (DWORD)TheCarPart;
						NewBNode[3] = 0;

						BTail = (DWORD*)PartsBList[1];
						*BTail = (DWORD)NewBNode;
						PartsBList[1] = (DWORD)NewBNode;
						NewBNode[1] = (DWORD)BTail;
						*NewBNode = (DWORD)PartsBList;

						++PartsCount;
					}
					else
					{
						NewBNode = 0;
					}
				}
			}

			TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
		}
		break;
	}
	return PartsCount;
}

void __fastcall IceSelectionScreen_RefreshHeader(DWORD* IceSelectionScreen, void* EDX_Unused)
{
	IceSelectionScreen_RefreshHeader_Game(IceSelectionScreen);
}

void __fastcall IceSelectionScreen_Setup(DWORD* IceSelectionScreen, void* EDX_Unused)
{
	// Read Part Options for the car
	DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
	int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
	DWORD* CategoryNode = (DWORD*)IceSelectionScreen[22];

	char const* IceSelectionScreenPackage = (char const*)IceSelectionScreen[1];
	IceMainPackageName = IceSelectionScreenPackage;
	DWORD* AMenuOption;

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
		IceSelectionScreen[10] = CT_bStringHash("HELP_CARSPECIALTIES_SHOP_MAIN");

		if ((*(int*)0x83898C != 1) && (CarConfigs[CarTypeID].Specialties.CustomGauges))
			IceSelectionScreen_AddSelection(
				IceSelectionScreen, 
				CARSLOTID_CUSTOM_HUD, 
				CarConfigs[CarTypeID].Icons.SpecialtiesCustomGauges,
				CarConfigs[CarTypeID].Names.SpecialtiesCustomGauges,
				-1, 
				"UI_CustomHUDOverlay.fng");

		if (IsSpecialtyOffered(SPEC_Neon, CarConfigs[CarTypeID].Specialties.Neon))
		{
			AMenuOption = (DWORD*)j__malloc(0x60);
			if (AMenuOption)
			{
				IceCategoryThing_Create(
					AMenuOption, 
					7, 
					CARSLOTID_CABIN_NEON_FRAME, 
					CarConfigs[CarTypeID].Icons.SpecialtiesNeon,
					CarConfigs[CarTypeID].Names.SpecialtiesNeon);
				*((BYTE*)AMenuOption + 34) = IsNeonCompletelyLocked();
				*((BYTE*)AMenuOption + 35) = 1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}
		
		if (IsSpecialtyOffered(SPEC_WindowTint, CarConfigs[CarTypeID].Specialties.WindowTint))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_WINDOW_TINT, 
					CarConfigs[CarTypeID].Icons.SpecialtiesWindowTint,
					CarConfigs[CarTypeID].Names.SpecialtiesWindowTint,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}
		
		if (IsSpecialtyOffered(SPEC_HeadlightColor, CarConfigs[CarTypeID].Specialties.HeadlightColor))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_HEADLIGHT_BULB, 
					CarConfigs[CarTypeID].Icons.SpecialtiesHeadlightColor,
					CarConfigs[CarTypeID].Names.SpecialtiesHeadlightColor,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}
		
		if (IsSpecialtyOffered(SPEC_NosPurge, CarConfigs[CarTypeID].Specialties.NosPurge))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(AMenuOption,
					CARSLOTID_NOS_PURGE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesNosPurge,
					CarConfigs[CarTypeID].Names.SpecialtiesNosPurge,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_ExhaustFlame, CarConfigs[CarTypeID].Specialties.ExhaustFlame))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(AMenuOption,
					CARSLOTID_UL_EXHAUST_FLAME,
					CarConfigs[CarTypeID].Icons.SpecialtiesExhaustFlame,
					CarConfigs[CarTypeID].Names.SpecialtiesExhaustFlame,
					0,
					0,
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_TireSmoke, CarConfigs[CarTypeID].Specialties.TireSmoke))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(AMenuOption,
					CARSLOTID_UL_TIRE_SMOKE,
					CarConfigs[CarTypeID].Icons.SpecialtiesTireSmoke,
					CarConfigs[CarTypeID].Names.SpecialtiesTireSmoke,
					0,
					0,
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_Hydraulics, CarConfigs[CarTypeID].Specialties.Hydrualics))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption,
					CARSLOTID_HYDRAULICS, 
					CarConfigs[CarTypeID].Icons.SpecialtiesHydraulics,
					CarConfigs[CarTypeID].Names.SpecialtiesHydraulics,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}
		
		if (IsSpecialtyOffered(SPEC_TrunkAudio, CarConfigs[CarTypeID].Specialties.TrunkAudio))
		{
			AMenuOption = (DWORD*)j__malloc(0x60);
			if (AMenuOption)
			{
				IceCategoryTrunkThing_Create(
					AMenuOption,
					EDX_Unused,
					CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudio,
					CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_Spinners, CarConfigs[CarTypeID].Specialties.Spinners))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_FRONT_WHEEL, 
					CarConfigs[CarTypeID].Icons.SpecialtiesSpinners,
					CarConfigs[CarTypeID].Names.SpecialtiesSpinners,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_SplitHoods, CarConfigs[CarTypeID].Specialties.SplitHoods))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_HOOD, 
					CarConfigs[CarTypeID].Icons.SpecialtiesSplitHoods,
					CarConfigs[CarTypeID].Names.SpecialtiesSplitHoods,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = 0;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}
		
		if (IsSpecialtyOffered(SPEC_Doors, CarConfigs[CarTypeID].Specialties.Doors))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_DOOR_STYLE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesDoors,
					CarConfigs[CarTypeID].Names.SpecialtiesDoors,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = 2;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		if (IsSpecialtyOffered(SPEC_LicensePlate, CarConfigs[CarTypeID].Specialties.LicensePlate))
		{
			AMenuOption = (DWORD*)j__malloc(0x5C);
			if (AMenuOption)
			{
				IceSelectionThing_Create(
					AMenuOption, 
					CARSLOTID_LICENSE_PLATE, 
					CarConfigs[CarTypeID].Icons.SpecialtiesLicensePlate,
					CarConfigs[CarTypeID].Names.SpecialtiesLicensePlate,
					0, 
					1, 
					*(char const**)gIceSideBarOverlayName);
				AMenuOption[21] = -1;
				(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			}
			else AMenuOption = 0;
		}

		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		break;

	case 2:
		FEngSetVisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetVisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);

		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			//FEDoCarPartAnimNow(1, 1, 1.0f);
			GetAndDoFEPartAnim(CARSLOTID_TRUNK_AUDIO, 1, 1.0f);
		}
		*((BYTE*)IceSelectionScreen + 360) = 1;
		IceSelectionScreen[10] = bStringHash("HELP_CARSPECIALTIES_SHOP_TRUNKLAYOUT_SELECT");

		AMenuOption = (DWORD*)j__malloc(0x5C);
		if (AMenuOption)
		{
			IceSelectionThing_Create(
				AMenuOption, 
				CARSLOTID_TRUNK_AUDIO, 
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioLayout,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioLayout,
				0, 
				1, 
				*(char const**)gIceSideBarOverlayName);
			AMenuOption[21] = -1;
			(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
			IceSelectionScreen_StartBrowsingParts(IceSelectionScreen, EDX_Unused);
		}
		else AMenuOption = 0;
		break;

	case 3:
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("JOY_EVENT_INSTALL"));
		FEngSetInvisible_Pkg(IceSelectionScreenPackage, CT_bStringHash("INSTALL"));
		FEngSetLanguageHash(IceSelectionScreenPackage, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudio);

		if (IsCarPartsAnimLoadedForCar(GetCarTypeNameHashFromFECarConfig()))
		{
			//FEDoCarPartAnimNow(1, 1, 1.0f);
			GetAndDoFEPartAnim(CARSLOTID_TRUNK_AUDIO, 1, 1.0f);
		}
		*((BYTE*)IceSelectionScreen + 360) = 1;
		IceSelectionScreen[10] = bStringHash("HELP_CARSPECIALTIES_SHOP_TRUNKLAYOUT_OR_COMPONENTS_SELECT");

		AMenuOption = (DWORD*)j__malloc(0x60);
		if (AMenuOption)
		{
			IceCategoryThing_Create(
				AMenuOption, 
				4, 
				CARSLOTID_TRUNK_AUDIO_COMP_0, 
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioComponents,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioComponents);
			(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
		}
		else AMenuOption = 0;

		AMenuOption = (DWORD*)j__malloc(0x5C);
		if (AMenuOption)
		{
			IceSelectionThing_Create(
				AMenuOption, 
				CARSLOTID_TRUNK_AUDIO,
				CarConfigs[CarTypeID].Icons.SpecialtiesTrunkAudioLayout,
				CarConfigs[CarTypeID].Names.SpecialtiesTrunkAudioLayout,
				0, 
				1, 
				*(char const**)gIceSideBarOverlayName);
			AMenuOption[21] = -1;
			(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
		}
		else
		{
			(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, 0);
		}
		break;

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
		*((BYTE*)IceSelectionScreen + 360) = 1;
		IceSelectionScreen[10] = bStringHash("HELP_CARSPECIALTIES_SHOP_AUDIOCOMPONENTS_SELECT");

		for (int i = CARSLOTID_TRUNK_AUDIO_COMP_0; i <= CARSLOTID_TRUNK_AUDIO_COMP_11; ++i)
		{
			if (RideInfo_TrunkAudioSlotAvailable((RideInfo*)gTheRideInfo, 0, i))
			{
				AMenuOption = (DWORD*)j__malloc(0x5C);
				if (AMenuOption)
				{
					IceSelectionThing_Create(
						AMenuOption, 
						i, 
						TrunkSlotIcons[i - CARSLOTID_TRUNK_AUDIO_COMP_0],
						TrunkSlotNames[i - CARSLOTID_TRUNK_AUDIO_COMP_0],
						0, 
						1, 
						*(char const**)gIceSideBarOverlayName);
					AMenuOption[21] = -1;
					(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, AMenuOption);
				}
				else
				{
					(*(void(__thiscall**)(DWORD*, DWORD*))(*IceSelectionScreen + 24))(IceSelectionScreen, 0);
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
	(*(void(__thiscall**)(DWORD*, int))(IceSelectionScreen[19] + 32))(IceSelectionScreen + 19, LastButton);
	IceSelectionScreen_SetExtraFunctionTextVisibility(IceSelectionScreen, 0);
}