#pragma once

#define CRI_Loc_Extra 0x3C/4 // ModelOffset.pad, normally unused

static injector::hook_back<int(*)(DWORD, int, int)> hb_GetTextureInfo; // for TexWizard compatibililty, also used in CarRenderInfo.h
void TexturePainter_PaintTireTexture(DWORD*, DWORD); // TexturePainter.h

bool UseUnlimiterEmitter = 1;

#define NUM_LICENSE_PLATE_TEXTURES 12
#define LIGHT_TEXTURE_CACHE_SIZE 24
#define LIGHT_TEXTURE_CHECK_FRAMES 60

DWORD DefaultLicensePlateReplacementTextures[]
{
	CT_bStringHash("LICENSE_PLATE"),
	CT_bStringHash("LICENSE_PLATE_FRAME"),
	CT_bStringHash("LICENSE_PLATE_STICKERS"),
	CT_bStringHash("LICENSE_PLATE_DIGIT1"),
	CT_bStringHash("LICENSE_PLATE_DIGIT2"),
	CT_bStringHash("LICENSE_PLATE_DIGIT3"),
	CT_bStringHash("LICENSE_PLATE_DIGIT4"),
	CT_bStringHash("LICENSE_PLATE_DIGIT5"),
	CT_bStringHash("LICENSE_PLATE_DIGIT6"),
	CT_bStringHash("LICENSE_PLATE_DIGIT7"),
	CT_bStringHash("LICENSE_PLATE_DIGIT8"),
	CT_bStringHash("LICENSE_PLATE_DIGIT9"),
};

struct CarRenderInfoExtra
{
	DWORD /*CarRenderInfo*/* pCarRenderInfo;
	RideInfo* pRideInfo;
	Car* pCar;

	bMatrix4 ExhaustFlameColorMatrix;
	bMatrix4 TireSmokeColorMatrix;
	bTList<AcidEmitter> TireSmokeEmitters[NUM_TERRAIN_TYPES];
	bTList<AcidEmitter> TireSpewEmitters[NUM_TERRAIN_TYPES];

	int OnLights = 0;
	int BrokenLights = 0;
	
	bool CarbonSlot[CARSLOTID_MODEL_NUM] = {};

	float TimeBaseStart = 0.0f;

	DWORD /*TextureInfo*/* pTireTextureInfo = nullptr;

	// Headlight colours (0x00BBGGRR) for the left, right and centre headlights, set in CarRenderInfo_CreateCarLightFlares
	DWORD HeadlightColour[3] = {};
	// Brakelight colours (0x00BBGGRR) for the left and right brakelights, for the car's rear dynamic light
	DWORD BrakelightColour[2] = {};

	// Cop light groups (0 red, 1 blue, 2 white, 3 orange) as extra dynamic lights in the car's light pack, set up in CarRenderInfo_CreateCarLightFlares
	DWORD CopLightColour[4] = {}; // first flare's tint of that group (0x00BBGGRR), 0 if the car has no flare of that group
	int CopLightPhase[4] = {}; // coplightflicker2 colour index of that first flare
	BYTE CopLights[4][0x68] = {}; // eDynamicLight entries (list node + light data), linked while the car's lights are set up
	bool CopLightsLinked = false;

	// Light state textures (CarRenderInfo_UpdateLightStateTextures): which ones are loaded, looked up again every LIGHT_TEXTURE_CHECK_FRAMES frames
	DWORD LightTextureHashes[LIGHT_TEXTURE_CACHE_SIZE] = {};
	bool LightTextureLoaded[LIGHT_TEXTURE_CACHE_SIZE] = {};
	int NumLightTextures = 0;
	unsigned int LightTextureCheckFrame = 0;

	bool IsLightTextureLoaded(DWORD hash)
	{
		unsigned int Frame = *(unsigned int*)_eFrameCounter;
		if (Frame - LightTextureCheckFrame >= LIGHT_TEXTURE_CHECK_FRAMES)
		{
			NumLightTextures = 0;
			LightTextureCheckFrame = Frame;
		}

		for (int i = 0; i < NumLightTextures; i++)
			if (LightTextureHashes[i] == hash) return LightTextureLoaded[i];

		bool Loaded = GetTextureInfo(hash, 0, 0) != nullptr;
		if (NumLightTextures < LIGHT_TEXTURE_CACHE_SIZE)
		{
			LightTextureHashes[NumLightTextures] = hash;
			LightTextureLoaded[NumLightTextures] = Loaded;
			NumLightTextures++;
		}
		return Loaded;
	}

	ReplacementTextureEntry LicensePlateReplacementTextureTable[NUM_LICENSE_PLATE_TEXTURES];

	CarRenderInfoExtra(DWORD* render_info, RideInfo* ride, DWORD *car)
	{
		pCarRenderInfo = render_info;
		pRideInfo = ride;
		pCar = (Car*)car;

		for (int i = 0; i < NUM_TERRAIN_TYPES; i++)
		{
			TireSmokeEmitters[i].InitList();
			TireSpewEmitters[i].InitList();
		}
	}

	~CarRenderInfoExtra()
	{
		for (int i = 0; i < NUM_TERRAIN_TYPES; i++)
		{
			sub_4367C0(&TireSmokeEmitters[i]); // empty list
			sub_4367C0(&TireSpewEmitters[i]); // empty list
		}
	}

	void ApplyExhaustFlameColor()
	{
		if (DisableExhaustFlameAndTireSmoke) return;

		DWORD* Part = RideInfo_GetPart(pRideInfo, CARSLOTID_UL_EXHAUST_FLAME);
		bTList<AcidEmitter>* EmitterList_CARFX_NITRO = (bTList<AcidEmitter>*)(pCarRenderInfo + (0x4A8 / 4));
		float hue, lum, sat;

		if (Part && ((CarPart*)Part)->PartNameHash != CT_bStringHash("VINYL_L1_COLOR01")) // First color is unused as it's 5, 5, 5 and barely visible.
		{
			int r = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("RED"), 0);
			int g = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("GREEN"), 0);
			int b = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("BLUE"), 0);
			ConvertRGBtoHSL((float)r, (float)g, (float)b, &hue, &sat, &lum);

			// CARFX_NITRO
			aFxGetEmitters(EmitterList_CARFX_NITRO, UseUnlimiterEmitter ? CT_bStringHash("CARFX_NITRO_UL") : CT_bStringHash("CARFX_NITRO"));
			afxShiftEmitterColours(EmitterList_CARFX_NITRO, &ExhaustFlameColorMatrix, hue, sat, lum);

			ExhaustFlameColorMatrix.v3.x = (float)r;
			ExhaustFlameColorMatrix.v3.y = (float)g;
			ExhaustFlameColorMatrix.v3.z = (float)b;
		}
	}

	void ApplyTireSmokeColor()
	{
		if (DisableExhaustFlameAndTireSmoke) return;

		DWORD* Part = RideInfo_GetPart(pRideInfo, CARSLOTID_UL_TIRE_SMOKE);
		bTList<AcidEmitter>* EmitterList_CARFX_SKID_SMOKE = (bTList<AcidEmitter>*)(pCarRenderInfo + (0x470 / 4));
		float hue, lum, sat;

		TerrainTypeInfo* tti = TerrainTypeInfoTable;
		// Find a way to send them with CarRenderInfo_TriggerEffect instead of TerrainEffectEmitters

		if (Part && ((CarPart*)Part)->PartNameHash != CT_bStringHash("VINYL_L1_COLOR01")) // First color is unused as it's 5, 5, 5 and barely visible.
		{
			int r = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("RED"), 0);
			int g = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("GREEN"), 0);
			int b = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("BLUE"), 0);
			ConvertRGBtoHSL((float)r, (float)g, (float)b, &hue, &sat, &lum);

			char const* em;
			// Collect emitter data for all terrain types
			for (int i = 0; i < NUM_TERRAIN_TYPES; i++)
			{
				// SKID_SMOKE
				em = tti->SkidSmokeEmitterGroup;

				if (em && *em)
				{
					aFxGetEmitters(&TireSmokeEmitters[i], bStringHash(em));
					afxShiftEmitterColours(&TireSmokeEmitters[i], &TireSmokeColorMatrix, hue, sat, lum);
				}

				// TIRE_SPEW
				em = tti->TireSpewEmitterGroup;

				if (em && *em)
				{
					aFxGetEmitters(&TireSpewEmitters[i], bStringHash(em));
					afxShiftEmitterColours(&TireSpewEmitters[i], &TireSmokeColorMatrix, hue, sat, lum);
				}

				tti++; // get next terrain
			}

			TireSmokeColorMatrix.v3.x = (float)r;
			TireSmokeColorMatrix.v3.y = (float)g;
			TireSmokeColorMatrix.v3.z = (float)b;
		}
	}

	void GetTireTextureInfo()
	{
		if (DisableTextureReplacement || DisableMaterialBasedReplacement) return;

		DWORD* Part = RideInfo_GetPart(pRideInfo, CARSLOTID_UL_TIRE_TEXTURE);
		if (Part)
		{
			DWORD TireTextureHash = CarPart_GetTextureName(Part);
			if (TireTextureHash) pTireTextureInfo = (DWORD*)hb_GetTextureInfo.fun(TireTextureHash, 0, 0);

			TexturePainter_PaintTireTexture((DWORD*)pRideInfo, TireTextureHash);
		}
	}

	void InitLicensePlateReplacementTextureTable()
	{
		DWORD PlateTextureHash = 0;
		DWORD PlateFrameTextureHash = 0;
		DWORD PlateStickersTextureHash = 0;

		// Get plate part first
		DWORD* Part = RideInfo_GetPart(pRideInfo, CARSLOTID_LICENSE_PLATE);
		if (Part)
		{
			PlateTextureHash = CarPart_GetTextureName(Part);
			PlateFrameTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_FRAME"), 0);
			PlateStickersTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_STICKERS"), 0);
		}
		
		// Initialize with empty table
		for (int i = 0; i < NUM_LICENSE_PLATE_TEXTURES; i++)
		{
			LicensePlateReplacementTextureTable[i].hOldNameHash = DefaultLicensePlateReplacementTextures[i];
			LicensePlateReplacementTextureTable[i].hNewNameHash = CT_bStringHash("DEFAULTALPHA");
			LicensePlateReplacementTextureTable[i].pTextureInfo = (DWORD*)0xFFFFFFFF;
			LicensePlateReplacementTextureTable[i].ppReplacedTextureInfo = 0;
		}

		// Set up background, frame and stickers
		LicensePlateReplacementTextureTable[0].hNewNameHash =
			PlateTextureHash ? PlateTextureHash : DefaultLicensePlateReplacementTextures[0];
		LicensePlateReplacementTextureTable[1].hNewNameHash =
			PlateFrameTextureHash ? PlateFrameTextureHash : DefaultLicensePlateReplacementTextures[1];
		LicensePlateReplacementTextureTable[2].hNewNameHash =
			PlateStickersTextureHash ? PlateStickersTextureHash : DefaultLicensePlateReplacementTextures[2];

		// Attach this table to the license plate model
		for (int i = 0; i < 8; i++)
		{
			eModel* LPModel = (eModel*)(pCarRenderInfo[0x17A8 / 4 + CARSLOTID_LICENSE_PLATE * 8 + i]);
			if (LPModel)
			{
				LPModel->pReplacementTextureTable = (DWORD*)LicensePlateReplacementTextureTable;
				LPModel->NumReplacementTextures = NUM_LICENSE_PLATE_TEXTURES;
			}
		}
	}

	char *RandomizeLicensePlate(int num)
	{
		static char buf[NUM_LICENSE_PLATE_TEXTURES - 2]; // 9 chars + \0, static so the caller gets a live buffer

		if (num > (int)sizeof(buf) - 1) num = sizeof(buf) - 1;
		if (num < 0) num = 0;

		for (int i = 0; i < num; i++)
		{
			char c = bRandom(26) + 'A';
			char n = bRandom(10) + '0';

			if (num == 7)
			{
				switch (i)
				{
				case 1:
				case 2:
				case 3:
					buf[i] = c;
					break;
				default:
					buf[i] = n;
					break;
				}
			}
			else
			{
				switch (i)
				{
				case 2:
				case 3:
				case 4:
					buf[i] = c;
					break;
				default:
					buf[i] = n;
					break;
				}
			}
		}

		buf[num] = 0;
		return buf;
	}

	void AssignLicensePlate()
	{
		int NumMorphTargets = 0;
		DWORD CharPrefix = 0;
		char buf[64];
		char texbuf[64];
		
		DWORD* Part = RideInfo_GetPart(pRideInfo, CARSLOTID_LICENSE_PLATE);
		if (Part)
		{
			NumMorphTargets = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("MORPHTARGET_NUM"), 0);
			CharPrefix = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_CHAR_PREFIX"), CT_bStringHash("LP_CHAR"));
		}

		if (!NumMorphTargets) return; // Not required to assign, the plate is not customizable

		int r = NumMorphTargets - 2;

		char* DriverName = nullptr;
		if (pCar)
		{
			if (pCar->pDriverInfo)
			{
				DriverName = pCar->pDriverInfo->DriverName;
			}
		}
		else if (*(int*)TheGameFlowManager == 3) // // TheGameFlowManager->mCurrentState, no Car in FE
		{
			DriverName = GetProfileName();
		}

		if (!DriverName || DriverName[0] == '\0')
		{
			DriverName = RandomizeLicensePlate(r);
		}

		strcpy(buf, DriverName); // Copy driver name so we don't accidentally modify the original string
		strupr(buf); // Convert to uppercase

		int len = strlen(buf);
		int i = 0;
		if (len < r) i = (r - len) / 2;

		for (int q = 0; q < NUM_LICENSE_PLATE_TEXTURES - 3; i++, q++)
		{
			if (!buf[q]) break;

			if ((buf[q] >= '0' && buf[q] <= '9')
				|| (buf[q] >= 'A' && buf[q] <= 'Z'))
			{
				sprintf(texbuf, "_%c", buf[q]);
			}
			else // If not a letter or number
			{
				buf[q] = '-'; // Replace with dash
				sprintf(texbuf, "_DASH");
			}

			LicensePlateReplacementTextureTable[i + 3].hNewNameHash = bStringHash2(texbuf, CharPrefix); // 3-11 = chars
		}
	}

	void Init()
	{
		ApplyExhaustFlameColor();
		ApplyTireSmokeColor();

		GetTireTextureInfo();

		InitLicensePlateReplacementTextureTable();
		AssignLicensePlate();
	}
 };