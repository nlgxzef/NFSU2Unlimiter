#include "stdio.h"
#include "InGameFunctions.h"

#include "CarRenderInfoExtra.h"
#include "RideInfoStruct.h"

struct Car;
struct RideInfo;
struct CarTypeInfo;

#pragma pack(push, 1)
struct NeonColour
{
	BYTE Colour[4];
	signed char ColourDiff[4];
	DWORD CurrentColour;
};

struct NeonMarkerList
{
	int NumMarkers; // 2 * number of START/END
	ePositionMarker* Markers[18]; // START_n, END_n pairs (e.g. "ENGINE_NEON_START_%d")
};

struct CarEmitterPositionList // bSList<CarEmitterPosition>
{
	void* Head;
	void* Tail;
};

struct CarPartInfo
{
	bVector3 Position;
	int NumCulledNotVisible;
	int NumCulledVisible;
	bool IsVisible;
	char _pad19[7];
};

struct CarPartCuller
{
	CarPartInfo CarPartInfoTable[11];
};

struct CarRenderInfo
{
	Car* pCar;                                                      // 0x0000
	RideInfo* pRideInfo;                                            // 0x0004
	CarTypeInfo* pCarTypeInfo;                                      // 0x0008 &CarTypeInfoArray[ride->Type]
	short LastCarPartChanged;                                       // 0x000C init -1
	char _pad00E[2];
	bVector3 AABBMin;                                               // 0x0010
	bVector3 AABBMax;                                               // 0x0020
	bVector3 PivotPosition;                                         // 0x0030 CarRenderInfoExtra* in .pad
	UsedCarTextureInfo mUsedTextureInfos;                           // 0x0040
	DWORD* ShadowTexture;                                           // 0x033C TextureInfo*, "%s_SHADOWFE" / "%s_SHADOWIG"
	DWORD* ShadowRampTexture;                                       // 0x0340 TextureInfo*
	DWORD* NeonTexture;                                             // 0x0344 TextureInfo*, "%s_NEON"
	DWORD* NeonBlurTexture;                                         // 0x0348 TextureInfo*, "NEONBLUR"
	BYTE UnderglowNeonColour[4];                                    // 0x034C NEON
	signed char UnderglowNeonColourDiff[4];                         // 0x0350
	DWORD UnderglowRoadColour;                                      // 0x0354
	DWORD UnderglowNeonCurrentColour;                               // 0x0358
	NeonColour EngineNeonColour;                                    // 0x035C NEON_ENGINE
	NeonColour CabinNeonColour;                                     // 0x0368 NEON_CABIN
	NeonColour TrunkNeonColour;                                     // 0x0374 NEON_TRUNK
	DWORD HeadlightBulbColour;                                      // 0x0380
	DWORD* LightMaterial_CarSkin;                                   // 0x0384 eLightMaterial*
	DWORD* LightMaterial_Carbon;                                    // 0x0388
	DWORD* LightMaterial_WindowTint;                                // 0x038C
	DWORD* LightMaterial_WheelRim;                                  // 0x0390
	DWORD* LightMaterial_Exhaust;                                   // 0x0394
	DWORD* LightMaterial_Caliper;                                   // 0x0398
	DWORD* LightMaterial_Audio;                                     // 0x039C
	DWORD* LightMaterial_Spoiler;                                   // 0x03A0
	DWORD* LightMaterial_Roof;                                      // 0x03A4
	DWORD* LightMaterial_Mirror;                                    // 0x03A8
	DWORD* LightMaterial_Spinner;                                   // 0x03AC
	int CarbonFrontBumper;                                          // 0x03B0
	int CarbonRearBumper;                                           // 0x03B4
	int CarbonBodyKit;                                              // 0x03B8
	int CarbonHood;                                                 // 0x03BC
	int CarbonDoors;                                                // 0x03C0
	int CarbonTrunk;                                                // 0x03C4
	int CarbonWideBody;                                             // 0x03C8
	char _unk3CC[0x14];                                             // 0x03CC
	bVector3 AmbientColour;                                         // 0x03E0
	bTList<eLightFlare> LightFlareList;                             // 0x03F0
	int CarFrame;                                                   // 0x03F8 bRandom(8)
	int mReplacementTexturesUpdated;                                // 0x03FC
	float WheelYRenderOffset[4][2];                                 // 0x0400 per wheel {normal, widebody}
	float WheelWidths[4];                                           // 0x0420
	float WheelBrakeMarkerY[2];                                     // 0x0430 front/rear
	float WheelSpinnerOffset[4][2];                                 // 0x0438
	CarEmitterPositionList EffectEmitterList[30];                   // 0x0458
	CarEmitterPositionList EmitterPositionList[30];                 // 0x0548
	ReplacementTextureEntry MasterReplacementTextureTable[73];      // 0x0638
	ReplacementTextureEntry CarbonReplacementTextureTable[73];      // 0x0AC8
	ReplacementTextureEntry KitCarbonReplacementTextureTable[73];   // 0x0F58
	ReplacementTextureEntry DecalReplacementTextureTable[7][8];     // 0x13E8
	ReplacementTextureEntry BrakeLeftReplacementTextureTable[2];    // 0x1768
	ReplacementTextureEntry BrakeRightReplacementTextureTable[2];   // 0x1788
	eModel* mCarPartModels[63][2][4];                               // 0x17A8 [CAR_SLOT_ID][piece][LOD]
	char CarLights[0x104];                                          // 0x1F88 eDynamicLightPack "CarLights"
	char _unk208C[0xF8];                                            // 0x208C
	ePositionMarker* TrunkAudioCompMarkers[12];                     // 0x2184
	eModel TrunkAudioModels[2][4];                                  // 0x21B4
	eModel TrunkAudioCompModels[12][2][4];                          // 0x2274
	eModel TrunkAudioEmptyModels[3][2];                             // 0x2B74
	ePositionMarker* SpoilerPositionMarker;                         // 0x2C04
	ePositionMarker* RoofScoopPositionMarker;                       // 0x2C08
	ePositionMarker* MirrorBodyLeftPositionMarker;                  // 0x2C0C
	ePositionMarker* MirrorBodyRightPositionMarker;                 // 0x2C10
	NeonMarkerList UnderglowNeonMarkers;                            // 0x2C14
	NeonMarkerList EngineNeonMarkers;                               // 0x2C60
	NeonMarkerList CabinNeonMarkers;                                // 0x2CAC
	NeonMarkerList TrunkNeonMarkers;                                // 0x2CF8
	CarRenderInfo* pAnimRenderInfo;                                 // 0x2D44 = this, CarAnimManager handle
	bool mHoodVertSplit;                                            // 0x2D48
	signed char NosBlowoffColourIndex[2];                           // 0x2D49
	char _pad2D4B[0x15];
	CarPartCuller TheCarPartCuller;                                 // 0x2D60
};
#pragma pack(pop)

static_assert(sizeof(eModel) == 0x18, "eModel size");
static_assert(sizeof(ReplacementTextureEntry) == 0x10, "ReplacementTextureEntry size");
static_assert(sizeof(UsedCarTextureInfo) == 0x2FC, "UsedCarTextureInfo size");
static_assert(sizeof(bVector3) == 0x10, "bVector3 size");
static_assert(offsetof(CarRenderInfo, mUsedTextureInfos) == 0x40, "CarRenderInfo::mUsedTextureInfos");
static_assert(offsetof(CarRenderInfo, NeonTexture) == 0x344, "CarRenderInfo::NeonTexture");
static_assert(offsetof(CarRenderInfo, UnderglowRoadColour) == 0x354, "CarRenderInfo::UnderglowRoadColour");
static_assert(offsetof(CarRenderInfo, CarbonDoors) == 0x3C0, "CarRenderInfo::CarbonDoors");
static_assert(offsetof(CarRenderInfo, AmbientColour) == 0x3E0, "CarRenderInfo::AmbientColour");
static_assert(offsetof(CarRenderInfo, LightFlareList) == 0x3F0, "CarRenderInfo::LightFlareList");
static_assert(offsetof(CarRenderInfo, WheelYRenderOffset) == 0x400, "CarRenderInfo::WheelYRenderOffset");
static_assert(offsetof(CarRenderInfo, MasterReplacementTextureTable) == 0x638, "CarRenderInfo::MasterReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, CarbonReplacementTextureTable) == 0xAC8, "CarRenderInfo::CarbonReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, KitCarbonReplacementTextureTable) == 0xF58, "CarRenderInfo::KitCarbonReplacementTextureTable");
static_assert(offsetof(CarRenderInfo, mCarPartModels) == 0x17A8, "CarRenderInfo::mCarPartModels");
static_assert(offsetof(CarRenderInfo, TrunkAudioCompMarkers) == 0x2184, "CarRenderInfo::TrunkAudioCompMarkers");
static_assert(offsetof(CarRenderInfo, TrunkAudioModels) == 0x21B4, "CarRenderInfo::TrunkAudioModels");
static_assert(offsetof(CarRenderInfo, UnderglowNeonMarkers) == 0x2C14, "CarRenderInfo::UnderglowNeonMarkers");
static_assert(offsetof(CarRenderInfo, pAnimRenderInfo) == 0x2D44, "CarRenderInfo::pAnimRenderInfo");
static_assert(CARSLOTID_NEON == 154, "neon slots sit at mPartsTable[154..157]");
static_assert(offsetof(CarTypeInfo, PhysicsInfo.BasePhysicsInfo.Wheels) == 0x120, "CarTypeInfo wheel infos");
static_assert(offsetof(WheelInfo, YRenderOffset) == 0x1C && offsetof(WheelInfo, WideBodyYRenderOffset) == 0x20 && offsetof(WheelInfo, Width) == 0x14 && offsetof(WheelInfo, WheelNumber) == 0x18, "WheelInfo layout");
static_assert(offsetof(CarRenderInfo, TheCarPartCuller) == 0x2D60, "CarRenderInfo::TheCarPartCuller");
static_assert(sizeof(CarRenderInfo) == 0x2EC0, "CarRenderInfo size");

inline CarRenderInfoExtra*& CarRenderInfo_ExtraSlot(CarRenderInfo* car_render_info)
{
	return *(CarRenderInfoExtra**)car_render_info->PivotPosition.pad; // CRI_Loc_Extra
}

// CarRenderInfo::Render

int LinkLicensePlateToTrunk(int CarTypeID)
{
	return CarConfigs[CarTypeID].RenderInfo.LinkLicensePlateToTrunk;
}

void __declspec(naked) CarRenderInfo_Render_LinkLicensePlateToTrunkCodeCave()
{
	_asm mov CarTypeID_Temp, eax;
	_asm pushad;

	if (LinkLicensePlateToTrunk(CarTypeID_Temp))
	{
		_asm popad;
		_asm push 0x625401;
		_asm retn;
	}
	else
	{
		_asm popad;
		_asm push 0x6259FE;
		_asm retn;
	}
}

int ShowTrunkUnderInFE(int CarTypeID)
{
	return CarConfigs[CarTypeID].RenderInfo.ShowTrunkUnderInFE;
}

int LinkRearWindowDecalToTrunk(int CarTypeID)
{
	return CarConfigs[CarTypeID].RenderInfo.LinkRearWindowDecalToTrunk;
}


int RemoveCentreBrakeWithCustomSpoiler(int CarTypeID)
{
	return CarConfigs[CarTypeID].RenderInfo.RemoveCentreBrakeWithCustomSpoiler;
}

void __declspec(naked) CarRenderInfo_RenderFlaresOnCar_RemoveCentreBrakeWithCustomSpoilerCodeCave()
{
	_asm mov CarTypeID_Temp, eax;
	_asm pushad;

	if (RemoveCentreBrakeWithCustomSpoiler(CarTypeID_Temp))
	{
		_asm popad;
		_asm add esp, 4
		_asm push 0x615823;
		_asm retn;
	}
	else
	{
		_asm popad;
		_asm add esp, 4
		_asm push 0x61582B;
		_asm retn;
	}
}

// ForceLODA ([Main] in the car's config): the car renders its LOD A parts (body and tires) at every distance.
// The caves replace the ForceCarLOD read in vanilla Render/RenderFast, after the LOD is picked from the car's
// on-screen size; the replaced read still runs afterwards, so a LOD forced through ForceCarLOD/ForceTireLOD wins.
bool ForceLODA(RideInfo* ride)
{
	return ride && CarConfigs[ride->Type].Main.ForceLODA;
}

// CarRenderInfo::Render @ 0x6211EC (mov ecx, ForceCarLOD): this at [esp+58h], body LOD in eax and [esp+6Ch], tire LOD at [esp+0F4h]
void __declspec(naked) CarRenderInfo_Render_ForceLODACodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr [esp + 0x20 + 0x58] // CarRenderInfo*
		push dword ptr [eax + 0x04]            // pRideInfo
		call ForceLODA
		add esp, 4
		test al, al
		popad                                  // flags survive popad
		jz Original
		xor eax, eax
		mov dword ptr [esp + 0x6C], eax
		mov dword ptr [esp + 0xF4], eax

	Original:
		mov ecx, dword ptr ds : [0x802728]     // ForceCarLOD
		push 0x6211F2
		retn
	}
}

// CarRenderInfo::RenderFast @ 0x616795 (mov eax, ForceCarLOD): this at [esp+68h], body LOD in ecx and [esp+0B8h], tire LOD in edx and [esp+32Ch]
void __declspec(naked) CarRenderInfo_RenderFast_ForceLODACodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr [esp + 0x20 + 0x68] // CarRenderInfo*
		push dword ptr [eax + 0x04]            // pRideInfo
		call ForceLODA
		add esp, 4
		test al, al
		popad
		jz Original
		xor ecx, ecx
		mov dword ptr [esp + 0xB8], ecx
		xor edx, edx
		mov dword ptr [esp + 0x32C], edx

	Original:
		mov eax, dword ptr ds : [0x802728]     // ForceCarLOD
		push 0x61679A
		retn
	}
}

int HasSunroof(int CarTypeID)
{
	return CarConfigs[CarTypeID].RenderInfo.HasSunroof;
}

void __declspec(naked) HasSunroofCodeCave()
{
	_asm mov CarTypeID_Temp, eax;
	_asm pushad;

	if (HasSunroof(CarTypeID_Temp))
	{
		_asm popad;
		_asm push 0x60C86A;
		_asm retn;
	}
	else
	{
		_asm popad;
		_asm push 0x60C870;
		_asm retn;
	}
}

void __declspec(naked) CarRenderInfo_Render_CabinNeonFixCodeCave1()
{
	_asm
	{
		jg origcode
		mov eax, [esi]CarRenderInfo.pRideInfo
		mov eax, [eax]RideInfo.mPartsTable[CARSLOTID_NEON_CABIN * 4]
		mov cl, [eax]CarPart.GroupNumber_UpgradeLevel
		shr cl, 05
		test cl, cl
		jng loc_622D2F

		origcode :
		push 0x6227CE
			retn

			loc_622D2F :
		push 0x622D2F
			retn
	}
}

void __declspec(naked) CarRenderInfo_Render_CabinNeonFixCodeCave2()
{
	_asm
	{
		movzx eax, byte ptr ds : [esi + 0x360 + 0xC]
		mov[esp + 0x5C], eax
		fild dword ptr ds : [esp + 0x5C]
		fmul st(0), st(1)
		call _ftol2
		movzx edx, byte ptr ds : [esi + 0x361 + 0xC]
		movzx ecx, byte ptr ds : [esi + 0x35C + 0xC]
		mov[esp + 0x5C], edx
		add eax, ecx
		mov[esp + 0xD8], eax
		fild dword ptr ds : [esp + 0x5C]
		fmul st(0), st(1)
		call _ftol2
		movzx edx, byte ptr ds : [esi + 0x362 + 0xC]
		movzx ecx, byte ptr ds : [esi + 0x35D + 0xC]
		mov[esp + 0x5C], edx
		add eax, ecx
		mov[esp + 0x190], eax
		fild dword ptr ds : [esp + 0x5C]
		fmul st(0), st(1)
		call _ftol2
		movzx edx, byte ptr ds : [esi + 0x363 + 0xC]
		movzx ecx, byte ptr ds : [esi + 0x35E + 0xC]
		mov[esp + 0x5C], edx
		add eax, ecx
		mov[esp + 0x1F0], eax
		fild dword ptr ds : [esp + 0x5C]
		fmul st(0), st(1)
		call _ftol2
		movzx ecx, byte ptr ds : [esi + 0x35F + 0xC]
		mov edx, [esp + 0xD4]
		add edx, eax
		mov eax, [esp + 0xD8]
		add ecx, edx
		test eax, eax
		jle p1
		cmp eax, 0xFE
		mov[esp + 0xC0], 0xFE
		jg p2
		p5 :
		mov[esp + 0xC0], eax
			p2 :
		mov eax, [esp + 0x190]
			test eax, eax
			jg p3
			xor eax, eax
			jmp p4
			p1 :
		xor eax, eax
			jmp p5
			p3 :
		cmp eax, 0xFE
			mov[esp + 0xD8], 0xFE
			jg p6
			p4 :
		mov[esp + 0xD8], eax
			p6 :
		mov eax, [esp + 0x1F0]
			test eax, eax
			jg p7
			xor eax, eax
			jmp p8
			p7 :
		cmp eax, 0xFE
			mov edx, 0xFE
			jg p9
			p8 :
		mov edx, eax
			p9 :
		test ecx, ecx
			jg p10
			xor ecx, ecx
			jmp p11
			p10 :
		cmp ecx, 0xFE
			mov eax, 0xFE
			jg p12
			p11 :
		mov eax, ecx
			p12 :
		mov ecx, [esp + 0xD8]
			shl eax, 8
			or eax, edx
			shl eax, 8
			or eax, ecx
			mov ecx, [esp + 0xC0]
			shl eax, 8
			or eax, ecx
			mov[esi + 0x364 + 0xC], eax

			originalcode :
		mov eax, [esp + 0xEC]

			push 0x622BE0
			retn
	}
}

// 0x6304C4
// The game's Render: biased local world matrices for the body and for the tires and brakes (see CarRenderInfo_Render_ApplyBodyKitStance)
bMatrix4* VanillaRenderBodyMatrix = nullptr;
bMatrix4* VanillaRenderWheelMatrix = nullptr;

void __declspec(naked) CarRenderInfo_Render_ShowEngineAttrCodeCave()
{
	_asm
	{
		cmp ebx, VanillaRenderWheelMatrix // the engine and the rest go back to the body matrix (body kit stance)
		jne ShowEngineAttr_BodyMatrix
		mov ebx, VanillaRenderBodyMatrix
	ShowEngineAttr_BodyMatrix:
		mov eax, [esp + 0x30C]
		mov esi, [esp + 0x58]
		//pushad
	}

	CarRenderInfo* car_render_info;
	RideInfo* ride;
	DWORD* partPtr;
	DWORD ShowEngine;

	_asm mov car_render_info, esi;
	_asm mov ShowEngine, eax;

	if (!ShowEngine)
	{
		if (car_render_info)
		{
			ride = car_render_info->pRideInfo; // RideInfo
			if (ride)
			{
				partPtr = (DWORD*)ride->mPartsTable[CARSLOTID_HOOD]; // HOOD
				if (partPtr)
				{
					ShowEngine = CarPart_GetAppliedAttributeUParam(partPtr, CT_bStringHash("SHOWENGINE"), 0);
				}

			}
		}
	}
	
	_asm
	{
		//popad
		mov eax, ShowEngine
		//mov dword ptr ds: [esp+0x30C], eax
		push 0x6304CB
		retn
	}
}

CarRenderInfoExtra* CarRenderInfo_GetExtra(CarRenderInfo* car_render_info)
{
	return CarRenderInfo_ExtraSlot(car_render_info);
}

int AnimLocationForExtraAttachment(int CarType, int CarSlotID, int orig)
{
	// LinkSpoiler 2: the spoiler stays where its marker puts it instead of following the trunk.
	if (CarSlotID == CARSLOTID_SPOILER && CarConfigs[CarType].RenderInfo.LinkSpoiler == 2)
		return -1;

	BodyShopSection& B = CarConfigs[CarType].BodyShop;

	bool ExtraEnabled[6] = {
		B.Attachment5, B.Attachment6, B.Attachment7,
		B.Attachment8, B.Attachment9, B.Attachment10,
	};

	for (int i = 0; i < 6; i++)
	{
		if (ExtraAttachmentSlots[i] == CarSlotID)
		{
			if (B.Attachments > 5 + i && ExtraEnabled[i])
				return -1;
			else
				return orig;
		}
	}

	return orig;
}

// 0x623458
void __declspec(naked) CarRenderInfo_Render_AnimLocationForExtraAttachmentCodeCave()
{
	CarRenderInfo* car_render_info;
	RideInfo* ride;
	int AnimLoc, CarSlotID_x2, esi_backup;

	_asm
	{
		movsx ecx, byte ptr ds : [eax + edx]
		mov AnimLoc, ecx
		mov CarSlotID_x2, eax
		mov esi_backup, esi
		mov esi, dword ptr ds: [esp + 0x58]
		mov car_render_info, esi
		mov PartAnim_RenderCarRenderInfo, esi // for the part's animation set (PartAnimations.h)
		mov PartAnim_RenderSlotPiece, eax
		pushad
	}

	if (car_render_info)
	{
		ride = car_render_info->pRideInfo; // RideInfo
		if (ride)
		{
			AnimLoc = AnimLocationForExtraAttachment(ride->Type, CarSlotID_x2 / 2, AnimLoc);
		}
	}

	_asm
	{
		popad
		mov esi, esi_backup
		mov ecx, AnimLoc
		mov eax, dword ptr ds : [esp + 0xC8]
		push 0x623463
		retn
	}
}

bool PartAnim_RenderPartHasLocation = false;

int __cdecl PartAnim_RenderPartAnimLocation(CarRenderInfo* car_render_info, int CarSlotID_x2, int Location)
{
	PartAnim_RenderPartHasLocation = false;
	if (!car_render_info || !car_render_info->pRideInfo) return Location;

	RideInfo* ride = car_render_info->pRideInfo;
	int PartLocation = PartAnim_GetPartAnimLocation((DWORD*)ride->mPartsTable[CarSlotID_x2 / 2], CarSlotID_x2 & 1);
	if (PartLocation == PARTANIM_LOCATION_UNKNOWN) return Location;

	PartAnim_RenderPartHasLocation = true;
	return PartLocation;
}

// 0x6234AE
void __declspec(naked) CarRenderInfo_Render_PartAnimLocationCodeCave()
{
	_asm
	{
		pushad
		push dword ptr[esp + 0x20 + 0xE0]   // location ([esp+0xE0], +0x20 for pushad)
		push dword ptr[esp + 0x24 + 0x1F0]  // slot * 2 + piece
		push dword ptr[esp + 0x28 + 0x58]   // CarRenderInfo
		call PartAnim_RenderPartAnimLocation
		add esp, 0xC
		mov dword ptr[esp + 0x20 + 0xE0], eax
		popad

		mov ecx, dword ptr[esp + 0x58]      // overwrote this
		mov eax, [ecx]CarRenderInfo.pAnimRenderInfo    // and this
		push 0x6234B8
		retn
	}
}

// 0x62355A, the pop-up headlight of HUMMER
void __declspec(naked) CarRenderInfo_Render_PartAnimPieceCodeCave()
{
	_asm
	{
		cmp byte ptr[PartAnim_RenderPartHasLocation], 0
		je KeepPiece
		mov eax, dword ptr[esp + 0xB8]      // the part's piece
		mov dword ptr[esp + 0xBC], eax      // the piece the animation uses

		KeepPiece :
		lea eax, [esp + 0x7A0]              // overwrote this
			push 0x623561
			retn
	}
}

// 0x6274CE
void __declspec(naked) CarRenderInfo_Render_RearSpinnerCodeCave()
{
	_asm
	{
		cmp dword ptr[edx + 0x1B58], ecx // front spinner model (ecx = 0), original instruction
		jne Done                         // ZF = 0: has spinners
		cmp dword ptr[edx + 0x1B78], ecx // rear spinner model; ZF = 1 only when neither exists

		Done :
		push 0x6274D4 // the flags are read by the jz at 0x6274F8
			retn
	}
}

#define CRI_Loc_Models 1514 // CarRenderInfo+17A8h: an eModel* for each slot * 2 + piece, 4 LODs each

ePositionMarker* CarRenderInfo_FindSlotMarker(CarRenderInfo* car_render_info, int CarSlotID, DWORD NameHash)
{
	eModel* Model = car_render_info->mCarPartModels[CarSlotID][0][0]; // first piece, LOD A
	if (!Model || !Model->Solid) return 0;
	return eSolid_GetPositionMarker((DWORD*)Model->Solid, NameHash);
}

ePositionMarker* __stdcall CarRenderInfo_GetBaseMarker(DWORD NameHash, DWORD* BaseSolid, CarRenderInfo* car_render_info)
{
	RideInfo* ride = car_render_info->pRideInfo;
	if (ride)
	{
		CarRenderInfoSection& R = CarConfigs[ride->Type].RenderInfo;
		int From = -1;

		if (NameHash == CT_bStringHash("SPOILER") && R.LinkSpoiler == 1) From = CARSLOTID_TRUNK;
		else if (NameHash == CT_bStringHash("ROOF_SCOOP")) From = CARSLOTID_ROOF;

		if (From >= 0)
		{
			ePositionMarker* Marker = CarRenderInfo_FindSlotMarker(car_render_info, From, NameHash);
			if (Marker) return Marker;
		}
	}

	return eSolid_GetPositionMarker(BaseSolid, NameHash);
}

// 0x635021 (SPOILER) and 0x635033 (ROOF_SCOOP)
void __declspec(naked) CarRenderInfo_UpdateCarParts_GetBaseMarkerCodeCave()
{
	_asm
	{
		push ebx                   // CarRenderInfo
		push ecx                   // the base's solid
		push dword ptr[esp + 0x0C] // the marker's hash
		call CarRenderInfo_GetBaseMarker
		retn 4                     // as eSolid::GetPositionMarker
	}
}

DWORD* __stdcall CarRenderInfo_GetCabinNeonModel(CarRenderInfo* car_render_info)
{
	RideInfo* ride = car_render_info->pRideInfo;

	if (ride
		&& CarRenderInfo_FindSlotMarker(car_render_info, CARSLOTID_ROOF, CT_bStringHash("CABIN_NEON_START_0")))
		return (DWORD*)car_render_info->mCarPartModels[CARSLOTID_ROOF][0][0];

	return (DWORD*)car_render_info->mCarPartModels[0][0][0]; // the base, as the game does
}

// 0x6359AC CarRenderInfo::UpdateCarParts: mov eax, [ebx+17A8h], the model the cabin neon markers
// are looked for in. ecx holds a count the code after this uses.
void __declspec(naked) CarRenderInfo_UpdateCarParts_GetCabinNeonModelCodeCave()
{
	_asm
	{
		push ecx
		push edx
		push ebx // CarRenderInfo
		call CarRenderInfo_GetCabinNeonModel
		pop edx
		pop ecx
		push 0x6359B2
		retn
	}
}

bTList<AcidEmitter>* CRI_TSE_tmp;
int CRI_TSE_LoadingFromExtra = 0;

// 0x615D0E
void __declspec(naked) CarRenderInfo_TriggerEffect_TireSmokeCodeCave()
{
	_asm
	{
		cmp eax, 5
		jg LoadAcidEmitterListFromCRI

		//cmp eax, 3 // Tire Smoke
		//jne LoadAcidEmitterListFromTerrain

		// Load from extra instead
		LoadFromExtra:
		mov ecx, CRI_TSE_LoadingFromExtra
		test ecx, ecx
		jz LoadAcidEmitterListFromTerrain
		mov edi, CRI_TSE_tmp
		jmp LoadAcidEmitterListFromCRI

		LoadAcidEmitterListFromTerrain:
			push 0x615D13
			retn

		LoadAcidEmitterListFromCRI:
			push 0x615D32
			retn
	}
}

bool CarRenderInfo_GetBodyKitStance(CarRenderInfo* car_render_info, bMatrix4* stance);
float CarRenderInfo_GetBodyKitAttribute(CarRenderInfo* car_render_info, DWORD hash);
void CarRenderInfo_ApplyBodyKitStance(CarRenderInfo* car_render_info, bMatrix4* body_world);

// The same for a car position and matrix kept apart: copies of both, moved by the body kit's stance
struct CarRenderInfo_BodyKitStance
{
	bVector3 position;
	bMatrix4 matrix;

	CarRenderInfo_BodyKitStance(CarRenderInfo* car_render_info, bVector3* car_position, bMatrix4* car_matrix)
	{
		position = *car_position;
		matrix = *car_matrix;
		matrix.v3 = bVector4(position.x, position.y, position.z, 1.0f);
		CarRenderInfo_ApplyBodyKitStance(car_render_info, &matrix);
		position.x = matrix.v3.x;
		position.y = matrix.v3.y;
		position.z = matrix.v3.z;
		matrix.v3 = car_matrix->v3;
	}
};

// Effects at the wheels or on the road, which don't move with the body
bool IsWheelCarEffect(int CarEffect)
{
	return (CarEffect >= CARFX_DRIVE_OVER && CarEffect <= CARFX_BOTTOM_OUT) || CarEffect == CARFX_BLOWN_TIRE || CarEffect == CARFX_DRIVE_ON_FLAT_TIRE;
}

void __fastcall CarRenderInfo_TriggerEffect(CarRenderInfo* car_render_info, void* EDX_Unused, int CarEffect, float power, unsigned __int16 terrain_type, int position, bVector3* bV3, bMatrix4* bM4, bVector3* bV3_2)
{
	CRI_TSE_LoadingFromExtra = 0;
	
	// Get tire smoke emitter
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra)
	{
		if (extra->pRideInfo)
		{
			DWORD* Part = RideInfo_GetPart(extra->pRideInfo, CARSLOTID_UL_TIRE_SMOKE);

			if ((CarEffect == CARFX_SKID_SMOKE || CarEffect == CARFX_TIRE_SPEW)
				&& Part && Part[0] != CT_bStringHash("VINYL_L1_COLOR01"))
			{
				switch (CarEffect)
				{
				case CARFX_SKID_SMOKE:
					CRI_TSE_tmp = &extra->TireSmokeEmitters[terrain_type];
					CRI_TSE_LoadingFromExtra = 1;
					break;
				case CARFX_TIRE_SPEW:
					CRI_TSE_tmp = &extra->TireSpewEmitters[terrain_type];
					CRI_TSE_LoadingFromExtra = 1;
					break;
				}
			}
		}
	}

	if (IsWheelCarEffect(CarEffect))
	{
		CarRenderInfo_TriggerEffect_Game((DWORD*)car_render_info, CarEffect, power, terrain_type, position, bV3, bM4, bV3_2);
		return;
	}

	// Nitrous, exhaust and damage effects follow the body
	CarRenderInfo_BodyKitStance stance(car_render_info, bV3, bM4);
	CarRenderInfo_TriggerEffect_Game((DWORD*)car_render_info, CarEffect, power, terrain_type, position, &stance.position, &stance.matrix, bV3_2);
}

// The part the body kit's wheel attributes are read from: the visible WIDE_BODY, or the BODY while no wide body is on
CarPart* RideInfo_GetBodyKitPart(RideInfo* ride)
{
	if (!ride) return nullptr;
	CarPart* WideBodyPart = ride->mPartsTable[CARSLOTID_WIDE_BODY];
	if (WideBodyPart && ride->mPartsEnabled[CARSLOTID_WIDE_BODY] == 1) return WideBodyPart;
	return ride->mPartsEnabled[CARSLOTID_BODY] == 1 ? ride->mPartsTable[CARSLOTID_BODY] : nullptr;
}

// FRONT_TIRE_OFFSET / REAR_TIRE_OFFSET of the visible body parts, added up: the WIDE_BODY's (or BODY's), the FENDER's (front) and QUARTER's (rear)
// and the attachments' (CARSLOTID_DAMAGE_FRONT + i), each only while its part is on. Used by rendering and physics.
void RideInfo_GetBodyTireOffsets(RideInfo* ride, float* FrontTireOffset, float* RearTireOffset)
{
	*FrontTireOffset = 0.0f;
	*RearTireOffset = 0.0f;
	if (!ride) return;

	DWORD FrontHash = CT_bStringHash("FRONT_TIRE_OFFSET");
	DWORD RearHash = CT_bStringHash("REAR_TIRE_OFFSET");

	CarPart* BodyKitPart = RideInfo_GetBodyKitPart(ride);
	if (BodyKitPart)
	{
		*FrontTireOffset += CarPart_GetAppliedAttributeFParam(BodyKitPart, nullptr, FrontHash, 0.0f);
		*RearTireOffset += CarPart_GetAppliedAttributeFParam(BodyKitPart, nullptr, RearHash, 0.0f);
	}

	CarPart* FenderPart = ride->mPartsTable[CARSLOTID_FENDER];
	if (FenderPart && (ride->mPartsEnabled[CARSLOTID_FENDER] == 1))
		*FrontTireOffset += CarPart_GetAppliedAttributeFParam(FenderPart, nullptr, FrontHash, 0.0f);

	CarPart* QuarterPart = ride->mPartsTable[CARSLOTID_QUARTER];
	if (QuarterPart && (ride->mPartsEnabled[CARSLOTID_QUARTER] == 1))
		*RearTireOffset += CarPart_GetAppliedAttributeFParam(QuarterPart, nullptr, RearHash, 0.0f);

	for (int i = 0; i < CARSLOTID_ATTACHMENT_MODEL_NUM; i++)
	{
		CarPart* AttachmentPart = ride->mPartsTable[CARSLOTID_DAMAGE_FRONT + i];
		if (!AttachmentPart || ride->mPartsEnabled[CARSLOTID_DAMAGE_FRONT + i] != 1) continue; // only visible attachments
		*FrontTireOffset += CarPart_GetAppliedAttributeFParam(AttachmentPart, nullptr, FrontHash, 0.0f);
		*RearTireOffset += CarPart_GetAppliedAttributeFParam(AttachmentPart, nullptr, RearHash, 0.0f);
	}
}

void __fastcall CarRenderInfo_UpdateWheelYRenderOffset(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	RideInfo* ride; // eax
	DWORD* FrontWheelPart; // ecx MAPDST
	DWORD* RearWheelPart; // eax
	DWORD* FenderPart;
	DWORD* QuarterPart;
	CarPart* BodyKitPart;
	int i; // edi
	int WheelID;
	float* WheelWidthOffsets; // ebp
	float* WheelOffsets; // ebx
	CarTypeInfo* car_type; // esi
	WheelInfo* CurrWheel; // esi
	int SpinnerOffsetHash; // eax
	float* SpinnerOffsetAttr; // eax
	float SpinnerOffset; // st7
	float FrontTireOffset;
	float RearTireOffset;
	float FrontTireWidth;
	float RearTireWidth;
	int UseCustomWidth; // eax
	float CurrWheelWidth; // st7
	int FrontWheelSomething; // [esp+Ch] [ebp-10h]
	int RearWheelSomething; // [esp+10h] [ebp-Ch]
	float WheelWidth; // [esp+18h] [ebp-4h]
	DWORD AttrVal;

	car_type = car_render_info->pCarTypeInfo;
	if (car_type)
	{
		ride = car_render_info->pRideInfo;
		if (ride)
		{
			FrontWheelPart = (DWORD*)ride->mPartsTable[CARSLOTID_FRONT_WHEEL]; // FRONT_WHEEL
			RearWheelPart = (DWORD*)ride->mPartsTable[CARSLOTID_REAR_WHEEL]; // REAR_WHEEL
			FenderPart = (DWORD*)ride->mPartsTable[CARSLOTID_FENDER]; // FENDER
			QuarterPart = (DWORD*)ride->mPartsTable[CARSLOTID_QUARTER]; // QUARTER
			BodyKitPart = RideInfo_GetBodyKitPart(ride); // WIDE_BODY or BODY
		}
		else
		{
			FrontWheelPart = 0;
			RearWheelPart = 0;
			FenderPart = 0;
			QuarterPart = 0;
			BodyKitPart = 0;
		}

		// Check our custom attributes for track width
		RideInfo_GetBodyTireOffsets(ride, &FrontTireOffset, &RearTireOffset);
		FrontTireWidth = -1.0f;
		RearTireWidth = -1.0f;

		WheelWidthOffsets = car_render_info->WheelWidths; // [4]
		WheelOffsets = &car_render_info->WheelYRenderOffset[0][0]; // [4][2] + [4] + [2] + [4]??

		if (BodyKitPart)
		{
			FrontTireWidth = CarPart_GetAppliedAttributeFParam(BodyKitPart, EDX_Unused, CT_bStringHash("FRONT_TIRE_WIDTH"), -1.0f);
			RearTireWidth = CarPart_GetAppliedAttributeFParam(BodyKitPart, EDX_Unused, CT_bStringHash("REAR_TIRE_WIDTH"), -1.0f);
		}

		if (FrontWheelPart)
			FrontWheelSomething = ((CarPart*)FrontWheelPart)->GroupNumber_UpgradeLevel >> 5;
		else
			FrontWheelSomething = 0;

		if (RearWheelPart)
			RearWheelSomething = ((CarPart*)RearWheelPart)->GroupNumber_UpgradeLevel >> 5;
		else
			RearWheelSomething = 0;

		WheelWidth = *(float*)_WheelStandardWidth;

		for (i = 0; i < 4; i++)
		{
			CurrWheel = &car_type->PhysicsInfo.BasePhysicsInfo.Wheels[i];

			WheelOffsets[0] = -CurrWheel->YRenderOffset;
			WheelOffsets[1] = -CurrWheel->WideBodyYRenderOffset;

			WheelID = CurrWheel->WheelNumber;
			switch (WheelID)
			{
			case 0: // Front Left
				WheelOffsets[0] -= FrontTireOffset;
				WheelOffsets[1] -= FrontTireOffset;
				break;
			case 1: // Front Right
				WheelOffsets[0] += FrontTireOffset;
				WheelOffsets[1] += FrontTireOffset;
				break;
			case 2: // Rear Right
				WheelOffsets[0] += RearTireOffset;
				WheelOffsets[1] += RearTireOffset;
				break;
			case 3: // Rear Left
				WheelOffsets[0] -= RearTireOffset;
				WheelOffsets[1] -= RearTireOffset;
				break;
			}

			// Spinner offset from the rim on this axle: rear wheels (WheelID 2, 3) use the rear rim when there is one
			DWORD* SpinnerWheelPart = (WheelID >= 2 && RearWheelPart) ? RearWheelPart : FrontWheelPart;
			if (SpinnerWheelPart)
			{
				AttrVal = CarPart_GetAppliedAttributeUParam(SpinnerWheelPart, CT_bStringHash("SPINNEROFFSET"), 0);
				SpinnerOffset = *(float*)&AttrVal;
				WheelOffsets[14] = SpinnerOffset;
				WheelOffsets[15] = SpinnerOffset;
			}

			UseCustomWidth = FrontWheelSomething;
			if (i >= 2)
				UseCustomWidth = RearWheelSomething;
			if (UseCustomWidth)
				CurrWheelWidth = CurrWheel->Width; // TireSkidWidth
			else
				CurrWheelWidth = WheelWidth;

			if (WheelID <= 1)
				WheelWidthOffsets[0] = FrontTireWidth != -1.0f ? FrontTireWidth : CurrWheelWidth;
			else
				WheelWidthOffsets[0] = RearTireWidth != -1.0f ? RearTireWidth : CurrWheelWidth;
			++WheelWidthOffsets;

			WheelOffsets += 2;
		}
	}
	else
	{
		memset(car_render_info->WheelYRenderOffset, 0, sizeof(car_render_info->WheelYRenderOffset));
	}

	// Brake position markers
	int MinLodLevel = 0; //CarRenderInfo[1418]; (MW)
	eModel* front_wheel_model = car_render_info->mCarPartModels[CARSLOTID_FRONT_WHEEL][0][MinLodLevel];
	eModel* rear_wheel_model = car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][0][MinLodLevel];
	ePositionMarker* front_position_marker = front_wheel_model ? eModel_GetPostionMarker((DWORD*)front_wheel_model, CT_bStringHash("MARKER_BRAKE")) : 0;
	ePositionMarker * rear_position_marker = rear_wheel_model ? eModel_GetPostionMarker((DWORD*)rear_wheel_model, CT_bStringHash("MARKER_BRAKE")) : 0;

	float* WheelBrakeMarkerY = car_render_info->WheelBrakeMarkerY;

	WheelBrakeMarkerY[0] = front_position_marker != nullptr ? front_position_marker->Matrix.v3.y : 0.0f; // 268
	WheelBrakeMarkerY[1] = rear_position_marker != nullptr ? rear_position_marker->Matrix.v3.y : 0.0f; // 269
}

DWORD GetNeonTextureInfo(DWORD name_hash, int return_default_texture_if_not_found, int include_unloaded_textures)
{
	// Required code is implemented in CarRenderInfo_UpdateCarReplacementTextures
	return hb_GetTextureInfo.fun(name_hash, return_default_texture_if_not_found, include_unloaded_textures);
}

void __fastcall CarRenderInfo_RenderNeon(CarRenderInfo* car_render_info, void* EDX_Unused, int eView, float* bV3, float* bM4)
{
	// The markers follow the body kit's stance
	CarRenderInfo_BodyKitStance stance(car_render_info, (bVector3*)bV3, (bMatrix4*)bM4);
	bV3 = (float*)&stance.position;
	bM4 = (float*)&stance.matrix;

	RideInfo* ride; // edi MAPDST
	CarAnimRenderInfo* AnimationThing; // eax MAPDST
	DWORD* HoodPart;
	DWORD* TrunkPart;
	DWORD ShowEngineThruHood;
	DWORD ShowAudioThruTrunk;
	int HoodLocationState; // eax
	int TrunkLocationState; // eax
	float a8; // [esp+0h] [ebp-28h]
	float a8a; // [esp+0h] [ebp-28h]
	bool IsHoodOpenOrAnimating; // [esp+20h] [ebp-8h]
	bool IsTrunkOpenOrAnimating; // [esp+24h] [ebp-4h]
	float AnimationTime; // [esp+34h] [ebp+Ch] MAPDST

	// In-Game Neon controller floats
	float flt_7A6734 = *(float*)0x7A6734;
	float flt_7A6738 = *(float*)0x7A6738;
	float flt_7A673C = *(float*)0x7A673C;
	float flt_7A6740 = *(float*)0x7A6740;
	float flt_7A65E8 = *(float*)0x7A65E8;
	float flt_7A65EC = *(float*)0x7A65EC;
	float flt_7A65F8 = *(float*)0x7A65F8;
	float flt_7A65FC = *(float*)0x7A65FC;

	ride = car_render_info->pRideInfo;
	if (ride)
	{
		AnimationThing = (CarAnimRenderInfo*)car_render_info->pAnimRenderInfo;
		if (AnimationThing)
		{
			HoodLocationState = CarAnimManager_GetLocationState(AnimationThing->pScene->AnimManagerHandle, 0);
			TrunkLocationState = CarAnimManager_GetLocationState(AnimationThing->pScene->AnimManagerHandle, 1);
		}
		else
		{
			HoodLocationState = 1;
			TrunkLocationState = 1;
		}
		IsHoodOpenOrAnimating = HoodLocationState != 1;
		IsTrunkOpenOrAnimating = TrunkLocationState != 1;

		// Underglow Neon
		if (ride->mPartsTable[CARSLOTID_NEON]) // NEON
		{
			bool LED = CarPart_GetAppliedAttributeUParam((DWORD*)ride->mPartsTable[CARSLOTID_NEON], CT_bStringHash("LED"), 0) != 0;
			
			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->UnderglowNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->UnderglowNeonMarkers.Markers,
				car_render_info->UnderglowNeonCurrentColour,
				flt_7A6734,
				1,
				LED ? .0f : 1.0f);
		}

		// Engine Neon
		if (ride->mPartsTable[CARSLOTID_NEON_ENGINE]) // NEON_ENGINE
		{
			AnimationTime = 0.0;
			if (IsHoodOpenOrAnimating)
				AnimationTime = CarAnimManager_GetAnimationTime(AnimationThing->pScene->AnimManagerHandle, 0, 0);

			// Show engine neon if our custom attribute is present
			HoodPart = (DWORD*)ride->mPartsTable[CARSLOTID_HOOD];
			if (HoodPart)
			{
				ShowEngineThruHood = CarPart_GetAppliedAttributeUParam(HoodPart, CT_bStringHash("SHOWENGINE"), 0);
				if (ShowEngineThruHood) AnimationTime = 1.0;
			}
			
			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->EngineNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->EngineNeonMarkers.Markers,
				car_render_info->EngineNeonColour.CurrentColour,
				flt_7A6738,
				0,
				AnimationTime);
			a8 = flt_7A65F8 * flt_7A6738;

			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->EngineNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->EngineNeonMarkers.Markers,
				car_render_info->EngineNeonColour.CurrentColour & 0xFFFFFF | ((unsigned int)(unsigned __int64)((double)((BYTE*)&car_render_info->EngineNeonColour.CurrentColour)[3]
					* flt_7A65FC) << 24),
				a8,
				0,
				AnimationTime);
		}

		// Cabin Neon
		if (ride->mPartsTable[CARSLOTID_NEON_CABIN]) // NEON_CABIN
		{
			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->CabinNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->CabinNeonMarkers.Markers,
				car_render_info->CabinNeonColour.CurrentColour,
				flt_7A673C,
				0,
				1.0);
		}

		// Trunk Neon
		if (ride->mPartsTable[CARSLOTID_NEON_TRUNK])// NEON_TRUNK
		{
			AnimationTime = 0.0;
			if (IsTrunkOpenOrAnimating)
				AnimationTime = CarAnimManager_GetAnimationTime(AnimationThing->pScene->AnimManagerHandle, 1, 0);

			// Show trunk neon if our custom attribute is present
			TrunkPart = (DWORD*)ride->mPartsTable[CARSLOTID_TRUNK];
			if (TrunkPart)
			{
				ShowAudioThruTrunk = CarPart_GetAppliedAttributeUParam(TrunkPart, CT_bStringHash("SHOWTRUNK"), 0);
				if (ShowAudioThruTrunk) AnimationTime = 1.0;
			}
			
			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->TrunkNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->TrunkNeonMarkers.Markers,
				car_render_info->TrunkNeonColour.CurrentColour,
				flt_7A6740,
				0,
				AnimationTime);
			a8a = flt_7A65E8 * flt_7A6740;
			CarRenderInfo_RenderNeon2(
				(DWORD*)car_render_info,
				eView,
				bV3,
				bM4,
				car_render_info->TrunkNeonMarkers.NumMarkers,
				(DWORD*)car_render_info->TrunkNeonMarkers.Markers,
				car_render_info->TrunkNeonColour.CurrentColour & 0xFFFFFF | ((unsigned int)(unsigned __int64)((double)((BYTE*)&car_render_info->TrunkNeonColour.CurrentColour)[3]
					* flt_7A65EC) << 24),
				a8a,
				0,
				AnimationTime);
		}
	}
}

bool IsDragRace()
{
	return *(bool*)0x89E7D8 || *(int*)0x890108; // g_tweakIsDragRace
}

void CarRenderInfo_SetLightState(CarRenderInfo* car_render_info, int LightID, bool on)
{
	Car* TheCar = car_render_info->pCar;
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);

	if (extra)
	{
		if (LightID == -1)
		{
			if (TheCar) // Read from Car struct
			{
				// Headlights
				if (TheCar->HeadlightsOn) extra->OnLights |= LIGHT_HEADLIGHTS;
				else extra->OnLights &= ~LIGHT_HEADLIGHTS;

				// Brakelights
				if (TheCar->BrakelightsOn) extra->OnLights |= LIGHT_BRAKELIGHTS;
				else extra->OnLights &= ~LIGHT_BRAKELIGHTS;

				// Reverse lights
				if (TheCar->Gear == 0) extra->OnLights |= LIGHT_REVERSE;
				else extra->OnLights &= ~LIGHT_REVERSE;

				// Flashers
				if (Car_IsBlinking((DWORD*)TheCar) || (IsDragRace() && (Car_IsEngineBlown((DWORD*)TheCar) || TheCar->Totaled))) extra->OnLights |= (LIGHT_LSIGNAL + LIGHT_RSIGNAL); // blinking (reset), or blown engine or totaled in drag races
				else extra->OnLights &= ~(LIGHT_LSIGNAL + LIGHT_RSIGNAL);

				// Broken lights, from the game's breakable damage (CarDamage::RecalculateBreakableDamage, 2 bits per BreakableCarDamageInfoTable item).
				// A light breaks from the first damage level, like the windows do. Each vanilla light breaks the other lights on its side.
				// Lights only break on cars with DamageLights enabled, and never with DisableLightFlareColors.
				RideInfo* ride = car_render_info->pRideInfo;
				bool DamageLights = !DisableLightFlareColors && ride && CarConfigs[ride->Type].Textures.DamageLights;
				unsigned int DamageBits = DamageLights && CarDamage_IsVisible(TheCar->pDamage) ? TheCar->pDamage->PartDamageBits : 0;
				int BrokenLights = 0;
				if ((DamageBits >> (2 * 4)) & 3) BrokenLights |= LIGHT_LHEAD | LIGHT_LFSIGNAL; // Headlight Left
				if ((DamageBits >> (2 * 5)) & 3) BrokenLights |= LIGHT_RHEAD | LIGHT_RFSIGNAL; // Headlight Right
				if ((DamageBits >> (2 * 6)) & 3) BrokenLights |= LIGHT_LBRAKE | LIGHT_LREVERSE | LIGHT_LRSIGNAL; // Brakelight Left
				if ((DamageBits >> (2 * 7)) & 3) BrokenLights |= LIGHT_RBRAKE | LIGHT_RREVERSE | LIGHT_RRSIGNAL; // Brakelight Right
				if ((BrokenLights & (LIGHT_LHEAD | LIGHT_RHEAD)) == (LIGHT_LHEAD | LIGHT_RHEAD)) BrokenLights |= LIGHT_CHEAD; // both headlights
				if ((DamageBits >> (2 * 9)) & 3) BrokenLights |= LIGHT_CBRAKE; // Window Rear
				extra->BrokenLights = BrokenLights;
			}
			else // front end
			{
				if (LightTextureSwapInFE) // light textures follow the front end's flares: headlights while they're drawn, the rest off
				{
					extra->OnLights &= ~(LIGHT_HEADLIGHTS | LIGHT_BRAKELIGHTS | LIGHT_REVERSE);
					if (*(int*)_RenderFECarFlares || ForceLightsOnInFE) extra->OnLights |= LIGHT_HEADLIGHTS;
				}
				else extra->OnLights |= LIGHT_HEADLIGHTS + LIGHT_BRAKELIGHTS; // for the flares, the textures stay off (CarRenderInfo_GetLightState)
				extra->BrokenLights = 0;
			}
		}
		else
		{
			if (on)
				extra->OnLights |= LightID;
			else
				extra->OnLights &= ~LightID;
		}
	}
}

// Which texture a light uses: 0 = OFF, 1 = ON, 2 = DAMAGE0
int CarRenderInfo_GetLightState(CarRenderInfo* car_render_info, int LightID)
{
	if (!car_render_info->pCar && !LightTextureSwapInFE) return 0; // front end: the game always keeps them off

	int result = 0; // OFF

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);

	if (extra)
	{
		CarRenderInfo_SetLightState(car_render_info, -1, true); // Read all (HL + BL) from Car struct and write into CRI first

		int OnLights = extra->OnLights;
		int BrokenLights = extra->BrokenLights;

		if (OnLights & LightID) result = 1; // ON
		if (BrokenLights & LightID) result = 2; // DAMAGE0
	}

	return result;
}

// bStringHash is h = h * 33 + c per character, and 0x3E0F83E1 is 33's inverse modulo 2^32,
// so bStringUnhash(bStringHash2(suffix, h), suffix) == h. With it, a texture's other suffixes are found from one stored hash.
DWORD bStringUnhash(DWORD hash, const char* suffix)
{
	for (int i = (int)strlen(suffix) - 1; i >= 0; i--)
		hash = (hash - (unsigned char)suffix[i]) * 0x3E0F83E1;
	return hash;
}

// Picks the light texture for a state, falling back to one that's loaded.
// Vanilla U2 (GetUsedCarTextureInfo) points every state at _OFF (_GLASS_OFF for glass) and damaged glass at the generic HEADLIGHT/BRAKELIGHT_GLASS_DAMAGE0,
// so the order is: wanted state -> generic damaged glass (damaged glass only) -> stored OFF (_ONF or _OFF) -> plain _OFF (off_hash, brakelights with _ONF) -> ON.
// Damaged lights skip _ONF: wanted -> generic damaged glass (glass only) -> plain _OFF -> ON.
DWORD CarRenderInfo_PickLightTexture(CarRenderInfo* car_render_info, DWORD* state_hashes, int state, DWORD generic_damage_hash = 0, DWORD off_hash = 0)
{
	DWORD Wanted = state_hashes[state];
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return Wanted;

	// A damaged light never uses the stored OFF when it's _ONF: it falls back to the plain _OFF (off_hash) instead.
	bool Damaged = state == 2;
	DWORD Candidates[] = { Wanted, Damaged ? generic_damage_hash : 0, (Damaged && off_hash) ? off_hash : state_hashes[0], Damaged ? 0 : off_hash, state_hashes[1] };
	for (int i = 0; i < 5; i++)
		if (Candidates[i] && extra->IsLightTextureLoaded(Candidates[i])) return Candidates[i];

	return Wanted;
}

void __fastcall CarRenderInfo_UpdateLightStateTextures(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	int LeftBrakelightState; // eax
	int RightBrakelightState; // edx

	ReplacementTextureEntry* BodyReplacementTextureTable = car_render_info->MasterReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCarbon = car_render_info->CarbonReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCF2 = car_render_info->KitCarbonReplacementTextureTable;
	UsedCarTextureInfo* UsedTextureInfos = &car_render_info->mUsedTextureInfos;

	CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh on and broken lights from the Car
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	int BrokenLights = extra ? extra->BrokenLights : 0;

	// Headlights
	int LeftHLState = (*(int*)ForceHeadlightsOn) ? 1 : CarRenderInfo_GetLightState(car_render_info, LIGHT_LHEAD);
	int RightHLState = (*(int*)ForceHeadlightsOn) ? 1 : CarRenderInfo_GetLightState(car_render_info, LIGHT_RHEAD);
	if (BrokenLights & LIGHT_LHEAD) LeftHLState = 2; // DAMAGE0
	if (BrokenLights & LIGHT_RHEAD) RightHLState = 2;

	DWORD ReplaceHLLeft = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceHeadlightHash, LeftHLState);
	DWORD ReplaceHLRight = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceHeadlightHash, RightHLState);
	DWORD ReplaceHLGlassLeft = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceHeadlightGlassHash, LeftHLState, CT_bStringHash("HEADLIGHT_GLASS_DAMAGE0"));
	DWORD ReplaceHLGlassRight = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceHeadlightGlassHash, RightHLState, CT_bStringHash("HEADLIGHT_GLASS_DAMAGE0"));

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 26, ReplaceHLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 36, ReplaceHLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 27, ReplaceHLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 37, ReplaceHLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 31, ReplaceHLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 41, ReplaceHLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 32, ReplaceHLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 42, ReplaceHLGlassRight, 73); // Mapped Glass Right

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 26, ReplaceHLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 36, ReplaceHLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 27, ReplaceHLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 37, ReplaceHLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 31, ReplaceHLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 41, ReplaceHLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 32, ReplaceHLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 42, ReplaceHLGlassRight, 73); // Mapped Glass Right

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 26, ReplaceHLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 36, ReplaceHLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 27, ReplaceHLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 37, ReplaceHLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 31, ReplaceHLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 41, ReplaceHLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 32, ReplaceHLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 42, ReplaceHLGlassRight, 73); // Mapped Glass Right

	LeftBrakelightState = 0;
	RightBrakelightState = 0;
	if (car_render_info->pCar && car_render_info->pCar->BrakelightsOn)
	{
		LeftBrakelightState = 1;
		RightBrakelightState = 1;
	}
	if (*(int*)ForceBrakelightsOn)
	{
		LeftBrakelightState = 1;
		RightBrakelightState = 1;
	}

	// Brakelights
	int LeftBLState = (BrokenLights & LIGHT_LBRAKE) ? 2 : LeftBrakelightState;
	int RightBLState = (BrokenLights & LIGHT_RBRAKE) ? 2 : RightBrakelightState;
	int CentreBLState = CarRenderInfo_GetLightState(car_render_info, LIGHT_CBRAKE); // centre only, so a broken side brakelight doesn't break it

	// Plain _OFF brakelight, for when _ONF is in use. _GLASS_OFF is always stored, so the brakelight texture name is walked back from it.
	DWORD BLOffHash = bStringHash2((char*)"_OFF", bStringUnhash(UsedTextureInfos->ReplaceBrakelightGlassHash[0], "_GLASS_OFF"));
	DWORD ReplaceBLLeft = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceBrakelightHash, LeftBLState, 0, BLOffHash);
	DWORD ReplaceBLRight = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceBrakelightHash, RightBLState, 0, BLOffHash);
	DWORD ReplaceBLCentre = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceCentreBrakelightHash, CentreBLState);
	DWORD ReplaceBLGlassLeft = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceBrakelightGlassHash, LeftBLState, CT_bStringHash("BRAKELIGHT_GLASS_DAMAGE0"));
	DWORD ReplaceBLGlassRight = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceBrakelightGlassHash, RightBLState, CT_bStringHash("BRAKELIGHT_GLASS_DAMAGE0"));
	DWORD ReplaceBLGlassCentre = CarRenderInfo_PickLightTexture(car_render_info, UsedTextureInfos->ReplaceBrakelightGlassHash, CentreBLState, CT_bStringHash("BRAKELIGHT_GLASS_DAMAGE0"));

	// Normal table
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 28, ReplaceBLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 38, ReplaceBLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 29, ReplaceBLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 39, ReplaceBLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 30, ReplaceBLCentre, 73); // Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 40, ReplaceBLCentre, 73); // Mapped Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 33, ReplaceBLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 43, ReplaceBLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 34, ReplaceBLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 44, ReplaceBLGlassRight, 73); // Mapped Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 35, ReplaceBLGlassCentre, 73); // Glass Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 45, ReplaceBLGlassCentre, 73); // Mapped Glass Centre

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 28, ReplaceBLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 38, ReplaceBLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 29, ReplaceBLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 39, ReplaceBLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 30, ReplaceBLCentre, 73); // Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 40, ReplaceBLCentre, 73); // Mapped Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 33, ReplaceBLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 43, ReplaceBLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 34, ReplaceBLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 44, ReplaceBLGlassRight, 73); // Mapped Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 35, ReplaceBLGlassCentre, 73); // Glass Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 45, ReplaceBLGlassCentre, 73); // Mapped Glass Centre

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 28, ReplaceBLLeft, 73); // Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 38, ReplaceBLLeft, 73); // Mapped Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 29, ReplaceBLRight, 73); // Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 39, ReplaceBLRight, 73); // Mapped Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 30, ReplaceBLCentre, 73); // Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 40, ReplaceBLCentre, 73); // Mapped Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 33, ReplaceBLGlassLeft, 73); // Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 43, ReplaceBLGlassLeft, 73); // Mapped Glass Left
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 34, ReplaceBLGlassRight, 73); // Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 44, ReplaceBLGlassRight, 73); // Mapped Glass Right
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 35, ReplaceBLGlassCentre, 73); // Glass Centre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 45, ReplaceBLGlassCentre, 73); // Mapped Glass Centre
}

char const* DummyWheelRear = "DUMMY_WHEEL_REAR%d";
char const* DummySpinnerRear = "DUMMY_SPINNER_REAR%d";

#define REAR_RIM_REPLACEMENT_ENTRY 46
#define REAR_SPINNER_REPLACEMENT_ENTRY 47
#define MAX_COMPOSITE_ID 20

DWORD GetWheelTextureHash(RideInfo* _RideInfo, int index); // defined further down
DWORD GetWheelTextureMaskHash(RideInfo* _RideInfo, int index);
DWORD GetSpinnerTextureHash(RideInfo* _RideInfo, int index);
DWORD GetSpinnerTextureMaskHash(RideInfo* _RideInfo, int index);

bool RideInfo_HasSeparateRearRim(RideInfo* _RideInfo)
{
	CarPart* FrontWheel = _RideInfo->mPartsTable[CARSLOTID_FRONT_WHEEL];
	CarPart* RearWheel = _RideInfo->mPartsTable[CARSLOTID_REAR_WHEEL];

	return FrontWheel && RearWheel && FrontWheel != RearWheel;
}

bool RideInfo_HasSeparateRearSpinner(RideInfo* _RideInfo)
{
	if (!RideInfo_HasSeparateRearRim(_RideInfo)) return false;

	DWORD RearSpinnerTextureHash = GetSpinnerTextureHash(_RideInfo, 1);
	return RearSpinnerTextureHash && RearSpinnerTextureHash != GetSpinnerTextureHash(_RideInfo, 0);
}

int RideInfo_GetCompositeID(RideInfo* _RideInfo)
{
	DWORD CompositeWheelHash = _RideInfo->mCompositeWheelHash;
	if (!CompositeWheelHash) return -1;

	char buf[64];
	for (int id = 0; id < MAX_COMPOSITE_ID; id++)
	{
		bSPrintf(buf, "DUMMY_WHEEL%d", id);
		if (bStringHash(buf) == CompositeWheelHash) return id;
	}

	return -1;
}

DWORD RideInfo_GetCompositeRearHash(RideInfo* _RideInfo, char const* Format)
{
	int id = RideInfo_GetCompositeID(_RideInfo);
	if (id < 0) return 0;

	char buf[64];
	bSPrintf(buf, Format, id);
	return bStringHash(buf);
}

DWORD RideInfo_GetCompositeRearWheelHash(RideInfo* _RideInfo)
{
	return RideInfo_GetCompositeRearHash(_RideInfo, DummyWheelRear);
}

DWORD RideInfo_GetCompositeRearSpinnerHash(RideInfo* _RideInfo)
{
	return RideInfo_GetCompositeRearHash(_RideInfo, DummySpinnerRear);
}

void CarRenderInfo_SetRearReplacementEntry(ReplacementTextureEntry* Table, int Index, DWORD SourceHash, DWORD CompositeHash)
{
	// No dummy for this id: leave the model on its own (unpainted) texture rather than on a blank one
	if (SourceHash && CompositeHash && !GetTextureInfo(CompositeHash, 0, 1))
	{
		bReleasePrintf("CarRenderInfo_SetRearReplacementEntry: rear composite texture %08X not found\n", CompositeHash);
		CompositeHash = 0;
	}
	if (!SourceHash || !CompositeHash) SourceHash = CompositeHash = 0;

	ReplacementTextureEntry* Entry = &Table[Index];
	if (Entry->hOldNameHash != SourceHash || Entry->hNewNameHash != CompositeHash)
	{
		Entry->hOldNameHash = SourceHash;
		Entry->hNewNameHash = CompositeHash;
		Entry->pTextureInfo = CompositeHash ? (DWORD*)-1 : 0;
		Entry->ppReplacedTextureInfo = 0;
	}
}

// Damage zone textures (per car, [CarRenderInfo] DamageZoneTextures): meshes baked into parts with these texture names
// stay hidden (DEFAULTALPHA) until their part of the car is damaged, then show the shared DAMAGE0 texture.
#define DAMAGE_ZONE_REPLACEMENT_ENTRY 56 // 56-61
#define DAMAGE_ZONE_NUM 6
#define DAMAGE_ZONE_THRESHOLD 0.15f // visible sector damage, the first level that cracks a side window

const char* DamageZoneTextureNames[DAMAGE_ZONE_NUM] = { "DAMAGE0_FRONT", "DAMAGE0_FRONTLEFT", "DAMAGE0_FRONTRIGHT", "DAMAGE0_REAR", "DAMAGE0_REARLEFT", "DAMAGE0_REARRIGHT" };

// BodyDamage sectors (BodyDamage::GetSectorNumber): 1-8 front (left to right), 9-16 right side (front to rear),
// 16-23 rear (right to left), 24-31 left side (rear to front). Sector 0 is never used. Lists end with -1.
const int DamageZoneSectors[DAMAGE_ZONE_NUM][8] =
{
	{ 3, 4, 5, 6, -1 },              // FRONT
	{ 1, 2, 28, 29, 30, 31, -1 },    // FRONTLEFT
	{ 7, 8, 9, 10, 11, 12, -1 },     // FRONTRIGHT
	{ 18, 19, 20, 21, -1 },          // REAR
	{ 22, 23, 24, 25, 26, 27, -1 },  // REARLEFT
	{ 13, 14, 15, 16, 17, -1 },      // REARRIGHT
};

// Like CarDamage::RecalculateBreakableDamage: no visible damage unless the game's visual damage (byte_89E7D2) is on,
// and nothing either until the car's visible damage gets turned on (VisibleDamageEnabled, after its first hard crash)
bool CarDamage_IsZoneDamaged(CarDamage* damage, int zone)
{
	if (!CarDamage_IsVisible(damage)) return false;

	BYTE* SectorDamage = (BYTE*)damage + 0x14; // BodyDamage's per-sector damage, 0-255
	for (int i = 0; i < 8 && DamageZoneSectors[zone][i] >= 0; i++)
	{
		if (SectorDamage[DamageZoneSectors[zone][i]] * (1.0f / 128.0f) >= DAMAGE_ZONE_THRESHOLD) return true;
	}
	return false;
}

void __fastcall CarRenderInfo_UpdateCarReplacementTextures(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	ReplacementTextureEntry* BodyReplacementTextureTable = car_render_info->MasterReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCarbon = car_render_info->CarbonReplacementTextureTable;
	ReplacementTextureEntry* BodyReplacementTextureTableCF2 = car_render_info->KitCarbonReplacementTextureTable;
	UsedCarTextureInfo* UsedTextureInfos = &car_render_info->mUsedTextureInfos;

	CarDamage* damage = car_render_info->pCar ? car_render_info->pCar->pDamage : nullptr;

	DWORD* DamagedWindowHashes = (DWORD*)0x802740;
	DWORD* DamagedWindow2Hashes = (DWORD*)0x802750;

	int DamageAmount = 0; // 0 - no damage, 1 - light damage, 2 - medium damage

	// Window Damage
	for (int i = 0; i < 6; i++)
	{
		if (damage) DamageAmount = (damage->PartDamageBits >> (2 * i + 16)) & 3;

		ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 13 + i, DamagedWindowHashes[DamageAmount], 73); // WINDOW
		ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 20 + i, DamagedWindow2Hashes[DamageAmount], 73); // WINDOW2
		
		if (i == 1)
		{
			ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTable, 19, (DamageAmount <= 0) ? CT_bStringHash("REAR_DEFROSTER") : DamagedWindowHashes[DamageAmount], 73); // REAR_DEFROSTER or REAR_WINDOW damage
		}
	}
	
	// Damage zone textures
	RideInfo* DamageZoneRide = car_render_info->pRideInfo;
	if (DamageZoneRide && DamageZoneRide->Type >= 0 && DamageZoneRide->Type < CarCount && CarConfigs[DamageZoneRide->Type].RenderInfo.DamageZoneTextures)
	{
		for (int i = 0; i < DAMAGE_ZONE_NUM; i++)
		{
			DWORD Texture = CarDamage_IsZoneDamaged(damage, i) ? CT_bStringHash("DAMAGE0") : CT_bStringHash("DEFAULTALPHA");
			ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, DAMAGE_ZONE_REPLACEMENT_ENTRY + i, bStringHash((char*)DamageZoneTextureNames[i]), Texture, 73);
		}
	}

	char srcTextureNameBuf[64];
	DWORD srcTextureHash = 0;
	DWORD TextureHash = 0;

	// Do Extra Customization texture replacements
	if (!DisableTextureReplacement)
	{
		RideInfo* ride = car_render_info->pRideInfo;

		if (ride)
		{
			// INTERIOR
			DWORD* Part = (DWORD*)ride->mPartsTable[CARSLOTID_BASE];
			sprintf(srcTextureNameBuf, "%s_INTERIOR", GetCarTypeName(ride->Type));
			srcTextureHash = bStringHash(srcTextureNameBuf);

			if (Part)
			{
				TextureHash = CarPart_GetTextureName(Part);
				if (TextureHash)
				{
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 49, srcTextureHash, TextureHash, 73); // INTERIOR
				}
			}

			// LICENSEPLATE
			Part = (DWORD*)ride->mPartsTable[CARSLOTID_LICENSE_PLATE];

			if (Part)
			{
				TextureHash = CarPart_GetTextureName(Part);
				if (TextureHash)
				{
					ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, 50, CT_bStringHash("LICENSE_PLATE"), TextureHash, 73); // LICENSE_PLATE
				}
			}

			// Attachments

			int CurrTexReplSlot = 51;

			for (int i = 0; i < CARSLOTID_ATTACHMENT_MODEL_NUM; i++)
			{
				Part = (DWORD*)ride->mPartsTable[CARSLOTID_DAMAGE_FRONT + i];

				if (Part)
				{
					srcTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_OLD"), 0);
					TextureHash = CarPart_GetTextureName(Part);

					if (srcTextureHash && TextureHash)
					{
						ReplacementTextureTable_WriteEntry(BodyReplacementTextureTable, CurrTexReplSlot++, srcTextureHash, TextureHash, 73); // Add replacement texture
					}
				}
			}

			// Neon Texture Stuff
			Part = (DWORD*)ride->mPartsTable[CARSLOTID_NEON];
			sprintf(srcTextureNameBuf, "%s_NEON", GetCarTypeName(ride->Type));
			srcTextureHash = bStringHash(srcTextureNameBuf);

			if (Part)
			{
				TextureHash = CarPart_GetTextureName(Part);
				car_render_info->NeonTexture = (DWORD*)GetNeonTextureInfo(TextureHash ? TextureHash : srcTextureHash, 0, 0); // Neon Texture Info
			}
		}
	}

	// Separate rear rim and rear spinner
	if (SeparateRims && car_render_info->pRideInfo)
	{
		RideInfo* _RideInfo = car_render_info->pRideInfo;
		bool Composited = _RideInfo->mCompositeSkinHash != 0; // skinnable cars only, like the front ones

		// Rear rim, unless it uses the front rim's texture (entry 6 already covers that)
		DWORD RearRimTextureHash = (Composited && RideInfo_HasSeparateRearRim(_RideInfo)) ? GetWheelTextureHash(_RideInfo, 1) : 0;
		if (RearRimTextureHash == UsedTextureInfos->MappedWheelHash) RearRimTextureHash = 0;
		CarRenderInfo_SetRearReplacementEntry(BodyReplacementTextureTable, REAR_RIM_REPLACEMENT_ENTRY,
			RearRimTextureHash, RearRimTextureHash ? RideInfo_GetCompositeRearWheelHash(_RideInfo) : 0);

		// Rear spinner, unless it uses the front spinner's texture (entry 7 already covers that)
		DWORD RearSpinnerTextureHash = (Composited && RideInfo_HasSeparateRearSpinner(_RideInfo)) ? GetSpinnerTextureHash(_RideInfo, 1) : 0;
		CarRenderInfo_SetRearReplacementEntry(BodyReplacementTextureTable, REAR_SPINNER_REPLACEMENT_ENTRY,
			RearSpinnerTextureHash, RearSpinnerTextureHash ? RideInfo_GetCompositeRearSpinnerHash(_RideInfo) : 0);
	}

	// Copy main table to CF table
	memcpy(BodyReplacementTextureTableCarbon, BodyReplacementTextureTable, 0x490);
	memcpy(BodyReplacementTextureTableCF2, BodyReplacementTextureTable, 0x490);

	// Do CF Stuff
	DWORD Carbonfibre = CT_bStringHash("CARBONFIBRE");

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 0, UsedTextureInfos->ReplaceGlobalHash, 73); // Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 1, UsedTextureInfos->ReplaceGlobalHash, 73); // Skin1b
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 2, UsedTextureInfos->ReplaceGlobalHash, 73); // Global_Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 3, Carbonfibre, 73); // Carskin_Carbonfibre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCarbon, 4, Carbonfibre, 73); // U2 Carskin 0x3C84D757

	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 0, UsedTextureInfos->ReplaceGlobalHash, 73); // Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 1, UsedTextureInfos->ReplaceGlobalHash, 73); // Skin1b
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 2, UsedTextureInfos->ReplaceGlobalHash, 73); // Global_Skin1
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 3, Carbonfibre, 73); // Carskin_Carbonfibre
	ReplacementTextureTable_UpdateEntry(BodyReplacementTextureTableCF2, 4, UsedTextureInfos->ReplaceGlobalHash, 73); // U2 Carskin 0x3C84D757
}

// CarDamage::RethinkDamage only updates the replacement textures when a breakable item's damage level changes,
// but a damage zone can cross its threshold without one, so its entries are checked here too
void CarDamage_RefreshDamageZones(CarDamage* damage)
{
	Car* TheCar = damage ? *(Car**)damage : nullptr;
	CarRenderInfo* car_render_info = TheCar ? *(CarRenderInfo**)((BYTE*)TheCar + 0x554) : nullptr;
	RideInfo* ride = car_render_info ? car_render_info->pRideInfo : nullptr;
	if (!ride || ride->Type < 0 || ride->Type >= CarCount || !CarConfigs[ride->Type].RenderInfo.DamageZoneTextures) return;

	for (int i = 0; i < DAMAGE_ZONE_NUM; i++)
	{
		DWORD Texture = CarDamage_IsZoneDamaged(damage, i) ? CT_bStringHash("DAMAGE0") : CT_bStringHash("DEFAULTALPHA");
		if (car_render_info->MasterReplacementTextureTable[DAMAGE_ZONE_REPLACEMENT_ENTRY + i].hNewNameHash != Texture)
		{
			CarRenderInfo_UpdateCarReplacementTextures(car_render_info, nullptr);
			return;
		}
	}
}

// 0x633F19: CarDamage::RethinkDamage, the jz that skips the update when no breakable item changed (edi = CarDamage)
void __declspec(naked) CarDamage_RethinkDamage_DamageZonesCodeCave()
{
	_asm
	{
		jz NoBreakableChange
		push 0x633F1F
		retn

	NoBreakableChange:
		push edi
		call CarDamage_RefreshDamageZones
		add esp, 4
		push 0x633FC6 // pop edi, retn
		retn
	}
}

DWORD GetWheelTextureHash(RideInfo* _RideInfo, int index)
{
	DWORD* RimPart = (DWORD*)_RideInfo->mPartsTable[(index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL)];
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureName(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL", TextureHash);

	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

DWORD GetWheelTextureMaskHash(RideInfo* _RideInfo, int index)
{
	DWORD* RimPart = (DWORD*)_RideInfo->mPartsTable[(index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL)];
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetTextureName(RimPart);
	if (TextureHash) return bStringHash2((char*)"_WHEEL_INNER_MASK", TextureHash);
	return CarConfigs[_RideInfo->Type].Textures.TireInnerMask
		? bStringHash2((char*)"_TIRE_INNER_MASK", CarPart_GetCarTypeNameHash(RimPart))
		: 0;
}

DWORD GetSpinnerTextureHash(RideInfo* _RideInfo, int index)
{
	DWORD* RimPart = (DWORD*)_RideInfo->mPartsTable[(index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL)];
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetAppliedAttributeUParam(RimPart, CT_bStringHash("SPINNER_TEXTURE"), 0);
	return TextureHash;
}

DWORD GetSpinnerTextureMaskHash(RideInfo* _RideInfo, int index)
{
	DWORD* RimPart = (DWORD*)_RideInfo->mPartsTable[(index == 0 ? CARSLOTID_FRONT_WHEEL : CARSLOTID_REAR_WHEEL)];
	if (!RimPart) return 0;

	DWORD TextureHash = CarPart_GetAppliedAttributeUParam(RimPart, CT_bStringHash("SPINNER_TEXTURE"), 0);
	return TextureHash ? bStringHash2((char*)"_MASK", TextureHash) : 0;
}

int BodyPartsToLookForDoorline[] = {
	CARSLOTID_WIDE_BODY,
	CARSLOTID_FRONT_BUMPER,
	CARSLOTID_REAR_BUMPER,
	CARSLOTID_SKIRT,
	CARSLOTID_BODY
};

DWORD GetDoorlineHash(RideInfo* _RideInfo)
{
	char* CarTypeName = GetCarTypeName(_RideInfo->Type);
	DWORD result = bStringHash2("_DOORLINE", bStringHash(CarTypeName)); //GetDoorlineHash_Game(_RideInfo);
	DWORD resultKit = bStringHash2("_KIT", result); //GetDoorlineHash_Game(_RideInfo);
	DWORD resultWide = bStringHash2("_WIDEBODY", result); //GetDoorlineHash_Game(_RideInfo);
	
	// Look for body parts to check if any of them have a custom doorline
	for (int i = 0; i < 5; i++)
	{
		CarPart* part = (CarPart*)_RideInfo->mPartsTable[BodyPartsToLookForDoorline[i]];

		if (part) 
		{
			if (part->GroupNumber_UpgradeLevel >> 5) // non-stock
				return i == 0
				? CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE"), resultWide)
				: CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE"), resultKit);

			else if (i < 4) continue;
			else return CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE"), result); // stock
		}
	}

	return result;
}

DWORD GetDoorlineMaskHash(RideInfo* _RideInfo)
{
	char* CarTypeName = GetCarTypeName(_RideInfo->Type);
	DWORD CarTypeNameHash = bStringHash(CarTypeName);
	DWORD result = bStringHash2("_DOORLINE_MASK", CarTypeNameHash);
	DWORD resultKit = bStringHash2("_DOORLINE_KIT_MASK", CarTypeNameHash);
	DWORD resultWide = bStringHash2("_DOORLINE_WIDEBODY_MASK", CarTypeNameHash);

	// Look for body parts to check if any of them have a custom doorline mask
	for (int i = 0; i < 5; i++)
	{
		CarPart* part = (CarPart*)_RideInfo->mPartsTable[BodyPartsToLookForDoorline[i]];

		if (part)
		{
			if (part->GroupNumber_UpgradeLevel >> 5) // non-stock
				return i == 0
				? CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE_MASK"), resultWide)
				: CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE_MASK"), resultKit);
			else if (i < 4) continue;
			else return CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("DOORLINE_MASK"), result); // stock
		}
	}

	return result;
}

#define TextureInfo_SizeWidth(t) (*(short*)((BYTE*)(t) + 0x44))
#define TextureInfo_SizeHeight(t) (*(short*)((BYTE*)(t) + 0x46))
#define TextureInfo_SizeIs32Bit(t) (*((BYTE*)(t) + 0x4A) == 32)

unsigned int CompositeWheel_GetPaint(RideInfo* ride_info, int paint_slot)
{
	DWORD* PaintPart = (DWORD*)ride_info->mPartsTable[paint_slot];
	if (!PaintPart) return 0xFFFFFFFF;

	unsigned int Red = CarPart_GetAppliedAttributeUParam(PaintPart, CT_bStringHash("RED"), 0) & 0xFF;
	unsigned int Green = CarPart_GetAppliedAttributeUParam(PaintPart, CT_bStringHash("GREEN"), 0) & 0xFF;
	unsigned int Blue = CarPart_GetAppliedAttributeUParam(PaintPart, CT_bStringHash("BLUE"), 0) & 0xFF;
	unsigned int Gloss = CarPart_GetAppliedAttributeUParam(PaintPart, CT_bStringHash("GLOSS"), 0) & 0xFF;
	return Red | (Green << 8) | (Blue << 16) | (Gloss << 24);
}

// Bilinear sample of a packed ARGB image at (u, v) in 0..1
unsigned int CompositeWheel_Sample(unsigned int* Pixels, int Width, int Height, float u, float v)
{
	float x = u * Width - 0.5f, y = v * Height - 0.5f;
	if (x < 0.0f) x = 0.0f;
	if (y < 0.0f) y = 0.0f;
	int x0 = (int)x, y0 = (int)y;
	if (x0 > Width - 1) x0 = Width - 1;
	if (y0 > Height - 1) y0 = Height - 1;
	int x1 = x0 + 1 < Width ? x0 + 1 : x0, y1 = y0 + 1 < Height ? y0 + 1 : y0;
	float fx = x - x0, fy = y - y0;
	if (fx > 1.0f) fx = 1.0f;
	if (fy > 1.0f) fy = 1.0f;

	unsigned int c00 = Pixels[y0 * Width + x0], c10 = Pixels[y0 * Width + x1];
	unsigned int c01 = Pixels[y1 * Width + x0], c11 = Pixels[y1 * Width + x1];
	unsigned int Result = 0;
	for (int Shift = 0; Shift < 32; Shift += 8)
	{
		float Top = ((c00 >> Shift) & 0xFF) * (1.0f - fx) + ((c10 >> Shift) & 0xFF) * fx;
		float Bottom = ((c01 >> Shift) & 0xFF) * (1.0f - fx) + ((c11 >> Shift) & 0xFF) * fx;
		int Channel = (int)(Top * (1.0f - fy) + Bottom * fy + 0.5f);
		Result |= (unsigned int)(Channel > 255 ? 255 : Channel) << Shift;
	}
	return Result;
}

int CompositeWheel32_AnySize(void* Dest, void* Source, void* Mask, unsigned int Paint)
{
	Paint = CompositeWheel_ConvertPaint(&Paint);

	int Width = TextureInfo_SizeWidth(Dest), Height = TextureInfo_SizeHeight(Dest);
	int SourceWidth = TextureInfo_SizeWidth(Source), SourceHeight = TextureInfo_SizeHeight(Source);
	int MaskWidth = TextureInfo_SizeWidth(Mask), MaskHeight = TextureInfo_SizeHeight(Mask);
	if (Width <= 0 || Height <= 0 || SourceWidth <= 0 || SourceHeight <= 0 || MaskWidth <= 0 || MaskHeight <= 0) return 0;

	unsigned int* DestPixels = (unsigned int*)TextureInfo_LockImage(Dest, 1);
	unsigned int* SourcePixels = (unsigned int*)TextureInfo_LockImage(Source, 0);
	unsigned int* MaskPixels = (unsigned int*)TextureInfo_LockImage(Mask, 0);

	if (DestPixels && SourcePixels && MaskPixels)
	{
		for (int y = 0; y < Height; y++)
		{
			float v = (y + 0.5f) / Height;
			for (int x = 0; x < Width; x++)
			{
				float u = (x + 0.5f) / Width;
				unsigned int SourcePixel = CompositeWheel_Sample(SourcePixels, SourceWidth, SourceHeight, u, v);
				unsigned int MaskWeight = CompositeWheel_Sample(MaskPixels, MaskWidth, MaskHeight, u, v) & 0xFF;

				unsigned int Result = SourcePixel;
				if (MaskWeight)
				{
					float Weight = MaskWeight * (1.0f / 255.0f);
					unsigned int Colours[2] = { SourcePixel, Colour_Modulate(SourcePixel, Paint) };
					float Weights[2] = { 1.0f - Weight, Weight };
					Result = SourcePixel ^ ((SourcePixel ^ Colour_Blend(Colours, Weights, 2, 0)) & 0xFFFFFF); // RGB painted, alpha from the source
				}
				DestPixels[y * Width + x] = Result;
			}
		}
	}

	if (MaskPixels) TextureInfo_UnlockImage(Mask, MaskPixels);
	if (SourcePixels) TextureInfo_UnlockImage(Source, SourcePixels);
	if (DestPixels) TextureInfo_UnlockImage(Dest, DestPixels);
	return DestPixels && SourcePixels && MaskPixels;
}

int CompositeWheel8_AnySize(void* Dest, void* Source, void* Mask, unsigned int Paint)
{
	int Width = TextureInfo_SizeWidth(Dest), Height = TextureInfo_SizeHeight(Dest);
	int SourceWidth = TextureInfo_SizeWidth(Source), SourceHeight = TextureInfo_SizeHeight(Source);
	int MaskWidth = TextureInfo_SizeWidth(Mask), MaskHeight = TextureInfo_SizeHeight(Mask);
	if (Width <= 0 || Height <= 0 || SourceWidth <= 0 || SourceHeight <= 0 || MaskWidth <= 0 || MaskHeight <= 0) return 0;

	BYTE* DestPixels = (BYTE*)TextureInfo_LockImage(Dest, 1);
	unsigned int* DestPalette = TextureInfo_LockPalette(Dest, 1);
	BYTE* SourcePixels = (BYTE*)TextureInfo_LockImage(Source, 0);
	unsigned int* SourcePalette = TextureInfo_LockPalette(Source, 0);
	BYTE* MaskPixels = (BYTE*)TextureInfo_LockImage(Mask, 0);
	unsigned int* MaskPalette = TextureInfo_LockPalette(Mask, 0);

	bool Locked = DestPixels && DestPalette && SourcePixels && SourcePalette && MaskPixels && MaskPalette;
	if (Locked)
	{
		// The dummy's palette: 16 mask levels x 16 source colours
		for (int Level = 0; Level < 16; Level++)
		{
			float Weight = Level * (1.0f / 15.0f);
			for (int Index = 0; Index < 16; Index++)
			{
				unsigned int SourceColour = SourcePalette[Index];
				unsigned int Colours[2] = { SourceColour, Colour_Modulate(SourceColour, Paint) };
				float Weights[2] = { 1.0f - Weight, Weight };
				DestPalette[Level * 16 + Index] = SourceColour ^ ((SourceColour ^ Colour_Blend(Colours, Weights, 2, 0)) & 0xFFFFFF);
			}
		}

		for (int y = 0; y < Height; y++)
		{
			float v = (y + 0.5f) / Height;
			for (int x = 0; x < Width; x++)
			{
				float u = (x + 0.5f) / Width;

				// Source colour index, nearest pixel
				int sx = (int)(u * SourceWidth), sy = (int)(v * SourceHeight);
				if (sx > SourceWidth - 1) sx = SourceWidth - 1;
				if (sy > SourceHeight - 1) sy = SourceHeight - 1;
				int SourceIndex = SourcePixels[sy * SourceWidth + sx] & 0x0F;

				// Mask level, bilinear between the four nearest pixels
				float mx = u * MaskWidth - 0.5f, my = v * MaskHeight - 0.5f;
				if (mx < 0.0f) mx = 0.0f;
				if (my < 0.0f) my = 0.0f;
				int mx0 = (int)mx, my0 = (int)my;
				if (mx0 > MaskWidth - 1) mx0 = MaskWidth - 1;
				if (my0 > MaskHeight - 1) my0 = MaskHeight - 1;
				int mx1 = mx0 + 1 < MaskWidth ? mx0 + 1 : mx0, my1 = my0 + 1 < MaskHeight ? my0 + 1 : my0;
				float fx = mx - mx0, fy = my - my0;
				if (fx > 1.0f) fx = 1.0f;
				if (fy > 1.0f) fy = 1.0f;
#define MASK_LEVEL(px, py) ((MaskPalette[MaskPixels[(py) * MaskWidth + (px)]] >> 4) & 0x0F)
				float Top = MASK_LEVEL(mx0, my0) * (1.0f - fx) + MASK_LEVEL(mx1, my0) * fx;
				float Bottom = MASK_LEVEL(mx0, my1) * (1.0f - fx) + MASK_LEVEL(mx1, my1) * fx;
#undef MASK_LEVEL
				int MaskLevel = (int)(Top * (1.0f - fy) + Bottom * fy + 0.5f);
				if (MaskLevel > 15) MaskLevel = 15;

				DestPixels[y * Width + x] = (BYTE)(SourceIndex + 16 * MaskLevel);
			}
		}
	}

	if (MaskPixels) TextureInfo_UnlockImage(Mask, MaskPixels);
	if (SourcePixels) TextureInfo_UnlockImage(Source, SourcePixels);
	if (DestPixels) TextureInfo_UnlockImage(Dest, DestPixels);
	return Locked;
}

int CompositeWheel_AnySize(RideInfo* ride_info, DWORD dest_namehash, DWORD src_namehash, DWORD mask_namehash, int paint_slot)
{
	if (!AnySizeWheelComposite)
		return CompositeWheel((DWORD*)ride_info, dest_namehash, src_namehash, mask_namehash, paint_slot);

	void* Dest = dest_namehash ? GetTextureInfo(dest_namehash, 0, 0) : nullptr;
	void* Source = src_namehash ? GetTextureInfo(src_namehash, 0, 0) : nullptr;
	void* Mask = mask_namehash ? GetTextureInfo(mask_namehash, 0, 0) : nullptr;

	bool AllThere = Dest && Source && Mask;
	bool All32Bit = AllThere && TextureInfo_SizeIs32Bit(Dest) && TextureInfo_SizeIs32Bit(Source) && TextureInfo_SizeIs32Bit(Mask);
	bool All8Bit = AllThere && !TextureInfo_SizeIs32Bit(Dest) && !TextureInfo_SizeIs32Bit(Source) && !TextureInfo_SizeIs32Bit(Mask);
	bool SameSize = AllThere
		&& TextureInfo_SizeWidth(Source) == TextureInfo_SizeWidth(Dest) && TextureInfo_SizeHeight(Source) == TextureInfo_SizeHeight(Dest)
		&& TextureInfo_SizeWidth(Mask) == TextureInfo_SizeWidth(Dest) && TextureInfo_SizeHeight(Mask) == TextureInfo_SizeHeight(Dest);

	if (All32Bit && !SameSize)
		return CompositeWheel32_AnySize(Dest, Source, Mask, CompositeWheel_GetPaint(ride_info, paint_slot));
	if (All8Bit && !SameSize)
		return CompositeWheel8_AnySize(Dest, Source, Mask, CompositeWheel_GetPaint(ride_info, paint_slot));

	// Same size, or missing textures, or a mix of 32-bit and 8-bit (which the game refuses too): the game as before
	return CompositeWheel((DWORD*)ride_info, dest_namehash, src_namehash, mask_namehash, paint_slot);
}

// AnySizeSkinComposite
// The skin compositors (CompositeSkin32 0x611F10, CompositeSkin 0x612280 for 8-bit skins) walk the skin's size over each layer's
// vinyl (or door line, hood spoiler) and its mask, whatever their sizes are: a smaller one is read past its end (a crash), a bigger one comes out garbled.
// 1: a layer of another size gets its locked pixels swapped for copies scaled to the skin's size for the compositor, then given back.
// -1: such a layer is refused (its hash is 0 for the compositor, which then skips it), so the car keeps its base paint there.
// 0: the hooks aren't installed, so the game does as before.
// SkinCompositeParams: dest TextureInfo, base colour, 7 swatch colours, 8 VinylLayerInfo (13 DWORDs each), layer count
#define SKIN_COMPOSITE_PARAMS_LAYERS 9
#define SKIN_COMPOSITE_PARAMS_NUM_LAYERS 113
#define SKIN_COMPOSITE_MAX_LAYERS 8
#define VINYL_LAYER_SIZE 13
#define VINYL_LAYER_HASH 0
#define VINYL_LAYER_TEXTURE 1
#define VINYL_LAYER_MASK_TEXTURE 2
#define VINYL_LAYER_PIXELS 3
#define VINYL_LAYER_MASK_PIXELS 5
#define TextureInfo_CompressionType(t) (*((BYTE*)(t) + 0x4A))

int(*CompositeSkin32_Game)(DWORD* params) = (int(*)(DWORD*))0x611F10; // CompositeSkin32(SkinCompositeParams*)
int(*CompositeSkin8_Game)(DWORD* params) = (int(*)(DWORD*))0x612280; // CompositeSkin(SkinCompositeParams*)

bool TextureInfo_SameSize(void* a, void* b)
{
	return TextureInfo_SizeWidth(a) == TextureInfo_SizeWidth(b) && TextureInfo_SizeHeight(a) == TextureInfo_SizeHeight(b);
}

// A copy of an image scaled to DestWidth x DestHeight: bilinear for 32-bit colours, nearest for 8-bit palette indices. free() it.
void* AnySizeComposite_Scale(void* Pixels, int Width, int Height, bool Is32Bit, int DestWidth, int DestHeight)
{
	if (!Pixels || Width <= 0 || Height <= 0 || DestWidth <= 0 || DestHeight <= 0) return nullptr;

	if (Is32Bit)
	{
		unsigned int* Scaled = (unsigned int*)malloc(DestWidth * DestHeight * 4);
		if (!Scaled) return nullptr;
		for (int y = 0; y < DestHeight; y++)
		{
			float v = (y + 0.5f) / DestHeight;
			for (int x = 0; x < DestWidth; x++)
				Scaled[y * DestWidth + x] = CompositeWheel_Sample((unsigned int*)Pixels, Width, Height, (x + 0.5f) / DestWidth, v);
		}
		return Scaled;
	}

	BYTE* Scaled = (BYTE*)malloc(DestWidth * DestHeight);
	if (!Scaled) return nullptr;
	for (int y = 0; y < DestHeight; y++)
	{
		int sy = (int)((y + 0.5f) * Height / DestHeight);
		if (sy > Height - 1) sy = Height - 1;
		for (int x = 0; x < DestWidth; x++)
		{
			int sx = (int)((x + 0.5f) * Width / DestWidth);
			if (sx > Width - 1) sx = Width - 1;
			Scaled[y * DestWidth + x] = ((BYTE*)Pixels)[sy * Width + sx];
		}
	}
	return Scaled;
}

// Whether a layer's vinyl or mask isn't the skin's size
bool AnySizeSkinComposite_IsOtherSize(DWORD* Layer, void* Dest)
{
	void* Texture = (void*)Layer[VINYL_LAYER_TEXTURE];
	void* Mask = (void*)Layer[VINYL_LAYER_MASK_TEXTURE];
	return (Texture && !TextureInfo_SameSize(Texture, Dest)) || (Mask && !TextureInfo_SameSize(Mask, Dest));
}

struct AnySizeSkinCompositeLayerBackup
{
	DWORD Hash;
	void* Original[2];
	void* Scaled[2];
};

// 0x61DDE4, 0x61DDF0: CompositeSkin(RideInfo*), calls the 8-bit or 32-bit compositor
int AnySizeSkinComposite_Composite(DWORD* params, int(*Composite)(DWORD*))
{
	void* Dest = (void*)params[0];
	int NumLayers = (int)params[SKIN_COMPOSITE_PARAMS_NUM_LAYERS];
	if (!Dest || NumLayers <= 0) return Composite(params);
	if (NumLayers > SKIN_COMPOSITE_MAX_LAYERS) NumLayers = SKIN_COMPOSITE_MAX_LAYERS;

	AnySizeSkinCompositeLayerBackup Backup[SKIN_COMPOSITE_MAX_LAYERS] = {};
	for (int l = 0; l < NumLayers; l++)
	{
		DWORD* Layer = params + SKIN_COMPOSITE_PARAMS_LAYERS + l * VINYL_LAYER_SIZE;
		Backup[l].Hash = Layer[VINYL_LAYER_HASH];
		if (!Layer[VINYL_LAYER_HASH] || !AnySizeSkinComposite_IsOtherSize(Layer, Dest)) continue;

		if (AnySizeSkinComposite < 0)
		{
			Layer[VINYL_LAYER_HASH] = 0; // refused
			continue;
		}

		for (int i = 0; i < 2; i++)
		{
			int PixelsIndex = i ? VINYL_LAYER_MASK_PIXELS : VINYL_LAYER_PIXELS;
			void* Texture = (void*)Layer[i ? VINYL_LAYER_MASK_TEXTURE : VINYL_LAYER_TEXTURE];
			Backup[l].Original[i] = (void*)Layer[PixelsIndex];
			if (!Texture || !Backup[l].Original[i] || TextureInfo_SameSize(Texture, Dest)) continue;
			if (TextureInfo_CompressionType(Texture) != TextureInfo_CompressionType(Dest)) continue; // the game doesn't composite those either

			Backup[l].Scaled[i] = AnySizeComposite_Scale(Backup[l].Original[i], TextureInfo_SizeWidth(Texture), TextureInfo_SizeHeight(Texture),
				TextureInfo_SizeIs32Bit(Dest), TextureInfo_SizeWidth(Dest), TextureInfo_SizeHeight(Dest));
			if (Backup[l].Scaled[i]) Layer[PixelsIndex] = (DWORD)Backup[l].Scaled[i];
		}

		// Nothing to scale it with (a mixed format, or out of memory): refused rather than read past its end
		if (AnySizeSkinComposite_IsOtherSize(Layer, Dest)
			&& ((Layer[VINYL_LAYER_TEXTURE] && !TextureInfo_SameSize((void*)Layer[VINYL_LAYER_TEXTURE], Dest) && !Backup[l].Scaled[0])
				|| (Layer[VINYL_LAYER_MASK_TEXTURE] && !TextureInfo_SameSize((void*)Layer[VINYL_LAYER_MASK_TEXTURE], Dest) && !Backup[l].Scaled[1])))
			Layer[VINYL_LAYER_HASH] = 0;
	}

	int Result = Composite(params);

	for (int l = 0; l < NumLayers; l++)
	{
		DWORD* Layer = params + SKIN_COMPOSITE_PARAMS_LAYERS + l * VINYL_LAYER_SIZE;
		Layer[VINYL_LAYER_HASH] = Backup[l].Hash;
		for (int i = 0; i < 2; i++)
		{
			if (!Backup[l].Scaled[i]) continue;
			Layer[i ? VINYL_LAYER_MASK_PIXELS : VINYL_LAYER_PIXELS] = (DWORD)Backup[l].Original[i];
			free(Backup[l].Scaled[i]);
		}
	}
	return Result;
}

bool __cdecl CompositeSkin_IsTrunkPainted(CarPart* audio_part)
{
	return (audio_part->GroupNumber_UpgradeLevel >> 5) >= 3 || CarPart_IsPaintableAtAnyLevel(audio_part);
}

// 0x61D97C: CompositeSkin(RideInfo*), whether the trunk's swatch in the skin gets the trunk paint or the base one. ecx = trunk audio part
void __declspec(naked) CompositeSkin_TrunkSwatchCodeCave()
{
	_asm
	{
		pushad
		push ecx
		call CompositeSkin_IsTrunkPainted
		add esp, 4
		test al, al
		popad // leaves the flags alone
		jz BasePaint
		push 0x61D987
		retn

	BasePaint:
		push 0x61D9A0
		retn
	}
}

int CompositeSkin32_AnySize(DWORD* params)
{
	return AnySizeSkinComposite_Composite(params, CompositeSkin32_Game);
}

int CompositeSkin8_AnySize(DWORD* params)
{
	return AnySizeSkinComposite_Composite(params, CompositeSkin8_Game);
}

void CompositeRim(RideInfo* _RideInfo)
{
	// Front rim
	CompositeWheel_AnySize(_RideInfo, _RideInfo->mCompositeWheelHash, GetWheelTextureHash(_RideInfo, 0), GetWheelTextureMaskHash(_RideInfo, 0), CARSLOTID_PAINT_RIM);

	if (!RideInfo_HasSeparateRearRim(_RideInfo)) return;

	// Rear rim
	DWORD CompositeRearWheelHash = RideInfo_GetCompositeRearWheelHash(_RideInfo);
	if (CompositeRearWheelHash)
		CompositeWheel_AnySize(_RideInfo, CompositeRearWheelHash, GetWheelTextureHash(_RideInfo, 1), GetWheelTextureMaskHash(_RideInfo, 1), CARSLOTID_PAINT_RIM);

	// Front spinner is already handled in CompositeSpinner

	// Rear spinner
	if (RideInfo_HasSeparateRearSpinner(_RideInfo))
	{
		DWORD CompositeRearSpinnerHash = RideInfo_GetCompositeRearSpinnerHash(_RideInfo);
		if (CompositeRearSpinnerHash)
			CompositeWheel_AnySize(_RideInfo, CompositeRearSpinnerHash, GetSpinnerTextureHash(_RideInfo, 1), GetSpinnerTextureMaskHash(_RideInfo, 1), CARSLOTID_PAINT_SPINNER);
	}
}

int GetTempCarSkinTextures(DWORD* textures_to_load, int num_textures, int max_textures, RideInfo* ride)
{
	// Vinyls
	for (int i = 0; i < 4; ++i) // VINYL_LAYER0-3
	{
		DWORD* VinylPart = (DWORD*)ride->mPartsTable[CARSLOTID_VINYL_LAYER0 + i];
		if (VinylPart)
		{
			DWORD VinylLayerHash = GetVinylLayerHash_Game((DWORD*)ride, i);
			DWORD VinylLayerMaskHash = GetVinylLayerMaskHash_Game((DWORD*)ride, i);
			num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerHash);
			num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, VinylLayerMaskHash);
		}
	}

	// DOORLINE
	DWORD DoorlineTextureHash = GetDoorlineHash(ride);
	DWORD DoorlineTextureMaskHash = GetDoorlineMaskHash(ride);
	if (DoorlineTextureHash && DoorlineTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, DoorlineTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, DoorlineTextureMaskHash);
	}

	// HOOD_SPOILER
	/*
	DWORD HoodSpoilerTextureHash = GetHoodSpoilerTextureHash(ride);
	DWORD HoodSpoilerTextureMaskHash = GetHoodSpoilerTextureMaskHash(ride);
	if (HoodSpoilerTextureHash && HoodSpoilerTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, HoodSpoilerTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, HoodSpoilerTextureMaskHash);
	}
	*/

	// FRONT_WHEEL
	DWORD WheelTextureHash = GetWheelTextureHash(ride, 0);
	DWORD WheelTextureMaskHash = GetWheelTextureMaskHash(ride, 0);
	if (WheelTextureHash && WheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, WheelTextureMaskHash);
	}

	// REAR_WHEEL
	DWORD RearWheelTextureHash = GetWheelTextureHash(ride, 1);
	DWORD RearWheelTextureMaskHash = GetWheelTextureMaskHash(ride, 1);
	if (RearWheelTextureHash && RearWheelTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, RearWheelTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, RearWheelTextureMaskHash);

		//textures_to_load[180 - 87] = WheelTextureHash; // REAR WHEEL PAINT??
	}

	// SPINNER
	DWORD SpinnerTextureHash = GetSpinnerTextureHash(ride, 0);
	DWORD SpinnerTextureMaskHash = GetSpinnerTextureMaskHash(ride, 0);
	if (SpinnerTextureHash && SpinnerTextureMaskHash)
	{
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureHash);
		num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, SpinnerTextureMaskHash);
	}

	// REAR SPINNER
	if (RideInfo_HasSeparateRearSpinner(ride))
	{
		DWORD RearSpinnerTextureHash = GetSpinnerTextureHash(ride, 1);
		DWORD RearSpinnerTextureMaskHash = GetSpinnerTextureMaskHash(ride, 1);
		if (RearSpinnerTextureHash && RearSpinnerTextureMaskHash)
		{
			num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, RearSpinnerTextureHash);
			num_textures += UsedCarTextureAddToTable(textures_to_load, num_textures, max_textures, RearSpinnerTextureMaskHash);
		}
	}
	
	return num_textures;
}

// Changes the skin texture of a car that is already in the world. 0 = its own SKIN1
void CarRenderInfo_UpdateSkin(CarRenderInfo* car_render_info, DWORD SkinHash)
{
	UsedCarTextureInfo* Used = &car_render_info->mUsedTextureInfos;
	DWORD OldSkinHash = Used->ReplaceSkinHash;
	if (!SkinHash) SkinHash = Used->MappedSkinHash;
	if (SkinHash == OldSkinHash) return;

	Used->ReplaceSkinHash = Used->ReplaceGlobalHash = Used->ReplaceSpoilerHash = Used->ReplaceRoofScoopHash = SkinHash;

	for (int i = 0; i < 73; i++)
	{
		if (car_render_info->MasterReplacementTextureTable[i].hNewNameHash == OldSkinHash) ReplacementTextureTable_UpdateEntry(car_render_info->MasterReplacementTextureTable, i, SkinHash, 73);
		if (car_render_info->CarbonReplacementTextureTable[i].hNewNameHash == OldSkinHash) ReplacementTextureTable_UpdateEntry(car_render_info->CarbonReplacementTextureTable, i, SkinHash, 73);
		if (car_render_info->KitCarbonReplacementTextureTable[i].hNewNameHash == OldSkinHash) ReplacementTextureTable_UpdateEntry(car_render_info->KitCarbonReplacementTextureTable, i, SkinHash, 73);
	}
	for (int i = 0; i < 2; i++)
	{
		if (car_render_info->BrakeLeftReplacementTextureTable[i].hNewNameHash == OldSkinHash) ReplacementTextureTable_UpdateEntry(car_render_info->BrakeLeftReplacementTextureTable, i, SkinHash, 2);
		if (car_render_info->BrakeRightReplacementTextureTable[i].hNewNameHash == OldSkinHash) ReplacementTextureTable_UpdateEntry(car_render_info->BrakeRightReplacementTextureTable, i, SkinHash, 2);
	}
}

void GetUsedCarTextureInfo(UsedCarTextureInfo* info, RideInfo* ride_info, int front_end_only, int engine)
{
	// Return if invalid ride_info or car type index is out of bounds
	if ((int)ride_info->Type < 0 || (int)ride_info->Type >= CarCount)
	{
		memset(info, 0, sizeof(UsedCarTextureInfo));
		return;
	}

	char* CarTypeName = GetCarTypeName(ride_info->Type);
	int NumUsedCarTextures = 0;
	int NumTempUsedCarTextures = 0;

	bool IsInFE = *(int*)TheGameFlowManager == 3; // TheGameFlowManager->mCurrentState

	memset(info, 0, sizeof(UsedCarTextureInfo));

	char TextureNameBuf[64];

	sprintf(TextureNameBuf, "%s_SKIN1", CarTypeName); // SKIN1
	info->MappedSkinHash = bStringHash(TextureNameBuf);

	sprintf(TextureNameBuf, "%s_SKIN1B", CarTypeName); // SKIN1B
	info->MappedSkinBHash = bStringHash(TextureNameBuf);

	info->MappedGlobalHash = CT_bStringHash("GLOBAL_SKIN1"); // Global Skin1

	DWORD* Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_FRONT_WHEEL]; // Front wheel
	DWORD TextureHash = 0;
	
	if (Part)
	{
		TextureHash = CarPart_GetTextureName(Part);
		if (TextureHash)
		{
			info->MappedWheelHash = bStringHash2((char*)"_WHEEL", TextureHash);
		}
		else
		{
			sprintf(TextureNameBuf, "%s_TIRE", CarTypeName);
			info->MappedWheelHash = CarConfigs[ride_info->Type].Textures.TireInnerMask ? bStringHash(TextureNameBuf) : 0;
		}
		info->MappedSpinnerHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("SPINNER_TEXTURE"), 0);
	}
	else
	{
		info->MappedWheelHash = 0; // No front wheel
	}
	
	bool Composited = ride_info->mCompositeSkinHash != 0;
	DWORD CompositeRearWheelHash = (Composited && RideInfo_HasSeparateRearRim(ride_info)) ? RideInfo_GetCompositeRearWheelHash(ride_info) : 0;
	DWORD CompositeRearSpinnerHash = (Composited && RideInfo_HasSeparateRearSpinner(ride_info)) ? RideInfo_GetCompositeRearSpinnerHash(ride_info) : 0;

	info->MappedSpoilerHash = CT_bStringHash("SPOILER_SKIN"); // Spoiler
	info->MappedRoofScoopHash = CT_bStringHash("ROOF_SKIN"); // Roof scoop

	TextureHash = ride_info->mCompositeSkinHash; // Replace skin hashes
	if (TextureHash)
	{
		info->ReplaceSkinHash = TextureHash; // mCompositeSkinHash
		info->ReplaceWheelHash = ride_info->mCompositeWheelHash; // mCompositeWheelHash
		info->ReplaceSpinnerHash = ride_info->mCompositeSpinnerHash; // mCompositeSpinnerHash
		info->ReplaceSpoilerHash = TextureHash;
	}
	else // non-skinnable cars
	{
		//Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_BASE_PAINT]; // paint

		TextureHash = info->MappedSkinHash;
		info->ReplaceSkinHash = TextureHash;
		info->ReplaceSpoilerHash = TextureHash;
		info->ReplaceWheelHash = 0;
		info->ReplaceSpinnerHash = 0;
	}

	info->ReplaceRoofScoopHash = TextureHash;

	info->ReplaceSkinBHash = 0;
	info->ReplaceGlobalHash = info->ReplaceSkinHash;

	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceSkinHash); // Add replace skin hash
	if (!ride_info->mCompositeSkinHash && info->ReplaceSkinBHash) NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceSkinBHash);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceWheelHash); // Add replace wheel hash
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceSpinnerHash); // Add replace spinner hash
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, CompositeRearWheelHash); // Add replace rear wheel hash
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, CompositeRearSpinnerHash); // Add replace rear spinner hash

	NumTempUsedCarTextures = GetTempCarSkinTextures(info->TexturesToLoadTemp, NumTempUsedCarTextures, MaxTempTex, ride_info);

	sprintf(TextureNameBuf, "%s_SKIN2", CarTypeName); // SKIN2
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin2

	sprintf(TextureNameBuf, "%s_SKIN3", CarTypeName); // SKIN3
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin3

	sprintf(TextureNameBuf, "%s_SKIN4", CarTypeName); // SKIN4
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf)); // Add Skin4

	// The rest of the skins a traffic car can get
	CarTypeInfo* Info = &CarTypeInfoArray[ride_info->Type];
	if (StreamingTrafficCarManagerFix && !IsInFE && Info->IsTraffic())
	{
		for (int i = 0; i < Info->NumAvailableSkinNumbers && i < (int)sizeof(Info->AvailableSkinNumbers); i++)
		{
			sprintf(TextureNameBuf, "%s_SKIN%d", CarTypeName, Info->AvailableSkinNumbers[i]);
			NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));
		}
	}

	// Light textures
	sprintf(TextureNameBuf, "%s_KIT00_HEADLIGHT", CarTypeName); // Headlight texture prefix
	DWORD HLTex = bStringHash(TextureNameBuf);

	sprintf(TextureNameBuf, "%s_KIT00_BRAKELIGHT", CarTypeName); // Brakelight texture prefix
	DWORD BLTex = bStringHash(TextureNameBuf);

	bool OwnCentre = CarConfigs[ride_info->Type].Textures.CentreBrake;
	bool OwnReverse = CarConfigs[ride_info->Type].Textures.Reverse;

	DWORD CentreBLTex = BLTex;
	DWORD RevLTex = BLTex;

	sprintf(TextureNameBuf, "%s_CENTRE_BRAKELIGHT", CarTypeName); // Centre brakelight texture prefix
	CentreBLTex = bStringHash(TextureNameBuf);

	if (OwnReverse)
	{
		sprintf(TextureNameBuf, "%s_REVERSE", CarTypeName); // Reverse light texture prefix
		RevLTex = bStringHash(TextureNameBuf);
	}

	// Check texture name from attributes
	Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_HEADLIGHT]; // Headlights
	if (Part)
	{
		HLTex = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME"), HLTex); // TEXTURE_NAME
	}

	Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_BRAKELIGHT]; // Brakelights
	if (Part)
	{
		BLTex = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME"), BLTex);
		CentreBLTex = OwnCentre ? CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_CENTRE"), CentreBLTex) : CentreBLTex;
		RevLTex = OwnReverse ? CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_REVERSE"), RevLTex) : BLTex;
	}

	info->MappedLightHash[0] = CT_bStringHash("HEADLIGHT_LEFT");
	info->MappedLightHash[1] = CT_bStringHash("HEADLIGHT_RIGHT");
	info->MappedLightHash[5] = CT_bStringHash("HEADLIGHT_GLASS_LEFT");
	info->MappedLightHash[6] = CT_bStringHash("HEADLIGHT_GLASS_RIGHT");
	info->MappedLightHash[2] = CT_bStringHash("BRAKELIGHT_LEFT");
	info->MappedLightHash[3] = CT_bStringHash("BRAKELIGHT_RIGHT");
	info->MappedLightHash[4] = CT_bStringHash("BRAKELIGHT_CENTRE");
	info->MappedLightHash[7] = CT_bStringHash("BRAKELIGHT_GLASS_LEFT");
	info->MappedLightHash[8] = CT_bStringHash("BRAKELIGHT_GLASS_RIGHT");
	info->MappedLightHash[9] = CT_bStringHash("BRAKELIGHT_GLASS_CENTRE");
	//info->MappedLightHash[10] = CT_bStringHash("REVERSE_LIGHT"); // New dynamic name for reverse lights

	bool Onf = !IsInFE && CarConfigs[ride_info->Type].Textures.BrakelightOnfInGame;

	info->ReplaceHeadlightHash[0] = bStringHash2((char*)"_OFF", HLTex);
	info->ReplaceHeadlightHash[1] = CarConfigs[ride_info->Type].Textures.HeadlightOn ? bStringHash2((char*)"_ON", HLTex) : info->ReplaceHeadlightHash[0];
	info->ReplaceHeadlightHash[2] = CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_DAMAGE0", HLTex) : info->ReplaceHeadlightHash[0];
	info->ReplaceHeadlightGlassHash[0] = bStringHash2((char*)"_GLASS_OFF", HLTex);
	info->ReplaceHeadlightGlassHash[1] = CarConfigs[ride_info->Type].Textures.HeadlightOn ? bStringHash2((char*)"_GLASS_ON", HLTex) : info->ReplaceHeadlightGlassHash[0];
	info->ReplaceHeadlightGlassHash[2] = CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_GLASS_DAMAGE0", HLTex) : bStringHash("HEADLIGHT_GLASS_DAMAGE0");;
	info->ReplaceBrakelightHash[0] = bStringHash2(Onf ? (char*)"_ONF" : (char*)"_OFF", BLTex);
	info->ReplaceBrakelightHash[1] = CarConfigs[ride_info->Type].Textures.BrakelightOn ? bStringHash2((char*)"_ON", BLTex) : info->ReplaceBrakelightHash[0];
	info->ReplaceBrakelightHash[2] = CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_DAMAGE0", BLTex) : info->ReplaceBrakelightHash[0];
	info->ReplaceBrakelightGlassHash[0] = bStringHash2((char*)"_GLASS_OFF", BLTex);
	info->ReplaceBrakelightGlassHash[1] = CarConfigs[ride_info->Type].Textures.BrakelightOn ? bStringHash2((char*)"_GLASS_ON", BLTex) : info->ReplaceBrakelightGlassHash[0];
	info->ReplaceBrakelightGlassHash[2] = CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_GLASS_DAMAGE0", BLTex) : bStringHash("BRAKELIGHT_GLASS_DAMAGE0");
	info->ReplaceCentreBrakelightHash[0] = bStringHash2((char*)"_OFF", CentreBLTex);
	info->ReplaceCentreBrakelightHash[1] = CarConfigs[ride_info->Type].Textures.CentreBrakelightOn ? bStringHash2((char*)"_ON", CentreBLTex) : info->ReplaceCentreBrakelightHash[0];
	info->ReplaceCentreBrakelightHash[2] = CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_DAMAGE0", CentreBLTex) : info->ReplaceCentreBrakelightHash[0];
	info->ReplaceReverselightHash[0] = OwnReverse ? bStringHash2((char*)"_OFF", RevLTex) : 0;
	info->ReplaceReverselightHash[1] = OwnReverse ? (CarConfigs[ride_info->Type].Textures.ReverseOn ? bStringHash2((char*)"_ON", RevLTex) : info->ReplaceReverselightHash[0]) : 0;
	info->ReplaceReverselightHash[2] = OwnReverse ? (CarConfigs[ride_info->Type].Textures.DamageLights ? bStringHash2((char*)"_DAMAGE0", RevLTex) : info->ReplaceReverselightHash[0]) : 0;

	// Add light textures to the table
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightHash[2]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceHeadlightGlassHash[2]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightHash[2]);
	if (Onf) NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash2((char*)"_OFF", BLTex)); // fallback for a missing _ONF
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceBrakelightGlassHash[2]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceCentreBrakelightHash[0]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceCentreBrakelightHash[1]);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceCentreBrakelightHash[2]);
	
	if (OwnReverse)
	{
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[0]);
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[1]);
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, info->ReplaceReverselightHash[2]);
	}

	// Add other car textures
	sprintf(TextureNameBuf, "%s_MISC", CarTypeName); // MISC
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_INTERIOR", CarTypeName); // INTERIOR
	TextureHash = bStringHash(TextureNameBuf);
	Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_BASE]; // Interior
	if (Part)
	{
		TextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME"), TextureHash); // TEXTURE_NAME
	}
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	
	sprintf(TextureNameBuf, "%s_BADGING", CarTypeName); // BADGING
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedBadging = TextureHash;

	sprintf(TextureNameBuf, "%s_BADGING_EU", CarTypeName); // BADGING_EU
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_LICENSE_PLATE", CarTypeName); // LICENSE_PLATE
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedLicensePlateHash = TextureHash;

	sprintf(TextureNameBuf, "%s_SIDELIGHT", CarTypeName); // SIDELIGHT
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_DOOR_HANDLE", CarTypeName); // DOOR_HANDLE
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_LOGO", CarTypeName); // LOGO
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "AUDIO_SKIN");
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	char* ShadowSuffix = IsInFE || front_end_only ? (char*)"FE" : (char*)"IG";
	sprintf(TextureNameBuf, "%s_SHADOW%s", CarTypeName, ShadowSuffix); // SHADOWFE/IG
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->ShadowHash = TextureHash;

	sprintf(TextureNameBuf, "%s_NEON", CarTypeName); // NEON
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, bStringHash(TextureNameBuf));

	sprintf(TextureNameBuf, "%s_TIRE", CarTypeName); // TIRE
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedTireHash = TextureHash;

	sprintf(TextureNameBuf, "%s_RIM", CarTypeName); // RIM
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedRimHash = TextureHash;

	sprintf(TextureNameBuf, "%s_RIM_BLUR", CarTypeName); // RIM_BLUR
	TextureHash = bStringHash(TextureNameBuf);
	NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	info->MappedRimBlurHash = TextureHash;

	if (front_end_only || engine)
	{
		Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_ENGINE];
		TextureHash = Part ? CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME"), 0) : 0; // TEXTURE_NAME
		NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, TextureHash);
	}
	
	// Attachments
	DWORD srcTextureHash = 0;

	for (int i = 0; i < CARSLOTID_ATTACHMENT_MODEL_NUM; i++)
	{
		Part = (DWORD*)ride_info->mPartsTable[CARSLOTID_DAMAGE_FRONT + i];

		if (Part)
		{
			srcTextureHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("TEXTURE_NAME_OLD"), 0);
			TextureHash = CarPart_GetTextureName(Part);

			if (srcTextureHash && TextureHash)
			{
				UsedCarTextureReplace(info->TexturesToLoadPerm, NumUsedCarTextures, srcTextureHash, TextureHash); // Add replacement texture
			}
		}
	}

	// Load decals
	DWORD Size;
	DWORD Shape;
	DWORD DecalNameHash;

	int DecalSlot1 = CARSLOTID_DECAL_HOOD_TEX0;
	int DecalSlot8 = CARSLOTID_DECAL_HOOD_TEX7;

	for (int i = CARSLOTID_DECAL_MODEL_FIRST; i <= CARSLOTID_DECAL_MODEL_LAST; i++)
	{
		Part = (DWORD*)ride_info->mPartsTable[i]; // Decal dummy part
		if (Part)
		{
			Size = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("SIZE"), 0); // SIZE
			Shape = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("SHAPE"), 0); // SHAPE

			if (Shape && Size)
			{
				for (int j = DecalSlot1; j <= DecalSlot8; j++)
				{
					Part = (DWORD*)ride_info->mPartsTable[j]; // Decal texture part
					if (Part)
					{
						DecalNameHash = CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("NAME"), 0); // NAME

						if (DecalNameHash)
						{
							switch (Shape)
							{
							case CT_bStringHash("SQUARE"):
								DecalNameHash = bStringHash2((char*)"_SQUARE", DecalNameHash);
								break;
							case CT_bStringHash("RECT"):
								DecalNameHash = bStringHash2((char*)"_RECT", DecalNameHash);
								break;
							case CT_bStringHash("WIDE"):
								DecalNameHash = bStringHash2((char*)"_WIDE", DecalNameHash);
								break;
							}

							NumUsedCarTextures += UsedCarTextureAddToTable(info->TexturesToLoadPerm, NumUsedCarTextures, MaxPermTex, DecalNameHash);
						}
					}
				}
			}
		}

		DecalSlot1 += 8;
		DecalSlot8 += 8;
	}

	info->NumTexturesToLoadPerm = NumUsedCarTextures;
	info->NumTexturesToLoadTemp = NumTempUsedCarTextures;
}

// The light material a rim model's entry pointed to before any paint. eSolid::FixLightMaterialTable puts elGetLightMaterial(NameHash) there
// (DefaultLightMaterial when it isn't found), so that is the stock one. Cached, as elGetLightMaterial walks the whole list.
DWORD* (*elGetLightMaterial)(unsigned int NameHash) = (DWORD * (*)(unsigned int))0x48F6A0;
DWORD* CarRenderInfo_GetStockLightMaterial(unsigned int NameHash)
{
	static unsigned int cached_hashes[8];
	static DWORD* cached_materials[8];
	static int num_cached;

	for (int i = 0; i < num_cached; i++)
		if (cached_hashes[i] == NameHash) return cached_materials[i];

	DWORD* light_material = elGetLightMaterial(NameHash);
	if (light_material && num_cached < 8)
	{
		cached_hashes[num_cached] = NameHash;
		cached_materials[num_cached] = light_material;
		num_cached++;
	}

	return light_material;
}

#define STRINGHASH_MAGSILVER CT_bStringHash("MAGSILVER")
#define STRINGHASH_MAGCHROME CT_bStringHash("MAGCHROME")
#define STRINGHASH_MAGGUNMETAL CT_bStringHash("MAGGUNMETAL")

// Puts a rim paint on a rim or spinner model, both read MAGSILVER, MAGCHROME and MAGGUNMETAL as the game does.
// Rim and spinner models are shared between cars, and the game skips them when the car has no paint for them (material is null),
// so an unpainted one keeps the last painted car's material. With UnpaintedRimsUseStockMaterials, the stock materials go back on instead.
void CarRenderInfo_PaintRimModel(eModel* model, DWORD* material)
{
	if (!model) return;

	if (material)
	{
		model->ReplaceLightMaterial(STRINGHASH_MAGSILVER, (int)material);
		model->ReplaceLightMaterial(STRINGHASH_MAGCHROME, (int)material);
		model->ReplaceLightMaterial(STRINGHASH_MAGGUNMETAL, (int)material);
	}
	else if (UnpaintedRimsUseStockMaterials)
	{
		model->ReplaceLightMaterial(STRINGHASH_MAGSILVER, (int)CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGSILVER));
		model->ReplaceLightMaterial(STRINGHASH_MAGCHROME, (int)CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGCHROME));
		model->ReplaceLightMaterial(STRINGHASH_MAGGUNMETAL, (int)CarRenderInfo_GetStockLightMaterial(STRINGHASH_MAGGUNMETAL));
	}
}

void __cdecl CarRenderInfo_PaintRims(eModel* front, eModel* rear, DWORD* material)
{
	CarRenderInfo_PaintRimModel(front, material);
	if (rear != front) CarRenderInfo_PaintRimModel(rear, material);
}

// The original CarRenderInfo::Render's rim paint loop body (0x627774-0x62787A), run for piece 0 (rim, LightMaterial_WheelRim) and 1 (spinner, LightMaterial_Spinner).
// The game paints the front model twice and never the rear one, and skips unpainted models (see CarRenderInfo_PaintRimModel).
// [esp+0xD8] = &mCarPartModels[REAR_WHEEL][piece][lod] (front is 0x20 before it), eax = [esp+0xE0] = piece * 4,
// [esp+eax+0x190] / [esp+eax+0x178] = front / rear model per piece (read later by the wheel drawing), [esp+eax+0x1F0] = material per piece.
void __declspec(naked) CarRenderInfo_Render_PaintRimsCodeCave()
{
	_asm
	{
		pushad
		mov edx, dword ptr ds : [esp + 0x20 + 0xD8]
		mov ecx, dword ptr ds : [edx - 0x20] // front
		mov edx, dword ptr ds : [edx] // rear
		mov dword ptr ds : [esp + eax + 0x20 + 0x190], ecx
		mov dword ptr ds : [esp + eax + 0x20 + 0x178], edx
		mov ebx, dword ptr ds : [esp + eax + 0x20 + 0x1F0] // material
		push ebx
		push edx
		push ecx
		call CarRenderInfo_PaintRims
		add esp, 0xC
		popad // eax = piece * 4, as the loop's tail expects

		push 0x62787A
		retn
	}
}

// The original CarRenderInfo::RenderFast's rim paint loop (0x617940-0x6179FA). It runs twice without moving on, paints the front rim model
// with LightMaterial_WheelRim both times and never the rear one, and skips unpainted models. This runs it once for front and rear.
// [esp+0x68] = CarRenderInfo, [esp+0x108] = lod, [esp+0xB8] = LightMaterial_WheelRim, [esp+0x110] = rear model (read later), [esp+0x104] = loop counter.
// ebx = front model afterwards, as the game leaves it.
void __declspec(naked) CarRenderInfo_RenderFast_PaintRimsCodeCave()
{
	_asm
	{
		mov ecx, dword ptr ds : [esp + 0x68]
		mov eax, dword ptr ds : [esp + 0x108]
		mov ebx, dword ptr ds : [ecx + eax * 4 + 0x1B48] // mCarPartModels[FRONT_WHEEL][0][lod]
		mov eax, dword ptr ds : [ecx + eax * 4 + 0x1B68] // mCarPartModels[REAR_WHEEL][0][lod]
		mov dword ptr ds : [esp + 0x110], eax
		mov dword ptr ds : [esp + 0x104], 0 // the loop is done

		pushad
		push dword ptr ds : [esp + 0x20 + 0xB8]
		push eax
		push ebx
		call CarRenderInfo_PaintRims
		add esp, 0xC
		popad

		push 0x617A00
		retn
	}
}

// Light Flare Color Stuff

Color __fastcall CarRenderInfo_GetColor(CarRenderInfo* car_render_info, void* EDX_Unused, int CarSlotID, int ColorID, Color original, int AlphaType)
{
	Color color = 0;

	RideInfo* TheRideInfo = car_render_info->pRideInfo;

	if (TheRideInfo)
	{
		DWORD* Part = RideInfo_GetPart(TheRideInfo, CarSlotID); // BODY
		if (Part)
		{
			color.r = CarPart_GetAppliedAttributeUParam(Part, ColorHashes[ColorID][0], original.r) % 256;
			color.g = CarPart_GetAppliedAttributeUParam(Part, ColorHashes[ColorID][1], original.g) % 256;
			color.b = CarPart_GetAppliedAttributeUParam(Part, ColorHashes[ColorID][2], original.b) % 256;
			if (AlphaType) color.a = CarPart_GetAppliedAttributeUParam(Part, ColorHashes[ColorID][3], original.a) % (64 * AlphaType % 5);
		}
	}

	return color;
}

float cpr = 1.0f;
float cpb = 1.0f;
float cpw = 1.0f;
float copm = 12.0f;
float copt = 1.5f;
int copModulo = 19;
float copWhiteMul = 3.0f;
int counter_32323 = 0;
int counter_32327 = 0;
float flt_9B3504 = 0.2617994f;
float flt_9B0BD0 = 0.78539819f;

static injector::hook_back<void(*)(DWORD*, eLightFlare*, bMatrix4*, float, int, int, float, Color)> hb_eRenderLightFlare;
DWORD* _CarRenderInfo_Backup = 0;

void eRenderLightFlare_Hook(DWORD* view, eLightFlare* light_flare, bMatrix4* local_world, float intensity_scale, int a5, int a6, float a7, Color ColourOverRide, float sizescale)
{
	DWORD* CarRenderInfo = _CarRenderInfo_Backup;
	/*
	if (light_flare)
	{
		switch (light_flare->NameHash) // eLightFlare->NameHash
		{
		case CT_bStringHash("RIGHT_HEADLIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* RHeadlightPart = RideInfo_GetPart(ride, 40); // RIGHT_HEADLIGHT
					if (RHeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RHeadlightPart, bStringHash((char*)"RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RHeadlightPart, bStringHash((char*)"GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RHeadlightPart, bStringHash((char*)"BLUE"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_HEADLIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							DWORD* HeadlightPart = RideInfo_GetPart(ride, 31); // LEFT_HEADLIGHT
							if (HeadlightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"RED"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"GREEN"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"BLUE"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("CENTRE_HEADLIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* HeadlightPart = RideInfo_GetPart(ride, 31); // LEFT_HEADLIGHT
					if (HeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"DISPRED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"DISPGREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"DISPBLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("LEFT_HEADLIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* HeadlightPart = RideInfo_GetPart(ride, 31); // LEFT_HEADLIGHT
					if (HeadlightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(HeadlightPart, bStringHash((char*)"BLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("RIGHT_BRAKELIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* RBrakelightPart = RideInfo_GetPart(ride, 38); // RIGHT_BRAKELIGHT
					if (RBrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"BLUE"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_BRAKELIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							DWORD* BrakelightPart = RideInfo_GetPart(ride, 29); // LEFT_BRAKELIGHT
							if (BrakelightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"RED"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"GREEN"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"BLUE"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("CENTRE_BRAKELIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* BrakelightPart = RideInfo_GetPart(ride, 29); // LEFT_BRAKELIGHT
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"DISPRED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"DISPGREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"DISPBLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("LEFT_BRAKELIGHT"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* BrakelightPart = RideInfo_GetPart(ride, 29); // LEFT_BRAKELIGHT
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"RED"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"GREEN"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"BLUE"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("RIGHT_REVERSE"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* RBrakelightPart = RideInfo_GetPart(ride, 38); // RIGHT_BRAKELIGHT
					if (RBrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"RED2"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"GREEN2"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(RBrakelightPart, bStringHash((char*)"BLUE2"), 0) % 256;

						// If no color attribute is present, use the values from LEFT_BRAKELIGHT instead
						if (r == 0 && g == 0 && b == 0)
						{
							DWORD* BrakelightPart = RideInfo_GetPart(ride, 29); // LEFT_BRAKELIGHT
							if (BrakelightPart)
							{
								r = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"RED2"), 0) % 256;
								g = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"GREEN2"), 0) % 256;
								b = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"BLUE2"), 0) % 256;
							}
						}

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;

		case CT_bStringHash("LEFT_REVERSE"):
			if (CarRenderInfo)
			{
				RideInfo* ride = (RideInfo*)CarRenderInfo[33];
				if (ride)
				{
					DWORD* BrakelightPart = RideInfo_GetPart(ride, 29); // LEFT_BRAKELIGHT
					if (BrakelightPart)
					{
						int r = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"RED2"), 0) % 256;
						int g = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"GREEN2"), 0) % 256;
						int b = CarPart_GetAppliedAttributeIParam(BrakelightPart, bStringHash((char*)"BLUE2"), 0) % 256;

						// eLightFlare->ColourTint (normally unused in MW)
						light_flare->ColourTint = r + (g << 8) + (b << 16);
						ColourOverRide = light_flare->ColourTint;
					}
				}
			}
			break;
		}
	}
	*/
	// Call the original function
	hb_eRenderLightFlare.fun(view, light_flare, local_world, intensity_scale, a5, a6, a7, ColourOverRide);
}

// 0x6159DE
void __declspec(naked) CarRenderInfo_RenderFlaresOnCar_RenderLightFlareCodeCave()
{
	_asm
	{
		mov edi, dword ptr ds : [esp + 0x60] // CarRenderInfo
		mov _CarRenderInfo_Backup, edi
		call eRenderLightFlare_Hook

		push 0x6159E3
		retn
	}
}

float coplightflicker(float time, int offset)
{
	float a1; // [esp+0h] [ebp-4h]

	a1 = ((float)offset * copt + time) * copm + 1.5707964f;
	counter_32323 = (counter_32323 + 1) % copModulo;
	return bSin(a1);
}

float coplightflicker2(float time, int whichcolor, int flarecount)
{
	counter_32327 = (counter_32327 + 1) % copModulo;

	float Blink = bSin(6.2831855f / flt_9B3504 * time + 1.5707964f);
	Blink *= Blink;

	if (whichcolor == 2)
	{
		counter_32323 = (counter_32323 + 1) % copModulo;
		return bSin(((float)flarecount * copt + time) * copm + 1.5707964f) * Blink;
	}

	// 0 and 1 are half a cycle apart, so they take turns
	float Phase = whichcolor == 1 ? 3.1415927f : 0.0f;
	return bSin(6.2831855f / flt_9B0BD0 * time + Phase + 1.5707964f) <= 0.2f ? 0.0f : Blink;
}


float signalflicker(float time, float rate)
{
	return (fmod(time, rate) > (rate / 2.0f)) ? 1.0f : 0.0f;
}

int signalsequence(float time, float rate, int num)
{
	return floor(fmod(time, rate) / (rate / (num + 1)));
}

#define HEADLIGHT_DEFAULT_COLOUR 0x90AA90 // CarRenderInfo::UpdateCarParts uses this when there's no HEADLIGHT_BULB part
#define COLOUR_ATTRIBUTE_MISSING 0xFFFFFFFF

// Reads a part's colour attributes (ColorHashes[ColorID]) as 0x00BBGGRR. Returns false if it has none of them; a missing channel is 0, as in the game.
bool CarPart_GetColourAttributes(DWORD* part, int ColorID, DWORD* colour)
{
	if (!part) return false;

	bool Found = false;
	DWORD Channels[3];
	for (int i = 0; i < 3; i++)
	{
		Channels[i] = CarPart_GetAppliedAttributeUParam(part, ColorHashes[ColorID][i], COLOUR_ATTRIBUTE_MISSING);
		if (Channels[i] == COLOUR_ATTRIBUTE_MISSING) Channels[i] = 0;
		else Found = true;
	}

	if (Found) *colour = (Channels[0] % 256) | ((Channels[1] % 256) << 8) | ((Channels[2] % 256) << 16);
	return Found;
}

DWORD* FindPartWithLevel(int CarType, unsigned int slot_id, int upgrade_level); // RideInfo.h

// The part RideInfo_SetStockParts puts in a slot: the car's custom stock part ([StockParts]), else the slot's default one,
// else the first one of upgrade level 0. Vinyls and decals have none.
DWORD* RideInfo_GetStockPart(RideInfo* ride, int CarSlotID)
{
	int CarType = ride->Type;
	if (CarType < 0 || CarType >= CarCount) return nullptr;

	if (CarConfigs[CarType].StockParts.CustomStockParts && CarConfigs[CarType].StockParts.Parts[CarSlotID] != -1)
	{
		DWORD* Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarType, CarSlotID, CarConfigs[CarType].StockParts.Parts[CarSlotID], 0, -1);
		if (Part) return Part;
	}

	DWORD PartNameHash = 0;

	switch (CarSlotID)
	{
	case CARSLOTID_BASE_PAINT:
		PartNameHash = CarTypeInfoArray[CarType].DefaultBasePaint;
		break;
	case CARSLOTID_ROOF:
		PartNameHash = CT_bStringHash("ROOF_STYLE00");
		break;
	case CARSLOTID_NEON:
	case CARSLOTID_NEON_CABIN:
	case CARSLOTID_NEON_ENGINE:
	case CARSLOTID_NEON_TRUNK:
		PartNameHash = CT_bStringHash("NEON_NONE");
		break;
	case CARSLOTID_HUD_BACKING_COLOUR:
	case CARSLOTID_HUD_NEEDLE_COLOUR:
	case CARSLOTID_HUD_CHARACTER_COLOUR:
		PartNameHash = CT_bStringHash("WHITE");
		break;
	default:
		if ((CarSlotID >= CARSLOTID_VINYL_LAYER0 && CarSlotID <= CARSLOTID_VINYL_LAYER3)
			|| (CarSlotID >= CARSLOTID_DECAL_HOOD_TEX0 && CarSlotID <= CARSLOTID_DECAL_RIGHT_QUARTER_TEX7)) return nullptr;

		if (CarSlotID >= CARSLOTID_VINYL_COLOUR0_0 && CarSlotID <= CARSLOTID_VINYL_COLOUR3_3)
		{
			const DWORD DefaultVinylColorHashes[] = {
				CT_bStringHash("VINYL_L1_COLOR09"),
				CT_bStringHash("VINYL_L1_COLOR02"),
				CT_bStringHash("VINYL_L2_COLOR11"),
				CT_bStringHash("VINYL_L1_COLOR01")
			};
			PartNameHash = DefaultVinylColorHashes[(CarSlotID - CARSLOTID_VINYL_COLOUR0_0) % 4];
		}
		break;
	}

	if (PartNameHash)
	{
		DWORD* Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarType, CarSlotID, PartNameHash, 0, -1);
		if (!Part && CarSlotID == CARSLOTID_BASE_PAINT) // If the paint is invalid
			Part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, CarType, CarSlotID, CT_bStringHash("GLOSS_L1_COLOR01"), 0, -1);
		if (Part) return Part;
	}

	return FindPartWithLevel(CarType, CarSlotID, 0);
}

// Headlight colour for a side (0 left, 1 right, 2 centre). An installed HEADLIGHT_BULB with colour attributes overrides the headlights,
// but not the stock one: every car gets the stock bulb (RideInfo::SetStockParts), which would hide the headlight part's own colours.
// Otherwise the HEADLIGHT part's colour for that side (RED/GREEN/BLUE, RED2/GREEN2/BLUE2, DISPRED/DISPGREEN/DISPBLUE) is used,
// then its left one, then the stock bulb's colour, then the game's default bulb colour.
DWORD CarRenderInfo_GetHeadlightColour(CarRenderInfo* car_render_info, int side)
{
	DWORD Colour = HEADLIGHT_DEFAULT_COLOUR;
	RideInfo* ride = car_render_info->pRideInfo;
	if (!ride) return Colour;

	DWORD* Bulb = RideInfo_GetPart(ride, CARSLOTID_HEADLIGHT_BULB);
	bool StockBulb = Bulb && Bulb == RideInfo_GetStockPart(ride, CARSLOTID_HEADLIGHT_BULB);
	if (!StockBulb && CarPart_GetColourAttributes(Bulb, 0, &Colour)) return Colour;

	DWORD* Headlight = RideInfo_GetPart(ride, CARSLOTID_HEADLIGHT);
	if (CarPart_GetColourAttributes(Headlight, side, &Colour)) return Colour;
	if (side && CarPart_GetColourAttributes(Headlight, 0, &Colour)) return Colour;
	if (StockBulb && CarPart_GetColourAttributes(Bulb, 0, &Colour)) return Colour;

	return HEADLIGHT_DEFAULT_COLOUR;
}

// CarRenderInfo::RenderTextureHeadlights draws the headlight beam on the ground as one quad in the car's space (X forward, Y left).
// GC names: hOffX/hOffY is its centre, hRad0..3 the corner offsets.
#define hOffX (*(float*)0x8028CC)
#define hOffY (*(float*)0x8A1C4C)
#define hRad0x (*(float*)0x8028F4)
#define hRad0y (*(float*)0x8028FC)
#define hRad1x (*(float*)0x8028E4)
#define hRad1y (*(float*)0x8028EC)
#define hRad2x (*(float*)0x8028E8)
#define hRad2y (*(float*)0x8028F0)
#define hRad3x (*(float*)0x8028F8)
#define hRad3y (*(float*)0x802900)
#define pTextureInfo2PlayerHeadlight1 (*(DWORD**)0x8A1C28)

void(__thiscall* ePoly_ePoly)(void* poly) = (void(__thiscall*)(void*))0x5BB1C0;
void(__thiscall* eViewPlatInterface_RenderPoly)(DWORD* view, void* poly, DWORD* texture_info, bMatrix4* local_to_world, int flags, float z_bias) = (void(__thiscall*)(DWORD*, void*, DWORD*, bMatrix4*, int, float))0x5C7E80;

// Replaces the game's call in RenderCarsTexturedHeadlights (0x615616) without SingularLightGlow: same quad, but the right half takes the right headlight's colour and the left half the left one's.
// A broken headlight's corners get colour and alpha 0, so the beam fades out towards its side without a seam. With both broken, there's no beam.
void __fastcall CarRenderInfo_RenderTextureHeadlights(CarRenderInfo* car_render_info, void* EDX_Unused, DWORD* view, bMatrix4* l_w, unsigned int colour)
{
	if (l_w->v2.z < 0.707f) return; // car isn't upright

	DWORD RightColour = colour | 0x80000000, LeftColour = colour | 0x80000000;
	bool RightBroken = false, LeftBroken = false;
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra)
	{
		CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh on and broken lights from the Car
		int BrokenLights = extra->BrokenLights;
		RightBroken = (BrokenLights & LIGHT_RHEAD) != 0;
		LeftBroken = (BrokenLights & LIGHT_LHEAD) != 0;
		if (RightBroken && LeftBroken) return;

		RightColour = RightBroken ? 0 : extra->HeadlightColour[1] | 0x80000000;
		LeftColour = LeftBroken ? 0 : extra->HeadlightColour[0] | 0x80000000;
	}

	DWORD Poly[32]; // ePoly: 4 vertices (bVector4), 4 UVs, 4 colours, flags
	ePoly_ePoly(Poly);
	float* Vertex = (float*)Poly;

	Vertex[0] = -hRad0x + hOffX; Vertex[1] = -hRad0y + hOffY; Vertex[2] = 0.0f;   // rear right
	Vertex[4] = hRad1x + hOffX;  Vertex[5] = -hRad1y + hOffY; Vertex[6] = 0.0f;   // front right
	Vertex[8] = hRad2x + hOffX;  Vertex[9] = hRad2y + hOffY;  Vertex[10] = 0.0f;  // front left
	Vertex[12] = -hRad3x + hOffX; Vertex[13] = hRad3y + hOffY; Vertex[14] = 0.0f; // rear left

	Poly[24] = RightColour;
	Poly[25] = RightColour;
	Poly[26] = LeftColour;
	Poly[27] = LeftColour;

	eViewPlatInterface_RenderPoly(view, Poly, pTextureInfo2PlayerHeadlight1, l_w, 0, 0.0f);
}

DWORD ScaleColour(DWORD c, float scale);
DWORD NormalizeColor(DWORD c);

// SingularLightGlow: each headlight and brakelight casts its own glow on the road, with 1PLAYERHEADLIGHT1.
// The headlights' are the same size as the game's quad and as far in front of the light as the game's is on an average car
#define HEADLIGHT_BEAM_AVERAGE_MARKER_X 1.95f // LEFT/RIGHT_HEADLIGHT markers of the game's cars, metres from the car's centre
#define HEADLIGHT_BEAM_AVERAGE_MARKER_Y 0.6f
#define HEADLIGHT_BEAM_INTENSITY 0.62f // the beams overlap and add up, two of them are as bright as 2PLAYERHEADLIGHT1

// The brakelights' beams are smaller, and dimmer while not braking. Their colours are brightened to full first, as the flare tints are dim.
#define BRAKELIGHT_BEAM_SCALE 0.3f
#define BRAKELIGHT_BEAM_START -0.5f // metres behind the light, starts under the bumper so the brightest spot is right behind the car
#define BRAKELIGHT_BEAM_INTENSITY 0.565f // 144 of 255 while braking, 72 otherwise
#define BRAKELIGHT_BEAM_TAIL_INTENSITY 0.5f
#define REVERSELIGHT_BEAM_INTENSITY 0.565f // 144 of 255, added to the brakelight on the same side

struct CarLightBeamMarker
{
	int Count = 0;
	float X = 0.0f, Y = 0.0f, DirX = 0.0f, DirY = 0.0f;
};

// Average position and direction of the light markers on each side of the car (0 left, 1 right). Facing is 1 for lights in the front, -1 in the rear.
// They go by the side they're on, not by name: some of the game's cars have the same name on both sides (CORSA, SUV).
void CarRenderInfo_GetLightBeamMarkers(CarRenderInfo* car_render_info, DWORD left_hash, DWORD right_hash, float facing, CarLightBeamMarker* markers)
{
	for (eLightFlare* Flare = (eLightFlare*)car_render_info->LightFlareList.HeadNode.Next;
		(bNode*)Flare != &car_render_info->LightFlareList.HeadNode;
		Flare = (eLightFlare*)Flare->Next)
	{
		if (Flare->NameHash != left_hash && Flare->NameHash != right_hash) continue;
		CarLightBeamMarker& Marker = markers[Flare->PositionY > 0.0f ? 0 : 1];
		Marker.X += Flare->PositionX;
		Marker.Y += Flare->PositionY;
		Marker.DirX += Flare->DirectionX;
		Marker.DirY += Flare->DirectionY;
		Marker.Count++;
	}

	for (int Side = 0; Side < 2; Side++)
	{
		CarLightBeamMarker& Marker = markers[Side];
		if (!Marker.Count) continue;

		Marker.X /= Marker.Count;
		Marker.Y /= Marker.Count;
		float Length = sqrtf(Marker.DirX * Marker.DirX + Marker.DirY * Marker.DirY);
		if (Marker.DirX * facing > 0.0f && Length > 0.1f * Marker.Count)
		{
			Marker.DirX /= Length;
			Marker.DirY /= Length;
		}
		else // not facing away from the car
		{
			Marker.DirX = facing;
			Marker.DirY = 0.0f;
		}
	}
}

DWORD* GetLightBeamTextureInfo()
{
	static DWORD* TextureInfo = nullptr; // in GLOBALB, always loaded
	if (!TextureInfo) TextureInfo = (DWORD*)GetTextureInfo(CT_bStringHash("1PLAYERHEADLIGHT1"), 1, 0);
	return TextureInfo;
}

// Each glow is a grid laid on the road. The game's single quad is flat and only 10-20 cm above the road, so parts of it go under when the road isn't.
#define LIGHT_BEAM_CELL_SIZE 2.0f // metres
#define LIGHT_BEAM_MAX_ROWS 10 // along the beam
#define LIGHT_BEAM_MAX_COLUMNS 5
#define LIGHT_BEAM_LIFT 0.08f // metres above the road
#define LIGHT_BEAM_CAMERA_BIAS 0.1f // metres closer to the camera, about the same as the car shadows
#define LIGHT_BEAM_MAX_STEP 1.25f // metres, the road can't be this much higher or lower than expected from one row to the next

struct TopologyCoordinate
{
	char Data[0x314];
};
void(__thiscall* TopologyCoordinate_ct)(TopologyCoordinate* topology) = (void(__thiscall*)(TopologyCoordinate*))0x5E0B40;
void(__thiscall* TopologyCoordinate_dt)(TopologyCoordinate* topology) = (void(__thiscall*)(TopologyCoordinate*))0x5E0BF0;

struct LightBeamVertex // as eViewPlatInterface::Render (0x5C7E80) gives them to Direct3D
{
	float X, Y, Z;
	DWORD Colour; // 0xAARRGGBB
	float U, V;
	float Unused[2];
};

// Fills the vertices with a triangle list in world space, and returns how many there are. Start is how far in front of the light it begins, in metres.
int BuildLightBeam(LightBeamVertex* vertices, TopologyCoordinate* topology, const bVector3* camera, bMatrix4* l_w, const CarLightBeamMarker& marker, DWORD colour, float start, float scale)
{
	// rear right, front right, front left, rear left
	float CornerX[4] = { start, start + (hRad0x + hRad1x) * scale, start + (hRad3x + hRad2x) * scale, start };
	float CornerY[4] = { -hRad0y * scale, -hRad1y * scale, hRad2y * scale, hRad3y * scale };
	DWORD Colour = (colour & 0xFF00FF00) | (colour & 0xFF) << 16 | (colour >> 16 & 0xFF); // from 0xAABBGGRR

	int Rows = (int)ceilf((CornerX[1] - CornerX[0]) / LIGHT_BEAM_CELL_SIZE), Columns = (int)ceilf((CornerY[2] - CornerY[1]) / LIGHT_BEAM_CELL_SIZE);
	Rows = Rows < 1 ? 1 : Rows > LIGHT_BEAM_MAX_ROWS ? LIGHT_BEAM_MAX_ROWS : Rows;
	Columns = Columns < 1 ? 1 : Columns > LIGHT_BEAM_MAX_COLUMNS ? LIGHT_BEAM_MAX_COLUMNS : Columns;

	LightBeamVertex Grid[LIGHT_BEAM_MAX_ROWS + 1][LIGHT_BEAM_MAX_COLUMNS + 1];
	float Offset[LIGHT_BEAM_MAX_COLUMNS + 1] = {}; // from the car's plane to the road, in the previous row
	for (int Row = 0; Row <= Rows; Row++)
	{
		float U = (float)Row / Rows;
		for (int Column = 0; Column <= Columns; Column++)
		{
			float V = (float)Column / Columns;
			float X = (CornerX[0] * (1.0f - U) + CornerX[1] * U) * (1.0f - V) + (CornerX[3] * (1.0f - U) + CornerX[2] * U) * V;
			float Y = (CornerY[0] * (1.0f - U) + CornerY[1] * U) * (1.0f - V) + (CornerY[3] * (1.0f - U) + CornerY[2] * U) * V;
			float CarX = marker.X + X * marker.DirX - Y * marker.DirY;
			float CarY = marker.Y + X * marker.DirY + Y * marker.DirX;

			bVector3 Point;
			Point.x = l_w->v0.x * CarX + l_w->v1.x * CarY + l_w->v3.x;
			Point.y = l_w->v0.y * CarX + l_w->v1.y * CarY + l_w->v3.y;
			float PlaneZ = l_w->v0.z * CarX + l_w->v1.z * CarY + l_w->v3.z;
			Point.z = PlaneZ + Offset[Column];

			bool Valid = false;
			float Road = TopologyCoordinate_GetElevation(topology, &Point, nullptr, nullptr, &Valid);
			if (Valid && fabsf(Road - Point.z) < LIGHT_BEAM_MAX_STEP)
			{
				Point.z = Road;
				Offset[Column] = Road - PlaneZ;
			}
			Point.z += LIGHT_BEAM_LIFT;

			float Pull = 0.0f;
			if (camera)
			{
				float dx = camera->x - Point.x, dy = camera->y - Point.y, dz = camera->z - Point.z;
				float Distance = sqrtf(dx * dx + dy * dy + dz * dz);
				if (Distance > LIGHT_BEAM_CAMERA_BIAS * 2.0f) Pull = LIGHT_BEAM_CAMERA_BIAS / Distance;
				Point.x += dx * Pull;
				Point.y += dy * Pull;
				Point.z += dz * Pull;
			}
			Grid[Row][Column] = { Point.x, Point.y, Point.z, Colour, U, V, { 0.0f, 0.0f } };
		}
	}

	int Count = 0;
	for (int Row = 0; Row < Rows; Row++)
	{
		for (int Column = 0; Column < Columns; Column++)
		{
			const LightBeamVertex* Corners[4] = { &Grid[Row][Column], &Grid[Row + 1][Column], &Grid[Row + 1][Column + 1], &Grid[Row][Column + 1] };
			for (int i : { 0, 1, 2, 0, 2, 3 }) vertices[Count++] = *Corners[i];
		}
	}
	return Count;
}

#define currentRenderTarget (*(BYTE**)0x870848)
#define currentGraphicsEffect (*(BYTE**)0x870910)
#define currentGeometryVertexBuffer (*(DWORD*)0x87092C)
#define graphicsDevice (*(IDirect3DDevice9**)0x870974)
void(__cdecl* SetGraphicsTextureState)(DWORD* texture_info) = (void(__cdecl*)(DWORD*))0x5BCC30; // texture, alpha test and blending
void(__cdecl* SetGraphicsTransform)(bMatrix4* local_to_world, int view_id) = (void(__cdecl*)(bMatrix4*, int))0x5BDDE0;

// What eViewPlatInterface::Render (0x5C5580) does for an ePoly, with a triangle list
void RenderLightBeamVertices(DWORD* texture_info, LightBeamVertex* vertices, int count)
{
	SetGraphicsTextureState(texture_info);
	SetGraphicsTransform(eMathIdentityMatrix, *(int*)(currentRenderTarget + 4));

	void* Effect = *(void**)(currentGraphicsEffect + 0x20);
	DWORD* Methods = *(DWORD**)Effect;
	DWORD Texture = *(DWORD*)0x8708B4;
	if (Texture) ((HRESULT(__stdcall*)(void*, DWORD, DWORD))Methods[0xD0 / 4])(Effect, *(DWORD*)(*(BYTE**)(currentGraphicsEffect + 0x1C) + 0x1B4), Texture);
	if (!*(bool*)0x7FF05C) return;

	((HRESULT(__stdcall*)(void*))Methods[0x10C / 4])(Effect);
	currentGeometryVertexBuffer = 0;
	((HRESULT(__stdcall*)(void*, UINT))Methods[0x108 / 4])(Effect, 0);
	graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, count / 3, vertices, sizeof(LightBeamVertex));
	((HRESULT(__stdcall*)(void*))Methods[0x110 / 4])(Effect);
}

// DirectLightGlow: the glows are drawn straight on the road instead of its reflection, so they're as visible on dry roads.
// Always on with NFSU2CustomShaders, as its road shaders only show the reflection in puddles.
#define LIGHT_BEAM_DIRECT_INTENSITY (CustomShadersCompatibility ? 0.25f : 0.45f) // the road no longer dims them as it does its reflections. NFSU2CustomShaders' shader draws them brighter
#define EFFECT_WORLDNOFOG 7
#define graphicsEffects ((BYTE**)0x86EB28)
bool LightBeamsDirect = false; // drawing them on the road now

void RenderLightBeam(DWORD* view, TopologyCoordinate* topology, bMatrix4* l_w, DWORD* texture_info, const CarLightBeamMarker& marker, DWORD colour, float start, float scale, float intensity)
{
	static LightBeamVertex Vertices[LIGHT_BEAM_MAX_ROWS * LIGHT_BEAM_MAX_COLUMNS * 6];
	const bVector3* Camera = ((eView*)view)->pCamera ? (bVector3*)((BYTE*)((eView*)view)->pCamera + 0x40) : nullptr;
	if (LightBeamsDirect) intensity *= LIGHT_BEAM_DIRECT_INTENSITY * DirectLightGlowBrightness;
	int Count = BuildLightBeam(Vertices, topology, Camera, l_w, marker, ScaleColour(colour & 0xFFFFFF, intensity) | 0x80000000, start, scale);
	RenderLightBeamVertices(texture_info, Vertices, Count);
}

#define REAR_DYNAMIC_LIGHT_DEFAULT_COLOUR 0x000090 // CarLightColours[1]

// Colours (0x00BBGGRR) of the car's reverse lights on each side (0 left, 1 right), 0 without one. White when the part doesn't set one.
// They're looked up in the models, as the game's own flare list doesn't have them.
// Light marker's matrix on the car. Spoilers, roof scoops and aftermarket mirrors are drawn on a marker of the car (CarRenderInfo::Render),
// so with OFFSET_MARKERS, their light markers are relative to it instead of the car's origin.
bMatrix4 CarRenderInfo_GetLightMarkerMatrix(CarRenderInfo* car_render_info, int CarSlotID, int Piece, ePositionMarker* LightMarker)
{
	bMatrix4 Result = LightMarker->Matrix;

	ePositionMarker* PartMarker = 0;
	switch (CarSlotID)
	{
	case CARSLOTID_SPOILER:
		PartMarker = car_render_info->SpoilerPositionMarker;
		break;
	case CARSLOTID_ROOF:
		PartMarker = car_render_info->RoofScoopPositionMarker;
		break;
	case CARSLOTID_WING_MIRROR:
		PartMarker = Piece == 0 ? car_render_info->MirrorBodyLeftPositionMarker : car_render_info->MirrorBodyRightPositionMarker;
		break;
	}
	if (!PartMarker || !car_render_info->pRideInfo) return Result;

	CarPart* Part = (CarPart*)car_render_info->pRideInfo->mPartsTable[CarSlotID];
	if (!Part || !CarPart_GetAppliedAttributeUParam((DWORD*)Part, CT_bStringHash("OFFSET_MARKERS"), 0)) return Result;

	bMatrix4 PartMatrix = PartMarker->Matrix;
	if (CarSlotID == CARSLOTID_WING_MIRROR)
	{
		if (!(Part->GroupNumber_UpgradeLevel >> 5)) return Result; // stock mirrors aren't drawn on the markers
		if (Piece == 1) PartMatrix.v1.y = -PartMatrix.v1.y; // as they're drawn
	}
	Result.v3.w = 1.0f;
	eMulMatrix(&Result, &Result, &PartMatrix);
	return Result;
}

void CarRenderInfo_GetReverseLightColours(CarRenderInfo* car_render_info, bool own_colours, DWORD* colours)
{
	DWORD Left = 0, Right = 0;
	if (own_colours)
	{
		Left = (DWORD)CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 3, 0, 0).rgba & 0xFFFFFF;
		Right = (DWORD)CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 4, 0, 0).rgba & 0xFFFFFF;
	}
	if (!Left) Left = 0xFFFFFF;
	if (!Right) Right = Left;

	colours[0] = colours[1] = 0;
	for (int i = 0; i < CARSLOTID_MODEL_NUM * 2; i++)
	{
		DWORD* Model = (DWORD*)(&car_render_info->mCarPartModels[0][0][0])[i * 4]; // LOD A of all models
		if (!Model) continue;

		for (ePositionMarker* Marker = eModel_GetPositionMarker(Model, 0); Marker; Marker = eModel_GetPositionMarker(Model, Marker))
		{
			if (Marker->NameHash != CT_bStringHash("LEFT_REVERSE") && Marker->NameHash != CT_bStringHash("RIGHT_REVERSE")) continue;
			if (CarRenderInfo_GetLightMarkerMatrix(car_render_info, i / 2, i % 2, Marker).v3.y > car_render_info->PivotPosition.y) colours[0] = Left;
			else colours[1] = Right;
		}
	}
}

// Average markers and colours (0x00BBGGRR) of the light the brakelights cast on each side (0 left, 1 right), with the reverse light of that side mixed in
void CarRenderInfo_GetRearLightBeams(CarRenderInfo* car_render_info, CarLightBeamMarker* markers, DWORD* colours)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	int BrokenLights = extra ? extra->BrokenLights : 0;
	bool OwnColours = extra && !DisableLightFlareColors; // a colour for each light, otherwise the game's
	Car* TheCar = car_render_info->pCar;

	CarRenderInfo_GetLightBeamMarkers(car_render_info, CT_bStringHash("LEFT_BRAKELIGHT"), CT_bStringHash("RIGHT_BRAKELIGHT"), -1.0f, markers);
	bool Braking = *(bool*)ForceBrakelightsOn || (TheCar && TheCar->BrakelightsOn);
	float Intensity = BRAKELIGHT_BEAM_INTENSITY * (Braking ? 1.0f : BRAKELIGHT_BEAM_TAIL_INTENSITY);

	DWORD ReverseColour[2] = {};
	if (*(bool*)ForceReverselightsOn || (TheCar && TheCar->Gear == 0)) CarRenderInfo_GetReverseLightColours(car_render_info, OwnColours, ReverseColour);

	for (int Side = 0; Side < 2; Side++)
	{
		DWORD Brake = 0, Reverse = 0;
		if (!(BrokenLights & (Side == 0 ? LIGHT_LBRAKE : LIGHT_RBRAKE)))
			Brake = ScaleColour(NormalizeColor(OwnColours ? extra->BrakelightColour[Side] : REAR_DYNAMIC_LIGHT_DEFAULT_COLOUR), Intensity);
		if (!(BrokenLights & (Side == 0 ? LIGHT_LREVERSE : LIGHT_RREVERSE)))
			Reverse = ScaleColour(NormalizeColor(ReverseColour[Side]), REVERSELIGHT_BEAM_INTENSITY);

		colours[Side] = 0;
		for (int i = 0; i < 24; i += 8)
		{
			DWORD Channel = ((Brake >> i) & 0xFF) + ((Reverse >> i) & 0xFF);
			colours[Side] |= (Channel > 255 ? 255 : Channel) << i;
		}
	}
}

// Replaces the game's call in RenderCarsTexturedHeadlights (0x615616). Its headlights on check (0x615606) is taken out, so the brakelights also get here without them.
// Like their flares, the brakelights' beams are always on, brighter while braking. The game has no glow of its own for them.
void __fastcall CarRenderInfo_RenderSingularLightGlow(CarRenderInfo* car_render_info, void* EDX_Unused, DWORD* view, bMatrix4* l_w, unsigned int colour)
{
	if (DirectLightGlow && !LightBeamsDirect) return; // not in the reflection
	if (l_w->v2.z < 0.707f) return; // car isn't upright

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra) CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh broken lights from the Car
	int BrokenLights = extra ? extra->BrokenLights : 0;
	bool OwnColours = extra && !DisableLightFlareColors; // a colour for each light, otherwise the game's
	DWORD* TextureInfo = GetLightBeamTextureInfo();
	Car* TheCar = car_render_info->pCar;
	TopologyCoordinate Topology; // not the car's own, as the glows can reach into another section
	TopologyCoordinate_ct(&Topology);

	if (TheCar && TheCar->HeadlightsOn)
	{
		CarLightBeamMarker Markers[2];
		CarRenderInfo_GetLightBeamMarkers(car_render_info, CT_bStringHash("LEFT_HEADLIGHT"), CT_bStringHash("RIGHT_HEADLIGHT"), 1.0f, Markers);
		bool NoMarkers = !Markers[0].Count && !Markers[1].Count; // where they are on an average car then, as the game's glow doesn't require markers either

		for (int Side = 0; Side < 2; Side++)
		{
			if (BrokenLights & (Side == 0 ? LIGHT_LHEAD : LIGHT_RHEAD)) continue;
			if (NoMarkers)
			{
				Markers[Side].X = HEADLIGHT_BEAM_AVERAGE_MARKER_X;
				Markers[Side].Y = Side == 0 ? HEADLIGHT_BEAM_AVERAGE_MARKER_Y : -HEADLIGHT_BEAM_AVERAGE_MARKER_Y;
				Markers[Side].DirX = 1.0f;
			}
			else if (!Markers[Side].Count) continue;
			RenderLightBeam(view, &Topology, l_w, TextureInfo, Markers[Side], OwnColours ? extra->HeadlightColour[Side] : colour, hOffX - hRad0x - HEADLIGHT_BEAM_AVERAGE_MARKER_X, 1.0f, HEADLIGHT_BEAM_INTENSITY);
		}
	}

	CarLightBeamMarker Markers[2];
	DWORD Colours[2];
	CarRenderInfo_GetRearLightBeams(car_render_info, Markers, Colours);
	for (int Side = 0; Side < 2; Side++)
	{
		if (Markers[Side].Count && Colours[Side]) RenderLightBeam(view, &Topology, l_w, TextureInfo, Markers[Side], Colours[Side], BRAKELIGHT_BEAM_START, BRAKELIGHT_BEAM_SCALE, 1.0f);
	}
	TopologyCoordinate_dt(&Topology);
}

void(__cdecl* RenderCarsTexturedHeadlights)(DWORD* view) = (void(__cdecl*)(DWORD*))0x615490;
void(__cdecl* RenderCars_Game)(DWORD* view) = (void(__cdecl*)(DWORD*))0x6316D0;

// 0x5CB32A: eDisplayFrame, after the world and before the cars. Starts and ends the effect as the game does for RenderDebugTopology (0x5CB49B)
void RenderCars_LightBeams(DWORD* view)
{
	BYTE* Effect = graphicsEffects[EFFECT_WORLDNOFOG];
	DWORD* Methods = *(DWORD**)Effect;
	void* D3DEffect = *(void**)(Effect + 0x20);
	DWORD* D3DMethods = *(DWORD**)D3DEffect;
	UINT Passes;

	currentGraphicsEffect = Effect;
	((void(__thiscall*)(void*))Methods[1])(Effect);
	graphicsDevice->SetVertexDeclaration(*(IDirect3DVertexDeclaration9**)(Effect + 0x24));
	((HRESULT(__stdcall*)(void*, UINT*, DWORD))D3DMethods[0x104 / 4])(D3DEffect, &Passes, 0);

	LightBeamsDirect = true;
	RenderCarsTexturedHeadlights(view);
	LightBeamsDirect = false;

	((void(__thiscall*)(void*))Methods[2])(Effect);
	((HRESULT(__stdcall*)(void*))D3DMethods[0x114 / 4])(D3DEffect);
	currentGraphicsEffect = nullptr;
	graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

	RenderCars_Game(view);
}

#define BRAKELIGHT_TAIL_INTENSITY 0.85f // brakelight flare intensity when not braking

// Per-channel average of two 0x00BBGGRR colours
DWORD MixColours(DWORD a, DWORD b)
{
	return (((a & 0xFF) + (b & 0xFF)) / 2)
		| ((((a >> 8) & 0xFF) + ((b >> 8) & 0xFF)) / 2) << 8
		| ((((a >> 16) & 0xFF) + ((b >> 16) & 0xFF)) / 2) << 16;
}

// Scales a 0x00BBGGRR colour, clamping each channel to 255
DWORD ScaleColour(DWORD c, float scale)
{
	DWORD result = 0;
	for (int i = 0; i < 3; i++)
	{
		int Channel = (int)(((c >> (8 * i)) & 0xFF) * scale);
		if (Channel > 255) Channel = 255;
		result |= Channel << (8 * i);
	}
	return result;
}

// Colour of the light the headlights cast, like their flares: 0 when the headlights are off.
// With one side broken, the working side's colour: the projected headlight then moves in front of that side (eUpdateHeadlightCamera_CreateLookAtMatrix).
DWORD CarRenderInfo_GetCastHeadlightColour(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return car_render_info->HeadlightBulbColour;

	Car* TheCar = car_render_info->pCar;
	if (!*(bool*)ForceHeadlightsOn && !(TheCar && TheCar->HeadlightsOn)) return 0;

	CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh broken lights from the Car
	int BrokenLights = extra->BrokenLights;
	bool LeftBroken = (BrokenLights & LIGHT_LHEAD) != 0, RightBroken = (BrokenLights & LIGHT_RHEAD) != 0;
	if (LeftBroken && RightBroken) return 0;
	if (LeftBroken) return extra->HeadlightColour[1];
	if (RightBroken) return extra->HeadlightColour[0];
	return MixColours(extra->HeadlightColour[0], extra->HeadlightColour[1]);
}

// Colour of the light the brakelights cast, like their flares: tail light brightness, brighter while braking, a broken side adds nothing.
DWORD CarRenderInfo_GetCastBrakelightColour(CarRenderInfo* car_render_info)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return REAR_DYNAMIC_LIGHT_DEFAULT_COLOUR;

	Car* TheCar = car_render_info->pCar;
	CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh broken lights from the Car
	int BrokenLights = extra->BrokenLights;
	DWORD Left = (BrokenLights & LIGHT_LBRAKE) ? 0 : extra->BrakelightColour[0];
	DWORD Right = (BrokenLights & LIGHT_RBRAKE) ? 0 : extra->BrakelightColour[1];
	DWORD Colour = MixColours(Left, Right);

	if (*(bool*)ForceBrakelightsOn || (TheCar && TheCar->BrakelightsOn)) Colour = ScaleColour(Colour, 1.0f / BRAKELIGHT_TAIL_INTENSITY);
	return Colour;
}

// The car's dynamic lights (eDynamicLightPack "Car Lights" at CRI +0x1F88) light the cars around it, not the road.
// Pack: +0x28 enabled, +0x2C/+0x30 light list head (next/prev), +0x34 the game's lights (lastlight of them, 0x68 bytes each).
// Light: +0x00/+0x04 list node, +0x0C type (2 point, 3 spot), +0x0F enabled, +0x14 colour (0x00BBGGRR), +0x18 world position,
// +0x24 range, +0x28 direction (spot), +0x38 fade start, +0x3C cone angle (spot), +0x40 falloff. Fades out from fade start to range (squared distance).
#define CARLIGHTS_LIST_NEXT 0x2C
#define CARLIGHTS_LIST_PREV 0x30
#define CARLIGHTS_LIGHTS 0x34
#define DYNAMIC_LIGHT_SIZE 0x68

#define COP_DYNAMIC_LIGHT_RANGE 30.0f // between the game's rear (10) and headlight (90) lights
#define COP_DYNAMIC_LIGHT_FALLOFF 10.0f // like the game's car lights

#define lastlight (*(unsigned int*)0x802948)

// Brightens a 0x00BBGGRR colour until its brightest channel is 255, so the dim flare tints light as strongly as their hue allows
DWORD NormalizeColor(DWORD c)
{
	DWORD Max = 0;
	for (int i = 0; i < 3; i++) if (((c >> (8 * i)) & 0xFF) > Max) Max = (c >> (8 * i)) & 0xFF;
	return Max ? ScaleColour(c, 255.0f / Max) : 0;
}

// Links the car's cop light groups into its light pack as point lights, after the game sets its own lights up (Car::InitRenderInfo, 0x63A5F8)
void(__thiscall* CarRenderInfo_InitCarDynamicLights_Game)(CarRenderInfo* car_render_info, Car* car) = (void(__thiscall*)(CarRenderInfo*, Car*))0x61B2E0;
void __fastcall CarRenderInfo_InitCarDynamicLights(CarRenderInfo* car_render_info, void* EDX_Unused, Car* car)
{
	CarRenderInfo_InitCarDynamicLights_Game(car_render_info, car);

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra || extra->CopLightsLinked) return;

	BYTE* Pack = (BYTE*)car_render_info->CarLights;
	for (int i = 0; i < 4; i++)
	{
		if (!extra->CopLightColour[i]) continue;

		BYTE* Light = extra->CopLights[i];
		memset(Light, 0, DYNAMIC_LIGHT_SIZE);

		// Append to the pack's light list, as the game does
		BYTE* Prev = *(BYTE**)(Pack + CARLIGHTS_LIST_PREV);
		*(BYTE**)Prev = Light;
		*(BYTE**)(Pack + CARLIGHTS_LIST_PREV) = Light;
		*(BYTE**)(Light + 0x04) = Prev;
		*(BYTE**)(Light + 0x00) = Pack + CARLIGHTS_LIST_NEXT;

		Light[0x0C] = 2; // point light, cop lights shine all around
		Light[0x0D] = 2;
		Light[0x0F] = 1; // enabled
		*(float*)(Light + 0x24) = COP_DYNAMIC_LIGHT_RANGE;
		*(float*)(Light + 0x40) = COP_DYNAMIC_LIGHT_FALLOFF;
		// colour and position are set every frame in CarRenderInfo_UpdateCarDynamicLights
	}
	extra->CopLightsLinked = true;
}

// Unlinks the cop lights before the game takes its own lights out (Car::CloseRenderInfo, 0x63A61B)
void(__thiscall* CarRenderInfo_CloseCarDynamicLights_Game)(CarRenderInfo* car_render_info, Car* car) = (void(__thiscall*)(CarRenderInfo*, Car*))0x61B290;
void __fastcall CarRenderInfo_CloseCarDynamicLights(CarRenderInfo* car_render_info, void* EDX_Unused, Car* car)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra && extra->CopLightsLinked)
	{
		for (int i = 0; i < 4; i++)
		{
			if (!extra->CopLightColour[i]) continue;

			BYTE* Light = extra->CopLights[i];
			BYTE* Next = *(BYTE**)(Light + 0x00);
			BYTE* Prev = *(BYTE**)(Light + 0x04);
			*(BYTE**)Prev = Next;
			*(BYTE**)(Next + 0x04) = Prev;
		}
		extra->CopLightsLinked = false;
	}

	CarRenderInfo_CloseCarDynamicLights_Game(car_render_info, car);
}

// Cop light group brightness, like its flares in CarRenderInfo_RenderFlaresOnCar (on state, damage, blink)
float CarRenderInfo_GetCopLightIntensity(CarRenderInfo* car_render_info, int group, float time)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (group == 3) return 1.0f; // orange is always lit, like its flares

	int LightID = group == 0 ? LIGHT_COPRED : group == 1 ? LIGHT_COPBLUE : LIGHT_COPWHITE;
	if (!(extra->OnLights & LightID) || (extra->BrokenLights & LightID)) return 0.0f;

	float Intensity;
	if (group == 2) Intensity = bSin(coplightflicker2(time, 2, 0) * cpw * copWhiteMul);
	else Intensity = coplightflicker2(time, extra->CopLightPhase[group], 0) * (group == 0 ? cpr : cpb);

	if (Intensity < 0.0f) Intensity = 0.0f;
	if (Intensity > 1.0f) Intensity = 1.0f;
	return Intensity;
}

// Replaces the game's calls in RenderCars (0x6317DF, 0x631979): the car's headlight (0) and rear (1) dynamic lights take their flares' colours, on state and damage,
// and the cop light groups follow their flares.
void(__thiscall* CarRenderInfo_UpdateCarDynamicLights_Game)(CarRenderInfo* car_render_info, Car* car) = (void(__thiscall*)(CarRenderInfo*, Car*))0x60F550;
void __fastcall CarRenderInfo_UpdateCarDynamicLights(CarRenderInfo* car_render_info, void* EDX_Unused, Car* car)
{
	CarRenderInfo_UpdateCarDynamicLights_Game(car_render_info, car);

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (!extra) return;

	BYTE* Lights = (BYTE*)car_render_info->CarLights + CARLIGHTS_LIGHTS;
	if (lastlight > 0) *(DWORD*)(Lights + 0x14) = CarRenderInfo_GetCastHeadlightColour(car_render_info);
	if (lastlight > 1) *(DWORD*)(Lights + DYNAMIC_LIGHT_SIZE + 0x14) = CarRenderInfo_GetCastBrakelightColour(car_render_info);

	if (!extra->CopLightsLinked || lastlight == 0) return;

	CarRenderInfo_SetLightState(car_render_info, ForceLightFlaresOn, true); // as RenderFlaresOnCar does
	CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh broken lights from the Car
	float time = extra->TimeBaseStart + *(float*)0x7FB718; // WorldTimeSeconds + start offset, as the flares use

	for (int i = 0; i < 4; i++)
	{
		if (!extra->CopLightColour[i]) continue;

		BYTE* Light = extra->CopLights[i];
		memcpy(Light + 0x18, Lights + 0x18, 12); // at the car's centre, like the game's headlight (offset 0)
		*(DWORD*)(Light + 0x14) = ScaleColour(NormalizeColor(extra->CopLightColour[i]), CarRenderInfo_GetCopLightIntensity(car_render_info, i, time));
	}
}

// Replaces the game's call in the road shader's projected headlight setup (0x5BDC20). Only player 1's car is projected.
DWORD GetHeadLightColour(Car* car)
{
	CarRenderInfo* car_render_info = car ? *(CarRenderInfo**)((BYTE*)car + 0x554) : nullptr;
	return car_render_info ? CarRenderInfo_GetCastHeadlightColour(car_render_info) : 0;
}

// The projected headlight is one projection from a camera in front of player 1's car (eUpdateHeadlightCamera 0x5C2AE0, view 9),
// so it can't drop one side. With one headlight broken, the camera moves sideways in front of the working one instead,
// and GetHeadLightColour gives that side's colour, so the glow looks like the one light that's left.
#define HEADLIGHT_PROJECTOR_SIDE_OFFSET 0.65f // metres, about half a car's track
int(*eCreateLookAtMatrix)(bMatrix4* matrix, bVector3* eye, bVector3* target, bVector3* up) = (int(*)(bMatrix4*, bVector3*, bVector3*, bVector3*))0x5BA9A0;

// -1 when only the left headlight works, 1 when only the right one does, 0 otherwise (also with no player car)
int HeadlightProjector_GetWorkingSide()
{
	DWORD* Player1 = Player_pPlayersByIndex[0];
	Car* TheCar = Player1 ? *(Car**)((BYTE*)Player1 + 4) : nullptr;
	CarRenderInfo* car_render_info = TheCar ? *(CarRenderInfo**)((BYTE*)TheCar + 0x554) : nullptr;
	CarRenderInfoExtra* extra = car_render_info ? CarRenderInfo_GetExtra(car_render_info) : nullptr;
	if (!extra) return 0;

	CarRenderInfo_SetLightState(car_render_info, -1, true); // refresh broken lights from the Car
	bool LeftBroken = (extra->BrokenLights & LIGHT_LHEAD) != 0, RightBroken = (extra->BrokenLights & LIGHT_RHEAD) != 0;
	if (LeftBroken == RightBroken) return 0;
	return LeftBroken ? 1 : -1;
}

// 0x5C2E58: eUpdateHeadlightCamera
int eUpdateHeadlightCamera_CreateLookAtMatrix(bMatrix4* matrix, bVector3* eye, bVector3* target, bVector3* up)
{
	int WorkingSide = HeadlightProjector_GetWorkingSide();
	if (!WorkingSide) return eCreateLookAtMatrix(matrix, eye, target, up);

	float fx = target->x - eye->x, fy = target->y - eye->y;
	float Length = sqrtf(fx * fx + fy * fy);
	if (Length < 0.0001f) return eCreateLookAtMatrix(matrix, eye, target, up);

	// The car's left, flat: up x forward. Positive offsets go to the left.
	float lx = -fy / Length, ly = fx / Length;
	float Offset = WorkingSide < 0 ? HEADLIGHT_PROJECTOR_SIDE_OFFSET : -HEADLIGHT_PROJECTOR_SIDE_OFFSET;

	bVector3 Eye = *eye, Target = *target;
	Eye.x += lx * Offset; Eye.y += ly * Offset;
	Target.x += lx * Offset; Target.y += ly * Offset;
	return eCreateLookAtMatrix(matrix, &Eye, &Target, up);
}

void __fastcall CarRenderInfo_CreateCarLightFlares(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	DWORD* Model;
	ePositionMarker* Marker;
	bMatrix4 MarkerMatrix;
	eLightFlare* Flare, *Last;
	int FlareType = 0;
	bool CopFlare = false;
	int CopGroup = -1; // dynamic light group: 0 red, 1 blue, 2 white, 3 orange
	int CopPhase = 0; // coplightflicker2 colour index the flare uses
	Color FlareTint = 0;

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);

	extra->TimeBaseStart = bRandomF(1.0f); // Random start time offset

	// Headlight colours, for the flares and the ground beam. The game's single colour (dynamic light, projected headlight) gets the left and right average.
	for (int i = 0; i < 3; i++) extra->HeadlightColour[i] = CarRenderInfo_GetHeadlightColour(car_render_info, i);

	// Brakelight colours, like the brakelight flares' tints (right falls back to left), for the rear dynamic light. Without one, the game's red.
	extra->BrakelightColour[0] = (DWORD)CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 0, 0, 0).rgba & 0xFFFFFF;
	extra->BrakelightColour[1] = (DWORD)CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 1, 0, 0).rgba & 0xFFFFFF;
	if (!extra->BrakelightColour[1]) extra->BrakelightColour[1] = extra->BrakelightColour[0];
	for (int i = 0; i < 2; i++) if (!extra->BrakelightColour[i]) extra->BrakelightColour[i] = REAR_DYNAMIC_LIGHT_DEFAULT_COLOUR;
	DWORD Left = extra->HeadlightColour[0], Right = extra->HeadlightColour[1];
	car_render_info->HeadlightBulbColour = ((Left & 0xFF) + (Right & 0xFF)) / 2
		| ((((Left >> 8) & 0xFF) + ((Right >> 8) & 0xFF)) / 2) << 8
		| ((((Left >> 16) & 0xFF) + ((Right >> 16) & 0xFF)) / 2) << 16;

	if (car_render_info->pCarTypeInfo) // CarTypeInfo
	{
		for (int i = CARSLOTID_MODEL_NUM * 2 - 1; i >= 0; i--) // 63 slots, 2 models for 4 LODs
		{
			Marker = 0;
			Model = (DWORD*)(&car_render_info->mCarPartModels[0][0][0])[i * 4]; // LOD A of all models

			if (Model)
			{
				Marker = eModel_GetPositionMarker(Model, Marker);
				do
				{
					if (!Marker) break; // No (more) markers

					CopFlare = false;
					CopGroup = -1;
					switch (Marker->NameHash)
					{
					case CT_bStringHash("CENTRE_HEADLIGHT"):
						FlareType = 0; // ELF_CAR_HEADLIGHT
						FlareTint = extra->HeadlightColour[2];
						break;
					case CT_bStringHash("RIGHT_HEADLIGHT"):
						FlareType = 0; // ELF_CAR_HEADLIGHT
						FlareTint = extra->HeadlightColour[1];
						break;
					case CT_bStringHash("LEFT_HEADLIGHT"):
						FlareType = 0; // ELF_CAR_HEADLIGHT
						FlareTint = extra->HeadlightColour[0];
						break;


					case CT_bStringHash("CENTRE_BRAKELIGHT"):
						FlareType = 1; // ELF_CAR_BRAKELIGHT
						FlareTint = CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 2, 0, 0);
						if (!FlareTint) goto _LeftBrakelight;
						break;
					case CT_bStringHash("RIGHT_BRAKELIGHT"):
						FlareType = 1; // ELF_CAR_BRAKELIGHT
						FlareTint = CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 1, 0, 0);
						if (!FlareTint) goto _LeftBrakelight;
						break;
					case CT_bStringHash("LEFT_BRAKELIGHT"):
						FlareType = 1; // ELF_CAR_BRAKELIGHT
					_LeftBrakelight:
						FlareTint = CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 0, 0, 0);
						break;


					case CT_bStringHash("RIGHT_REVERSE"):
						FlareType = 2; // ELF_CAR_REVERSELIGHT
						FlareTint = CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 4, 0, 0);
						if (!FlareTint) goto _LeftReverse;
						break;
					case CT_bStringHash("LEFT_REVERSE"):
						FlareType = 2; // ELF_CAR_REVERSELIGHT
					_LeftReverse:
						FlareTint = CarRenderInfo_GetColor(car_render_info, 0, CARSLOTID_BRAKELIGHT, 3, 0, 0);
						break;


					case CT_bStringHash("COPLIGHTRED"):
						FlareTint = 0x9300007F;
						FlareType = 4; // ELF_CAR_COPLIGHTRED
						CopFlare = true;
						CopGroup = 0;
						CopPhase = 0;
						break;

					case CT_bStringHash("COPLIGHTBLUE"):
						FlareTint = 0x937F0000;
						FlareType = 5; // ELF_CAR_COPLIGHTBLUE
						CopFlare = true;
						CopGroup = 1;
						CopPhase = 1;
						break;

					case CT_bStringHash("COPLIGHTWHITE"):
						FlareTint = 0x7F7F7F7F;
						FlareType = 6; // ELF_CAR_COPLIGHTWHITE
						CopFlare = true;
						CopGroup = 2;
						CopPhase = 2;
						break;

					case CT_bStringHash("COPLIGHTBRIGHTRED"):
						FlareTint = 0x660000AA;
						FlareType = 11; // small red in U2's flare table
						CopFlare = true;
						CopGroup = 0;
						CopPhase = 1;
						break;

					case CT_bStringHash("COPLIGHTBRIGHTBLUE"):
						FlareTint = 0x66870300;
						FlareType = 12; // small blue in U2's flare table
						CopFlare = true;
						CopGroup = 1;
						CopPhase = 0;
						break;

					case CT_bStringHash("COPLIGHTORANGE"):
						FlareTint = 0x662684FF;
						FlareType = 10; // small amber in U2's flare table
						CopFlare = true;
						CopGroup = 3;
						CopPhase = 0;
						break;


					case CT_bStringHash("FRONT_LEFT_SIGNAL"):
					case CT_bStringHash("FRONT_RIGHT_SIGNAL"):
					case CT_bStringHash("REAR_LEFT_SIGNAL"):
					case CT_bStringHash("REAR_RIGHT_SIGNAL"):
						FlareTint = 0x9300496D;
						FlareType = 10; // small amber in U2's flare table
						break;

					default:
						goto _NextMarker;
					}

					Flare = (eLightFlare*)j__malloc(0x30); // new flare
					if (!Flare) goto _NextMarker;

					Flare->NameHash = Marker->NameHash;
					Flare->Type = FlareType;
					Flare->ColourTint = FlareTint;

					// Cop lights are seen from every side; the signals share their small amber type, so this goes by marker, not type.
					Flare->Flags = CopFlare ? 2 : 4; // n-Directional : Uni-Directional

					// The first flare of each cop light group gives that group's dynamic light its colour and blink
					if (CopGroup >= 0 && !extra->CopLightColour[CopGroup])
					{
						extra->CopLightColour[CopGroup] = (DWORD)FlareTint.rgba & 0xFFFFFF;
						extra->CopLightPhase[CopGroup] = CopPhase;
					}

					MarkerMatrix = CarRenderInfo_GetLightMarkerMatrix(car_render_info, i / 2, i % 2, Marker);
					Flare->PositionX = MarkerMatrix.v3.x - car_render_info->PivotPosition.x;
					Flare->PositionY = MarkerMatrix.v3.y - car_render_info->PivotPosition.y;
					Flare->PositionZ = MarkerMatrix.v3.z - car_render_info->PivotPosition.z;
					Flare->ReflectPosZ = 0;
					Flare->DirectionX = MarkerMatrix.v2.x;
					Flare->DirectionY = MarkerMatrix.v2.y;
					Flare->DirectionZ = MarkerMatrix.v2.z;

					//Add to list
					Last = (eLightFlare*)car_render_info->LightFlareList.HeadNode.Prev;
					Last->Next = Flare;
					car_render_info->LightFlareList.HeadNode.Prev = Flare;
					Flare->Prev = Last;
					Flare->Next = (eLightFlare*)&car_render_info->LightFlareList.HeadNode;

				_NextMarker:
					Marker = eModel_GetPositionMarker(Model, Marker); // get next marker
				}
				while (Marker);
			}
		}
	}
}

bool gTWEAKER_NISLightEnabled = false;
float gTWEAKER_NISLightIntensity = 1.0f;
float gTWEAKER_NISLightPosX = 0.0f;
float gTWEAKER_NISLightPosY = 0.0f;
float gTWEAKER_NISLightPosZ = 0.0f;

bool RenderingCarFlareReflection = false;

// On the road, flares are streaks up to 10 times as tall as they're wide, with the light in the middle, so half of each one goes up the road, past the car.
// With LightFlareReflectionFix, they end on the road right below the light instead (1 = cars only, 2 = all flares).
void __stdcall eRenderLightFlare_RenderReflection(DWORD* view, eLightFlare* light_flare, bMatrix4* local_world, int type, BYTE* poly, DWORD* texture_info, bMatrix4* local_to_world, int flags, float z_bias)
{
	if (type != 2 || (LightFlareReflectionFix < 2 && !RenderingCarFlareReflection))
	{
		eViewPlatInterface_RenderPoly(view, poly, texture_info, local_to_world, flags, z_bias);
		return;
	}

	float(*Vertices)[4] = (float(*)[4])poly; // 0 and 1 are on one end of the streak, 3 and 2 on the other
	float(*UVs)[2] = (float(*)[2])(poly + 0x40);
	int Top = Vertices[3][2] > Vertices[0][2] ? 3 : 0;
	float Up[3], Length = 0.0f; // from the middle to the top
	for (int i = 0; i < 3; i++)
	{
		Up[i] = (Vertices[Top][i] - Vertices[3 - Top][i]) * 0.5f;
		Length += Up[i] * Up[i];
	}
	Length = sqrtf(Length);

	// The road is halfway between the light and its reflection
	float LightZ = light_flare->PositionX * local_world->v0.z + light_flare->PositionY * local_world->v1.z + light_flare->PositionZ * local_world->v2.z + local_world->v3.z;
	float Depth = (LightZ - light_flare->ReflectPosZ) * 0.5f;
	float Scale = Length > 0.0f ? Depth * (Up[2] / Length) / Length : 1.0f; // as tall as it looks from the camera
	if (Scale < 0.0f) Scale = 0.0f;
	if (Scale < 1.0f)
	{
		for (int Side = 0; Side < 2; Side++)
		{
			int End = Top == 0 ? Side : 3 - Side, OtherEnd = 3 - End;
			for (int i = 0; i < 3; i++) Vertices[End][i] -= Up[i] * (1.0f - Scale);
			for (int i = 0; i < 2; i++) UVs[End][i] += (UVs[OtherEnd][i] - UVs[End][i]) * 0.5f * (1.0f - Scale);
		}
	}
	eViewPlatInterface_RenderPoly(view, poly, texture_info, local_to_world, flags, z_bias);
}

// 0x491824 (eRenderLightFlare), replaces a thiscall with 5 arguments
void __declspec(naked) eRenderLightFlare_RenderPolyCodeCave()
{
	_asm
	{
		pop eax // return address
		push dword ptr ds : [ebp + 0x1C] // type
		push dword ptr ds : [ebp + 0x10] // local_world
		push dword ptr ds : [ebp + 0x0C] // light_flare
		push ecx // view
		push eax
		jmp eRenderLightFlare_RenderReflection
	}
}

// Height of the reflected car. Its body is mirrored under the road, but the game mirrors its flares around the car's origin, which is above the road.
float CarRenderInfo_GetReflectedCarZ(CarRenderInfo* car_render_info, bVector3* position, float up_z)
{
	Car* TheCar = car_render_info->pCar;
	if (!LightFlareReflectionFix || !TheCar) return position->z;

	bool Valid = false;
	float Road = TopologyCoordinate_GetElevation((void*)TheCar->mTopology, position, nullptr, nullptr, &Valid);
	float Result = Valid ? Road - (position->z - Road) : position->z;
	return Result - up_z * CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("REFLECTION_OFFSET"));
}

// The same fix in the game's own CarRenderInfo::RenderFlaresOnCar, with DisableLightFlareColors
CarRenderInfo* RenderLightFlareCarRenderInfo = nullptr;
void __cdecl CarRenderInfo_RenderFlaresOnCar_RenderLightFlare(DWORD* view, eLightFlare* light_flare, bMatrix4* local_world, float intensity_scale, int reflexion_action, int type, float reflection_override, DWORD colour)
{
	if (type == 2)
	{
		bVector3 Position;
		Position.x = local_world->v3.x;
		Position.y = local_world->v3.y;
		Position.z = local_world->v3.z;
		if (reflexion_action == 2) reflection_override += CarRenderInfo_GetReflectedCarZ(RenderLightFlareCarRenderInfo, &Position, local_world->v2.z) - Position.z;
		RenderingCarFlareReflection = RenderLightFlareCarRenderInfo->pCar != nullptr;
	}
	((int(__cdecl*)(DWORD*, eLightFlare*, bMatrix4*, float, int, int, float, DWORD))0x490920)(view, light_flare, local_world, intensity_scale, reflexion_action, type, reflection_override, colour);
	RenderingCarFlareReflection = false;
}

// 0x6159DE
void __declspec(naked) CarRenderInfo_RenderFlaresOnCar_RenderLightFlareReflectionCodeCave()
{
	_asm
	{
		mov eax, dword ptr ds : [esp + 0x44] // CarRenderInfo
		mov RenderLightFlareCarRenderInfo, eax
		jmp CarRenderInfo_RenderFlaresOnCar_RenderLightFlare
	}
}

void __fastcall CarRenderInfo_RenderFlaresOnCar(CarRenderInfo* car_render_info, void* EDX_Unused, DWORD* view, bVector3* position, bMatrix4* body_matrix, int force_light_state, int reflection, float scale)
{
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);

	float time = extra->TimeBaseStart + *(float*)0x7FB718; //WorldTimeSeconds + this->CarTimebaseStart
	bMatrix4* LocalWorld = eFrameMallocMatrix(1);

	Car* TheCar = car_render_info->pCar; // this

	if (LocalWorld)
	{
		bCopy(LocalWorld, body_matrix);
		LocalWorld->v3.x = position->x;
		LocalWorld->v3.y = position->y;
		LocalWorld->v3.z = position->z;
		LocalWorld->v3.w = 1.0f;

		// The flares follow the body kit's stance
		bMatrix4 CarWorld = *LocalWorld;
		bMatrix4 Stance;
		if (CarRenderInfo_GetBodyKitStance(car_render_info, &Stance)) eMulMatrix(LocalWorld, &Stance, LocalWorld);

		//if (reflection) CarRenderInfo_RenderTextureHeadlights_Hook(CarRenderInfo, 0, view, (float*)LocalWorld, 0);
		// Debug cop lights
		CarRenderInfo_SetLightState(car_render_info, ForceLightFlaresOn, true);

		RideInfo* ride = car_render_info->pRideInfo; // this->pRideInfo
		if (IsCop(ride->Type) && (extra->OnLights & LIGHT_COPRED) != 0)// UsageType = Cop && mOnLights = Cop Lights
			++view[21];

		// Check for US parking lights
		bool USParkingLights = 0;
		DWORD* HeadlightPart = RideInfo_GetPart(ride, CARSLOTID_HEADLIGHT);
		if (HeadlightPart) USParkingLights = CarPart_GetAppliedAttributeUParam(HeadlightPart, CT_bStringHash("US_PARKING_LIGHTS"), 0) != 0;

		int PixelSize = eView_GetPixelSize(view, position, 3.0f);

		if (eGetCurrentViewMode() == 3) PixelSize = (int)(PixelSize * *(float*)0x7A6700); // PLAYER1_RVM??

		if (PixelSize >= 4/*view[9]*/ && eView_GetVisibleState(view, &car_render_info->AABBMin, &car_render_info->AABBMax, LocalWorld)) // this->AABBMin, this->AABBMax
		{
			// define default intensity values
			float IntsLeftHeadlight = 0.0f;
			float IntsRightHeadlight = 0.0f;
			float IntsCentreHeadlight = 0.0f;
			float IntsLeftBrakelight = 0.85f;
			float IntsRightBrakelight = 0.85f;
			float IntsCentreBrakelight = 0.0f;

			/* // force hl on for non-traffic cars??
			if (!(TheCar && TheCar->pDriverInfo->DriverType == 3))
			{
				IntsLeftHeadlight = 1.0f;
				IntsRightHeadlight = 1.0f;
				IntsCentreHeadlight = 1.0f;
			}
			*/

			float IntsLeftReverse = 0.0f;
			float IntsRightReverse = 0.0f;
			float IntsCopRed = 0.0f;
			float IntsCopBlue = 0.0f;
			float IntsCopWhite = 0.0f;
			float IntsFrontLeftSignal = 0.0f;
			float IntsFrontRightSignal = 0.0f;
			float IntsRearLeftSignal = 0.0f;
			float IntsRearRightSignal = 0.0f;

			bool FlickerHeadlights = 0;

			if (*(bool*)ForceHeadlightsOn) force_light_state |= 1;
			if (*(bool*)ForceBrakelightsOn) force_light_state |= 2;
			if (*(bool*)ForceReverselightsOn) force_light_state |= 4;

			if ((force_light_state & FORCE_HEADLIGHTS_ON) || (TheCar && TheCar->HeadlightsOn))
			{
				IntsLeftHeadlight += 1.0f;
				IntsRightHeadlight = IntsLeftHeadlight;
				IntsCentreHeadlight = IntsLeftHeadlight;
			}
			else if (force_light_state & FORCE_HEADLIGHTS_OFF)
			{
				IntsLeftHeadlight = 0.0f;
				IntsRightHeadlight = 0.0f;
				IntsCentreHeadlight = 0.0f;
			}

			if (force_light_state & FORCE_BRAKELIGHTS_ON)
			{
				IntsLeftBrakelight += 1.0f;
				IntsRightBrakelight = IntsLeftBrakelight;
				IntsCentreBrakelight = 1.0f;
			}
			else if (TheCar && TheCar->BrakelightsOn)
			{
				IntsLeftBrakelight += 16.0f;
				IntsRightBrakelight = IntsLeftBrakelight;
				IntsCentreBrakelight = IntsLeftBrakelight * 0.5f;
			}
			else if (force_light_state & FORCE_BREAKLIGHTS_OFF)
			{
				IntsLeftBrakelight = 0.85f;
				IntsRightBrakelight = 0.85f;
				IntsCentreBrakelight = 0.0f;
			}

			if (force_light_state & FORCE_REVERSELIGHTS_ON)
			{
				IntsLeftReverse = 1.0f;
				IntsRightReverse = 1.0f;
			}
			else if (force_light_state & FORCE_REVERSELIGHTS_OFF)
			{
				IntsLeftReverse = 0.0f;
				IntsRightReverse = 0.0f;
			}

			CarRenderInfo_SetLightState(car_render_info, -1, true); // Read all (HL + BL) from Car struct and write into CRI first

			// evaluate on and broken lights
			DWORD OnLights = extra->OnLights;
			//if (ForceSignalsOn) OnLights += 0xF00;
			DWORD BrokenLights = extra->BrokenLights;

			
			// LIGHT_LHEAD
			if (OnLights & LIGHT_LHEAD) IntsLeftHeadlight = 1.0f;
			if (BrokenLights & LIGHT_LHEAD) IntsLeftHeadlight = 0.0f;

			// LIGHT_RHEAD
			if (OnLights & LIGHT_RHEAD) IntsRightHeadlight = 1.0f;
			if (BrokenLights & LIGHT_RHEAD) IntsRightHeadlight = 0.0f;

			// LIGHT_CHEAD
			if (OnLights & LIGHT_CHEAD) IntsCentreHeadlight = 1.0f;
			if (BrokenLights & LIGHT_CHEAD) IntsCentreHeadlight = 0.0f;

			// LIGHT_LBRAKE
			if (OnLights & LIGHT_LBRAKE) IntsLeftBrakelight += 16.0f;
			if (BrokenLights & LIGHT_LBRAKE) IntsLeftBrakelight = 0.0f;

			// LIGHT_RBRAKE
			if (OnLights & LIGHT_RBRAKE) IntsRightBrakelight += 16.0f;
			if (BrokenLights & LIGHT_RBRAKE) IntsRightBrakelight = 0.0f;

			// LIGHT_CBRAKE
			if (OnLights & LIGHT_CBRAKE) IntsCentreBrakelight = 16.5f;
			if (BrokenLights & LIGHT_CBRAKE) IntsCentreBrakelight = 0.0f;

			// LIGHT_LREVERSE
			if (OnLights & LIGHT_LREVERSE) IntsLeftReverse += 17.0f;
			if (BrokenLights & LIGHT_LREVERSE) IntsLeftReverse = 0.0f;

			// LIGHT_RREVERSE
			if (OnLights & LIGHT_RREVERSE) IntsRightReverse += 17.0f;
			if (BrokenLights & LIGHT_RREVERSE) IntsRightReverse = 0.0f;

			// LIGHT_LRSIGNAL
			if (OnLights & LIGHT_LRSIGNAL) IntsRearLeftSignal = 1.0f;
			if (BrokenLights & LIGHT_LRSIGNAL) IntsRearLeftSignal = 0.0f;

			// LIGHT_RRSIGNAL
			if (OnLights & LIGHT_RRSIGNAL) IntsRearRightSignal = 1.0f;
			if (BrokenLights & LIGHT_RRSIGNAL) IntsRearRightSignal = 0.0f;

			// LIGHT_LFSIGNAL
			if (OnLights & LIGHT_LFSIGNAL) IntsFrontLeftSignal = 1.0f;
			if (BrokenLights & LIGHT_LFSIGNAL) IntsFrontLeftSignal = 0.0f;

			// LIGHT_RFSIGNAL
			if (OnLights & LIGHT_RFSIGNAL) IntsFrontRightSignal = 1.0f;
			if (BrokenLights & LIGHT_RFSIGNAL) IntsFrontRightSignal = 0.0f;

			// LIGHT_COPRED
			if (OnLights & LIGHT_COPRED) IntsCopRed = cpr;
			if (BrokenLights & LIGHT_COPRED) IntsCopRed = 0.0f;

			// LIGHT_COPBLUE
			if (OnLights & LIGHT_COPBLUE) IntsCopBlue = cpb;
			if (BrokenLights & LIGHT_COPBLUE) IntsCopBlue = 0.0f;

			// LIGHT_COPWHITE
			if (OnLights & LIGHT_COPWHITE)
			{
				IntsCopWhite = cpw;
				FlickerHeadlights = 1;
			}
			if (BrokenLights & LIGHT_COPWHITE) IntsCopWhite = 0.0f;

			int flarecount = 0;
			float copflicker = coplightflicker(time, 0);
			float signalintensity = signalflicker(time, 0.7f);
			// Hyper-flash: with a signal bulb broken on a side, that side's other signals blink twice as fast, like in real life.
			float LeftSignalIntensity = (BrokenLights & LIGHT_LSIGNAL) ? signalflicker(time, 0.35f) : signalintensity;
			float RightSignalIntensity = (BrokenLights & LIGHT_RSIGNAL) ? signalflicker(time, 0.35f) : signalintensity;

			float IntensityScale = 0.0f;
			float ReflectionOverride = 0.0f;
			int ReflexionAction = 0;
			int hl = 0;
			int bl = 0;
			int v35 = 0;

			// Spoiler
			DWORD* SpoilerPart = RideInfo_GetPart(ride, CARSLOTID_SPOILER);
			if (SpoilerPart && ((CarPart*)SpoilerPart)->GroupNumber_UpgradeLevel >> 5 && RemoveCentreBrakeWithCustomSpoiler(ride->Type))
				IntsCentreBrakelight = 0.0;

			// Other stuff
			v35 = ride->PreviewPart ? ride->PreviewPart->PartID : 69;

			float ReflectedCarZ = reflection ? CarRenderInfo_GetReflectedCarZ(car_render_info, position, CarWorld.v2.z) : 0.0f;

			// Render
			for (eLightFlare* Flare = (eLightFlare*)car_render_info->LightFlareList.HeadNode.Next; //this->LightFlareList
				(bNode*)Flare != &car_render_info->LightFlareList.HeadNode;
				Flare = Flare->GetNext())
			{
				IntensityScale = 0.0f;
				ReflectionOverride = 0.0f;
				
				//if (IsTraffic(RideInfo[0]) && Flare->Type == 1) Flare->Type = 2; // ELF_CAR_TRAFFIC_BRAKELIGHT

				//if ((!(renderFlareFlags & 2) || Flare->Type == 1)
				//	&& (!(renderFlareFlags & 1) || Flare->Type - 5 <= 7))
				{
					switch (Flare->NameHash)
					{
					case CT_bStringHash("LEFT_HEADLIGHT"):
						IntensityScale = FlickerHeadlights ? copflicker * IntsLeftHeadlight : IntsLeftHeadlight;
						break;

					case CT_bStringHash("RIGHT_HEADLIGHT"):
						IntensityScale = FlickerHeadlights ? (1.0f - copflicker) * IntsRightHeadlight : IntsRightHeadlight;
						break;

					case CT_bStringHash("CENTRE_HEADLIGHT"):
						IntensityScale = IntsCentreHeadlight;
						break;

					case CT_bStringHash("LEFT_BRAKELIGHT"):
						IntensityScale = IntsLeftBrakelight;
						break;

					case CT_bStringHash("RIGHT_BRAKELIGHT"):
						IntensityScale = IntsRightBrakelight;
						break;

					case CT_bStringHash("CENTRE_BRAKELIGHT"):
						IntensityScale = IntsCentreBrakelight;
						break;

					case CT_bStringHash("LEFT_REVERSE"):
						IntensityScale = IntsLeftReverse;
						break;

					case CT_bStringHash("RIGHT_REVERSE"):
						IntensityScale = IntsRightReverse;
						break;

					case CT_bStringHash("FRONT_LEFT_SIGNAL"):
						IntensityScale = USParkingLights ? IntsLeftHeadlight : LeftSignalIntensity * IntsFrontLeftSignal;
						break;

					case CT_bStringHash("REAR_LEFT_SIGNAL"):
						IntensityScale = LeftSignalIntensity * IntsRearLeftSignal;
						break;

					case CT_bStringHash("FRONT_RIGHT_SIGNAL"):
						IntensityScale = USParkingLights ? IntsRightHeadlight : RightSignalIntensity * IntsFrontRightSignal;
						break;

					case CT_bStringHash("REAR_RIGHT_SIGNAL"):
						IntensityScale = RightSignalIntensity * IntsRearRightSignal;
						break;

					case CT_bStringHash("COPLIGHTRED"):
						IntensityScale = coplightflicker2(time, 0, flarecount) * IntsCopRed;
						break;

					case CT_bStringHash("COPLIGHTBRIGHTRED"):
						IntensityScale = coplightflicker2(time, 1, flarecount) * IntsCopRed;
						break;

					case CT_bStringHash("COPLIGHTBLUE"):
						IntensityScale = coplightflicker2(time, 1, flarecount) * IntsCopBlue;
						break;

					case CT_bStringHash("COPLIGHTBRIGHTBLUE"):
						IntensityScale = coplightflicker2(time, 0, flarecount) * IntsCopBlue;
						break;

					case CT_bStringHash("COPLIGHTWHITE"):
						IntensityScale = bSin(coplightflicker2(time, 2, flarecount) * IntsCopWhite * copWhiteMul);
						break;

					case CT_bStringHash("COPLIGHTORANGE"):
						IntensityScale = 1.0f;
						break;
					}

					if ((v35 == 15 && !bl) || (v35 != 14 || !hl))
					{
						if (IntensityScale > 0.0f)
						{
							if (IntensityScale > 1.0f) IntensityScale = 1.0f;
							if (scale != 0.0f) IntensityScale = IntensityScale * scale;

							if (reflection)
							{
								if (TheCar && TheCar->NumWheelsOnGround < 3)
								{
									ReflectionOverride = 0.0f;
									ReflexionAction = 1;
								}
								else
								{
									// The flare's place on the car with the stance, then mirrored
									float CarX = Flare->PositionX * Stance.v0.x + Flare->PositionZ * Stance.v2.x;
									float CarZ = Flare->PositionX * Stance.v0.z + Flare->PositionZ * Stance.v2.z + Stance.v3.z;
									ReflectionOverride = CarX * CarWorld.v0.z
										+ Flare->PositionY * CarWorld.v1.z
										+ -CarZ * CarWorld.v2.z
										+ ReflectedCarZ;
									ReflexionAction = 2;
								}
								RenderingCarFlareReflection = TheCar != nullptr;
								hb_eRenderLightFlare.fun(view, Flare, LocalWorld, IntensityScale, ReflexionAction, 2, ReflectionOverride, Flare->ColourTint);
								RenderingCarFlareReflection = false;
							}
							else
							{
								hb_eRenderLightFlare.fun(view, Flare, LocalWorld, IntensityScale, 0, 0/*renderFlareFlags & 1*/, 0.0f, Flare->ColourTint);
							}

							flarecount++;
						}
					}
				}
			}

			// Cop lights light the cars around them as dynamic lights (CarRenderInfo_UpdateCarDynamicLights).
		}
	}
}

enum CarbonFibreSource
{
	CARBONFIBRE_SOURCE_NONE = 0,
	CARBONFIBRE_SOURCE_BODY,  // CARSLOTID_KIT_CARBON, the (wide)body carbon
	CARBONFIBRE_SOURCE_HOOD,  // the hood part's CARBONFIBRE attribute (UpdateCarParts 0x634C46)
	CARBONFIBRE_SOURCE_TRUNK, // CARSLOTID_TRUNK_CARBON
	CARBONFIBRE_SOURCE_DOORS, // CARSLOTID_DOOR_CARBON (CFDoorsFix), else widebody + kit carbon
};

#define CARBONFIBRE_ABSENT 0xDEADBEEF

// The same "installed" test the game makes on the carbon slots: upgrade level (byte 5 >> 5) > 0
bool CarbonFibre_PartIsOn(DWORD* Part)
{
	return Part && ((((CarPart*)Part)->GroupNumber_UpgradeLevel >> 5) != 0);
}

bool CarbonFibre_SourceIsCarbon(RideInfo* ride, int Source)
{
	switch (Source)
	{
	case CARBONFIBRE_SOURCE_BODY:
		return CarbonFibre_PartIsOn((DWORD*)ride->mPartsTable[CARSLOTID_KIT_CARBON]);
	case CARBONFIBRE_SOURCE_HOOD:
	{
		DWORD* Hood = (DWORD*)ride->mPartsTable[CARSLOTID_HOOD];
		return Hood && CarPart_GetAppliedAttributeUParam(Hood, CT_bStringHash("CARBONFIBRE"), 0) != 0;
	}
	case CARBONFIBRE_SOURCE_TRUNK:
		return CarbonFibre_PartIsOn((DWORD*)ride->mPartsTable[CARSLOTID_TRUNK_CARBON]);
	case CARBONFIBRE_SOURCE_DOORS:
		if (CFDoorsFix) return CarbonFibre_PartIsOn((DWORD*)ride->mPartsTable[CARSLOTID_DOOR_CARBON]);
		return CarbonFibre_PartIsOn((DWORD*)ride->mPartsTable[CARSLOTID_WIDE_BODY])
			&& CarbonFibre_PartIsOn((DWORD*)ride->mPartsTable[CARSLOTID_KIT_CARBON]);
	}
	return false;
}

// Which part's carbon this slot follows: its part's CARBONFIBRE_<SOURCE>, else FENDER/QUARTER the body kit
int CarbonFibre_GetSource(RideInfo* ride, int CarSlotID)
{
	static const DWORD SourceAttributes[4] =
	{
		CT_bStringHash("CARBONFIBRE_BODY"),
		CT_bStringHash("CARBONFIBRE_HOOD"),
		CT_bStringHash("CARBONFIBRE_TRUNK"),
		CT_bStringHash("CARBONFIBRE_DOORS"),
	};

	DWORD* Part = (DWORD*)ride->mPartsTable[CarSlotID];
	if (Part)
	{
		for (int i = 0; i < 4; i++)
		{
			DWORD v = CarPart_GetAppliedAttributeUParam(Part, SourceAttributes[i], CARBONFIBRE_ABSENT);
			if (v != CARBONFIBRE_ABSENT && v != 0) return CARBONFIBRE_SOURCE_BODY + i;
		}
	}

	if (CarSlotID == CARSLOTID_FENDER || CarSlotID == CARSLOTID_QUARTER) return CARBONFIBRE_SOURCE_BODY;

	return CARBONFIBRE_SOURCE_NONE;
}

// Called for every part model UpdateCarParts sets up, after the game attached its texture table
void __cdecl CarbonFibre_UpdateCarPartModel(CarRenderInfo* car_render_info, int CarSlotID, eModel* model)
{
	if (!car_render_info || CarSlotID < 0 || CarSlotID >= CARSLOTID_MODEL_NUM) return;
	if (CarSlotID >= CARSLOTID_DECAL_HOOD && CarSlotID <= CARSLOTID_WIDEBODY_DECAL_RIGHT_QUARTER) return; // decal tables (0x634AC7)

	RideInfo* ride = car_render_info->pRideInfo;
	if (!ride) return;

	int Source = CarbonFibre_GetSource(ride, CarSlotID);
	bool Carbon = Source != CARBONFIBRE_SOURCE_NONE && CarbonFibre_SourceIsCarbon(ride, Source);

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra) extra->CarbonSlot[CarSlotID] = Carbon;

	if (!Carbon || !model) return;

	// 0x63499C and 0x634A49 jump to 0x634E63 for a LOD without a model, with esi still holding whatever
	// it held before: only touch esi if it really is one of this slot's models
	bool IsSlotModel = false;
	for (int piece = 0; piece < 2 && !IsSlotModel; piece++)
		for (int lod = 0; lod < 4; lod++)
			if (car_render_info->mCarPartModels[CarSlotID][piece][lod] == model) { IsSlotModel = true; break; }
	if (!IsSlotModel) return;

	// As the game does for a carbon bumper (0x634B18): the carbon table, 73 entries, instance 0
	model->AttachReplacementTextureTable((DWORD*)car_render_info->CarbonReplacementTextureTable, 73, 0);
}

bool __cdecl CarbonFibre_IsSlotCarbon(CarRenderInfo* car_render_info, int CarSlotID)
{
	if (!car_render_info || CarSlotID < 0 || CarSlotID >= CARSLOTID_MODEL_NUM) return false;

	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	return extra && extra->CarbonSlot[CarSlotID];
}

// 0x634E63
void __declspec(naked) CarRenderInfo_UpdateCarParts_CarbonCodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr ds : [esp + 0x20 + 0x20] // slot
		mov ecx, dword ptr ds : [esp + 0x20 + 0x14] // CarRenderInfo
		push esi // model
		push eax
		push ecx
		call CarbonFibre_UpdateCarPartModel
		add esp, 12
		popad

		// Orig code
		mov eax, dword ptr ds : [esp + 0x1C]
		inc eax
		push 0x634E68
		retn
	}
}

// 0x623197
void __declspec(naked) CarRenderInfo_Render_CarbonMaterialCodeCave()
{
	_asm
	{
		pushad
		mov eax, dword ptr ds : [esp + 0x20 + 0xC8] // slot
		mov ecx, dword ptr ds : [esp + 0x20 + 0x58] // CarRenderInfo
		push eax
		push ecx
		call CarbonFibre_IsSlotCarbon
		add esp, 8
		test al, al
		popad // leaves the flags alone
		jz OrigMaterial

		mov edx, dword ptr ds : [esp + 0x58]
		mov edx, dword ptr ds : [edx + 0x388] // LightMaterial_Carbon, as at 0x623205
		jmp Continue

		OrigMaterial :
		mov edx, dword ptr ds : [esp + 0xBC]

			Continue :
			mov ecx, dword ptr ds : [esp + 0x5C] // model
			push 0x6231A2
			retn
	}
}

void __declspec(naked) CarRenderInfo_UpdateCarParts_CFDoorsFixCodeCave()
{
	_asm
	{
		cmp ecx, CARSLOTID_DOOR_LEFT
		jz CFDoors
		cmp ecx, CARSLOTID_DOOR_RIGHT
		jz CFDoors
		
		// Orig code
		push 0x634BED
		retn

		CFDoors:
		mov eax, dword ptr ds: [esp + 0x34] // RideInfo
		mov edx, [eax]RideInfo.mPartsTable[CARSLOTID_DOOR_CARBON * 4]

		test edx, edx
		jz AttachMasterTable
		mov cl, [edx]CarPart.GroupNumber_UpgradeLevel
		shr cl, 5
		test cl, cl
		jle AttachMasterTable

		// AttachCarbonTable
		mov edi, dword ptr ds : [esp + 0x14] // CarRenderInfo
		push 0
		push 73
		lea eax, [edi]CarRenderInfo.CarbonReplacementTextureTable
		push eax
		mov ecx, esi
		call eModel_AttachReplacementTextureTable
		mov [edi]CarRenderInfo.CarbonDoors, 1
		jmp loc_634E63

		AttachMasterTable:
		mov edi, dword ptr ds : [esp + 0x14] // CarRenderInfo
		push 0
		push 73
		lea eax, [edi]CarRenderInfo.MasterReplacementTextureTable
		push eax
		mov ecx, esi
		call eModel_AttachReplacementTextureTable
		mov [edi]CarRenderInfo.CarbonDoors, 0

		loc_634E63:
		push 0x634E63
		retn

	}
}

DWORD* RideInfo_GetPaintLightMaterial(RideInfo* ride, int PaintSlotID)
{
	CarPart* paint = ride->mPartsTable[PaintSlotID];
	unsigned int NameHash = paint ? CarPart_GetAppliedAttributeUParam((DWORD*)paint, CT_bStringHash("LIGHT_MATERIAL_NAME"), 0) : 0;
	return NameHash ? elGetLightMaterial(NameHash) : nullptr;
}

// The constructor drops the paints of stock parts (and of trunks below level 3): bring them back for the parts with UNPAINTABLE = 0.
void CarRenderInfo_InitPartPaints(CarRenderInfo* car_render_info, RideInfo* ride)
{
	if (!ride) return;

	struct { int PartSlotID; int PaintSlotID; DWORD** LightMaterial; } paints[] =
	{
		{ CARSLOTID_SPOILER, CARSLOTID_PAINT_SPOILER, &car_render_info->LightMaterial_Spoiler },
		{ CARSLOTID_ROOF, CARSLOTID_PAINT_ROOF, &car_render_info->LightMaterial_Roof },
		{ CARSLOTID_WING_MIRROR, CARSLOTID_PAINT_MIRROR, &car_render_info->LightMaterial_Mirror },
		{ CARSLOTID_EXHAUST, CARSLOTID_PAINT_EXHAUST, &car_render_info->LightMaterial_Exhaust },
		{ CARSLOTID_FRONT_BRAKE, CARSLOTID_PAINT_BRAKE, &car_render_info->LightMaterial_Caliper },
		{ CARSLOTID_REAR_BRAKE, CARSLOTID_PAINT_BRAKE, &car_render_info->LightMaterial_Caliper },
		{ CARSLOTID_TRUNK_AUDIO, CARSLOTID_PAINT_AUDIO, &car_render_info->LightMaterial_Audio },
	};

	for (auto& paint : paints)
	{
		if (!CarPart_IsPaintableAtAnyLevel(ride->mPartsTable[paint.PartSlotID])) continue;
		DWORD* light_material = RideInfo_GetPaintLightMaterial(ride, paint.PaintSlotID);
		if (light_material) *paint.LightMaterial = light_material;
	}
}

static injector::hook_back<CarRenderInfo*(__fastcall*)(CarRenderInfo*, void*, DWORD*, DWORD*)> hb_CarRenderInfo_ctor;
CarRenderInfo* __fastcall CarRenderInfo_ctor_Hook(CarRenderInfo* car_render_info, void* EDX_Unused, RideInfo* ride, DWORD* Car)
{
	// Allocate extra data for CarRenderInfo
	CarRenderInfoExtra* extra = new CarRenderInfoExtra((DWORD*)car_render_info, ride, Car);
	CarRenderInfo_ExtraSlot(car_render_info) = extra;

	// Fix neon crash at 0x6388D1
	car_render_info->NeonTexture = 0;
	
	// Call the original constructor
	CarRenderInfo* result = hb_CarRenderInfo_ctor.fun(car_render_info, EDX_Unused, (DWORD*)ride, Car);

	// Initialize CarRenderInfoExtra
	extra->Init();
	CarRenderInfo_InitPartPaints(car_render_info, ride);

	return result;
}

static injector::hook_back<void (__fastcall*)(CarRenderInfo*, void*)> hb_CarRenderInfo_dtor;
void __fastcall CarRenderInfo_dtor_Hook(CarRenderInfo* car_render_info, void* EDX_Unused)
{
	// Free CarRenderInfoExtra
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra(car_render_info);
	if (extra) delete extra;
	CarRenderInfo_ExtraSlot(car_render_info) = nullptr;

	// Call the original destructor
	hb_CarRenderInfo_dtor.fun(car_render_info, EDX_Unused);
}

// CarRenderInfo::Render - final boss

#include "RideInfo.h"
#include "eViewPlatInterface.h"
#include "RidePhysicsInfo.h"

#define STRINGHASH_CARSKIN CT_bStringHash("CARSKIN")
#define STRINGHASH_WINDSHIELD CT_bStringHash("WINDSHIELD")
#define STRINGHASH_CARSKIN_CARBONFIBRE CT_bStringHash("CARSKIN_CARBONFIBRE")
#define STRINGHASH_CALIPER CT_bStringHash("CALIPER")
#define STRINGHASH_CALLIPER CT_bStringHash("CALLIPER")
#define STRINGHASH_EXHAUST_TIP CT_bStringHash("EXHAUST_TIP")
#define STRINGHASH_MIRROR CT_bStringHash("MIRROR")
#define STRINGHASH_AUDIO CT_bStringHash("AUDIOCARSKIN")

// Calipers and exhaust tips without a paint keep the last one too, as rims do (see CarRenderInfo_PaintRimModel)
void __cdecl CarRenderInfo_PaintCaliper(eModel* model, DWORD* material)
{
	if (!model || (!material && !UnpaintedRimsUseStockMaterials)) return;
	model->ReplaceLightMaterial(STRINGHASH_CALIPER, (int)(material ? material : CarRenderInfo_GetStockLightMaterial(STRINGHASH_CALIPER)));
	model->ReplaceLightMaterial(STRINGHASH_CALLIPER, (int)(material ? material : CarRenderInfo_GetStockLightMaterial(STRINGHASH_CALLIPER)));
}

void __cdecl CarRenderInfo_PaintExhaustTip(eModel* model, DWORD* material)
{
	if (!model || (!material && !UnpaintedRimsUseStockMaterials)) return;
	model->ReplaceLightMaterial(STRINGHASH_EXHAUST_TIP, (int)(material ? material : CarRenderInfo_GetStockLightMaterial(STRINGHASH_EXHAUST_TIP)));
}

bool __cdecl CarRenderInfo_IsTrunkBoxPainted(CarPart* audio_part)
{
	return audio_part && ((audio_part->GroupNumber_UpgradeLevel >> 5) == 3 || CarPart_IsPaintableAtAnyLevel(audio_part));
}

// 0x626FB5: the original CarRenderInfo::Render, the material of a stock mirror. eax = CarRenderInfo
void __declspec(naked) CarRenderInfo_Render_PaintStockMirrorCodeCave()
{
	_asm
	{
		mov ecx, dword ptr ds : [eax + 0x3A8] // LightMaterial_Mirror
		test ecx, ecx
		jnz Painted
		mov ecx, dword ptr ds : [eax + 0x384] // LightMaterial_CarSkin

	Painted:
		push 0x626FBB
		retn
	}
}

// 0x6308DB: the original CarRenderInfo::Render, whether the trunk box takes the trunk paint. eax = trunk audio part, esi = model
void __declspec(naked) CarRenderInfo_Render_PaintTrunkBoxCodeCave()
{
	_asm
	{
		pushad
		push eax
		call CarRenderInfo_IsTrunkBoxPainted
		add esp, 4
		test al, al
		popad // leaves the flags alone
		mov ecx, esi
		jz Unpainted
		push 0x6308E8 // LightMaterial_Audio
		retn

	Unpainted:
		push 0x6308F1 // LightMaterial_CarSkin
		retn
	}
}

void __cdecl CarRenderInfo_UnpaintCalipers(CarRenderInfo* car_render_info)
{
	if (car_render_info->LightMaterial_Caliper) return; // the game paints them
	for (int piece = 0; piece < 2; piece++)
		CarRenderInfo_PaintCaliper(car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][piece][0], nullptr);
}

// 0x62E008: the original CarRenderInfo::Render, before it paints the calipers (it skips them without a paint). edi = CarRenderInfo
void __declspec(naked) CarRenderInfo_Render_UnpaintCalipersCodeCave()
{
	_asm
	{
		pushad
		push edi
		call CarRenderInfo_UnpaintCalipers
		add esp, 4
		popad
		mov esi, dword ptr ds : [edi + 0x398] // LightMaterial_Caliper

		push 0x62E00E
		retn
	}
}

// 0x624C0A: the original CarRenderInfo::Render, before it paints an exhaust tip (it skips it without a paint). eax = CarRenderInfo, edx = &model
void __declspec(naked) CarRenderInfo_Render_UnpaintExhaustTipCodeCave()
{
	_asm
	{
		mov eax, dword ptr ds : [eax + 0x394] // LightMaterial_Exhaust
		test eax, eax
		jnz Painted

		pushad
		push eax
		push dword ptr ds : [edx]
		call CarRenderInfo_PaintExhaustTip
		add esp, 8
		popad

	Painted:
		push 0x624C10 // test eax, eax
		retn
	}
}

enum CarPartLod { CARPART_LOD_OFF = -1, CARPART_LOD_A = 0, CARPART_LOD_B = 1, CARPART_LOD_C = 2, CARPART_LOD_D = 3 };
enum CullableCarPart { CULLABLE_CAR_PART_TIRE_FL = 0, CULLABLE_CAR_PART_BRAKE_FL = 4, CULLABLE_CAR_PART_UNDERNEATH = 10 };
enum CarEmitterList { CAR_EMITTER_LIST_EXHAUST = 10, CAR_EMITTER_LIST_LICENSE_PLATE_FRONT = 26, CAR_EMITTER_LIST_LICENSE_PLATE = 27 };
enum { GAMEFLOW_STATE_FRONTEND = 3, GAMEFLOW_STATE_RACING = 6 };
enum { EVIEW_PLAYER1 = 1, EVIEW_PLAYER1_RVM = 3, EVIEWMODE_TWOH = 3 };

#define CAR_TYPE_POPUP_HEADLIGHTS 8 // the game hard-codes this car type: its headlights move with the hood
#define LIGHT_CONTEXT_SIZE 0x1C0

#define eView_ID(view) (((eView*)(view))->ID)
#define eView_CameraPosition(view) ((bVector3*)((BYTE*)((eView*)(view))->pCamera + 0x40)) // Camera position at +0x40
#define LightContext_Lights(light_context) ((bVector4*)((BYTE*)(light_context) + 0x120)) // 10 light colours

// GC: GetCarSlotAnim (inlined on PC)
int GetCarSlotAnim(int CarSlotID, int piece)
{
	CarSlotAnim& anim = CarSlotAnimHookupTable->slots[CarSlotID];
	return (char)(piece ? anim.secondary : anim.primary); // None (0xFF) becomes -1, as in the game
}

// GC: GetCarDamageWobblingPartFromCAR_SLOT_ID (inlined on PC)
int GetCarDamageWobblingPartFromCAR_SLOT_ID(int CarSlotID)
{
	for (int i = 0; i < 6; i++)
		if (BreakableCarDamageInfoTable[i * 4] == CarSlotID)
			return i;
	return -1;
}

int CarPart_GetUpgradeLevel(CarPart* car_part)
{
	return car_part ? car_part->GroupNumber_UpgradeLevel >> 5 : 0;
}

void bIdentity(bMatrix4* m)
{
	m->v0 = bVector4(1.0f, 0.0f, 0.0f, 0.0f);
	m->v1 = bVector4(0.0f, 1.0f, 0.0f, 0.0f);
	m->v2 = bVector4(0.0f, 0.0f, 1.0f, 0.0f);
	m->v3 = bVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

void CarRenderInfo_CamberMatrix(bMatrix4* out, bMatrix4* in, unsigned short angle)
{
	bMatrix4 copy = *in;
	copy.v3 = bVector4(0.0f, 0.0f, 0.0f, 1.0f);
	eRotateX(&copy, &copy, angle);
	copy.v3 = bVector4(in->v3.x, in->v3.y, in->v3.z, copy.v3.w);
	*out = copy;
}

unsigned int CarRenderInfo_PulseColour(BYTE* colour, signed char* diff, float pulse, int extra_alpha)
{
	int c[4];
	for (int i = 0; i < 4; i++)
	{
		c[i] = colour[i] + (int)((float)(unsigned char)diff[i] * pulse);
		if (i == 3) c[i] += extra_alpha;
		if (c[i] < 0) c[i] = 0;
		if (c[i] > 254) c[i] = 254;
	}
	return c[0] | (c[1] << 8) | (c[2] << 16) | (c[3] << 24);
}

DWORD* CarRenderInfo_MakePartLightContext(DWORD* base, float light_scale, unsigned int neon, float neon_scale, bool add_neon)
{
	DWORD* light_context = (DWORD*)eFrameMalloc(LIGHT_CONTEXT_SIZE);
	if (!light_context) return nullptr;
	memcpy(light_context, base, LIGHT_CONTEXT_SIZE);
	bVector4* lights = LightContext_Lights(light_context);
	for (int i = 0; i < 10; i++)
	{
		lights[i].x *= light_scale; lights[i].y *= light_scale; lights[i].z *= light_scale; lights[i].w *= light_scale;
	}
	if (add_neon)
	{
		float alpha = (neon >> 24) * ByteToFloat;
		lights[0].x += alpha * ((neon & 0xFF) * ByteToFloat) * neon_scale;
		lights[0].y += alpha * (float)(((neon >> 8) & 0xFF) * NeonGreenScale) * neon_scale;
		lights[0].z += alpha * (((neon >> 16) & 0xFF) * ByteToFloat) * neon_scale;
	}
	return light_context;
}

// DisableTrafficCarReflections
// Marks the light contexts of traffic cars. The mark is in w of the environment matrix's last row, always 0 and not used by the PC version
#define LIGHT_CONTEXT_REFLECTION 71
#define LIGHT_CONTEXT_NO_REFLECTION 0x4C464552

bool Car_IsTraffic(Car* car);

void CarRenderInfo_SetTrafficCarReflection(Car* car, DWORD* light_context, DWORD* base_light_context)
{
	light_context[LIGHT_CONTEXT_REFLECTION] = base_light_context[LIGHT_CONTEXT_REFLECTION] = car && Car_IsTraffic(car) ? LIGHT_CONTEXT_NO_REFLECTION : 0;
}

// 0x5CF54E: eFlushTextureBucketList, sets the light material of a model. ebp is the model (+0x1C light context), 0x100 in the flags is the reflection
DWORD eFlushTextureBucketList_SetLightMaterial = 0x5BD4A0;

void __declspec(naked) eFlushTextureBucketList_TrafficCarReflectionCodeCave()
{
	__asm
	{
		mov eax, [ebp + 0x1C]
		test eax, eax
		jz setmaterial
		cmp dword ptr [eax + LIGHT_CONTEXT_REFLECTION * 4], LIGHT_CONTEXT_NO_REFLECTION
		jne setmaterial
		and dword ptr [esp + 8], ~0x100

	setmaterial:
		jmp dword ptr [eFlushTextureBucketList_SetLightMaterial]
	}
}

// The same when another mod has a jump there: no return address on the stack
void __declspec(naked) eFlushTextureBucketList_TrafficCarReflectionJumpCodeCave()
{
	__asm
	{
		mov eax, [ebp + 0x1C]
		test eax, eax
		jz setmaterial
		cmp dword ptr [eax + LIGHT_CONTEXT_REFLECTION * 4], LIGHT_CONTEXT_NO_REFLECTION
		jne setmaterial
		and dword ptr [esp + 4], ~0x100

	setmaterial:
		jmp dword ptr [eFlushTextureBucketList_SetLightMaterial]
	}
}

// ScalingLightFix
// elCloneLightContext turns local_world into its inverse rotation by transposing it, which is only right without scale. Wheels are
// scaled to their width (and brakes with ScaleBrakesWithRims), so they were lit as if bent. Dividing each axis row by its length
// removes the scale and keeps the row's sign, so the left side stays turned (tires, spinners) or mirrored (brakes).
void elCloneLightContext_Unscaled(DWORD* dest, bMatrix4* local_world, bMatrix4* world_view, bVector4* camera, DWORD* view, DWORD* src)
{
	bMatrix4 matrix = *local_world;

	for (bVector4* axis : { &matrix.v0, &matrix.v1, &matrix.v2 })
	{
		float length = sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
		if (length > 0.0f)
		{
			axis->x /= length;
			axis->y /= length;
			axis->z /= length;
		}
	}

	elCloneLightContext(dest, &matrix, world_view, camera, view, src);
}

// For the tires, spinners and brakes of the rewrite
void CarRenderInfo_CloneWheelLightContext(DWORD* dest, bMatrix4* local_world, bMatrix4* world_view, bVector4* camera, DWORD* view, DWORD* src)
{
	if (ScalingLightFix) elCloneLightContext_Unscaled(dest, local_world, world_view, camera, view, src);
	else elCloneLightContext(dest, local_world, world_view, camera, view, src);
	if (DisableTrafficCarReflections) dest[LIGHT_CONTEXT_REFLECTION] = src[LIGHT_CONTEXT_REFLECTION];
}

void CarRenderInfo_RenderPart(DWORD* view, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, bool is_tire = false)
{
	if (!model) return;
	if (is_tire && !DisableTextureReplacement && !DisableMaterialBasedReplacement)
		eViewPlatInterface_RenderWheel(view, nullptr, model, local_world, light_context, flags, nullptr);
	else
		eViewPlatInterface_Render(view, model, local_world, light_context, flags, nullptr);
}

// Exhaust tips and license plates drawn on their position markers (LOD A models), for Render and RenderFast
void CarRenderInfo_RenderMarkerParts(CarRenderInfo* car_render_info, DWORD* view, DWORD* light_context, bMatrix4* biased_local_world, bMatrix4* trunk_matrix, int body_lod, int reflexion, unsigned int body_flags, bool front_plates)
{
	if (!car_render_info || !biased_local_world || !light_context) return;
	int car_type = car_render_info->pRideInfo ? car_render_info->pRideInfo->Type : -1;

	bMatrix4 marker_rotate;
	bIdentity(&marker_rotate);
	eRotateY(&marker_rotate, &marker_rotate, 0x4000);
	for (int list = 0; list < 3; list++) // exhaust tips, rear plates, front plates
	{
		bool plates = list >= 1;
		bool front_plate = list == 2; // the game collects FRONT_LICENSE_PLATE markers but never draws on them
		if (front_plate && !front_plates) break;
		if (!(reflexion || body_lod <= (plates ? CARPART_LOD_C : CARPART_LOD_B))) continue;
		CarEmitterPositionList* emitters = &car_render_info->EmitterPositionList[front_plate ? CAR_EMITTER_LIST_LICENSE_PLATE_FRONT : plates ? CAR_EMITTER_LIST_LICENSE_PLATE : CAR_EMITTER_LIST_EXHAUST];
		int part_slot = plates ? CARSLOTID_LICENSE_PLATE : CARSLOTID_EXHAUST;
		for (BYTE* emitter = (BYTE*)emitters->Head; emitter && emitter != (BYTE*)emitters; emitter = *(BYTE**)emitter)
		{
			bMatrix4* part_world = eFrameMallocMatrix(1);
			if (!part_world) continue;
			bMatrix4 marker_local;
			ePositionMarker* marker = *(ePositionMarker**)(emitter + 0x10);
			eMulMatrix(&marker_local, &marker_rotate, &marker->Matrix);
			eMulMatrix(part_world, &marker_local, biased_local_world);
			for (int piece = 0; piece < 2; piece++)
			{
				eModel* part = car_render_info->mCarPartModels[part_slot][piece][CARPART_LOD_A];
				if (!part) continue;
				if (!plates) CarRenderInfo_PaintExhaustTip(part, car_render_info->LightMaterial_Exhaust);
				if (plates && !front_plate && trunk_matrix && car_type >= 0 && LinkLicensePlateToTrunk(car_type)) // CarRenderInfo_Render_LinkLicensePlateToTrunkCodeCave @ 0x6253ED
					eMulMatrix(part_world, &marker_local, trunk_matrix);
				CarRenderInfo_RenderPart(view, part, part_world, light_context, body_flags);
			}
		}
	}
}

// CarRenderInfo::RenderFast @ 0x617511, after the body loop (cmp ebx, 1; fld ds:_zero): the game draws no
// exhaust tips or license plates here, so traffic had none. this at [esp+68h], light context at [esp+108h],
// biased local world in edi, body LOD in ebx, flags a9 | [esp+104h] | 0x8000, reflexion is a11
void __declspec(naked) CarRenderInfo_RenderFast_MarkerPartsCodeCave()
{
	_asm
	{
		pushad
		mov eax, [ebp + 0x24]
		or eax, [esp + 0x20 + 0x104]
		or eax, 0x8000
		push 0 // front_plates: rewrite only
		push eax // body_flags
		push dword ptr [ebp + 0x2C] // reflexion
		push ebx // body_lod
		push 0 // trunk_matrix
		push edi // biased_local_world
		push dword ptr [esp + 0x20 + 0x18 + 0x108] // light_context
		push dword ptr [ebp + 0x08] // view
		push dword ptr [esp + 0x20 + 0x20 + 0x68] // this
		call CarRenderInfo_RenderMarkerParts
		add esp, 0x24
		popad
		cmp ebx, 1
		fld dword ptr ds:[0x7D7D3C] // _zero
		push 0x61751A
		retn
	}
}

// neon pulse (inlined into Render on PC)
void CarRenderInfo_UpdateNeonPulse(CarRenderInfo* car_render_info, float underglow_up)
{
	RideInfo* ride_info = car_render_info->pRideInfo;
	CarPart* neon = ride_info->mPartsTable[CARSLOTID_NEON];
	CarPart* neon_engine = ride_info->mPartsTable[CARSLOTID_NEON_ENGINE];
	CarPart* neon_trunk = ride_info->mPartsTable[CARSLOTID_NEON_TRUNK];
	CarPart* neon_cabin = ride_info->mPartsTable[CARSLOTID_NEON_CABIN];
	bool any_neon = CarPart_GetUpgradeLevel(neon) || CarPart_GetUpgradeLevel(neon_engine) || CarPart_GetUpgradeLevel(neon_trunk)
		|| (CabinNeonFix && CarPart_GetUpgradeLevel(neon_cabin)); // CarRenderInfo_Render_CabinNeonFixCodeCave1 @ 0x6227C8
	if (!any_neon) return;

	float time = (*(int*)_TheGameFlowManager == GAMEFLOW_STATE_FRONTEND ? (float)RealTimer : (float)WorldTimer) * NeonTimeScale;
	if (MagazineViewer_GetCurrentMode()) time = 1.0f;
	float period = 2.0f * NeonPeriod;
	float a = NeonFreqA * time, b = time * NeonFreqB, c = time * NeonFreqC;
	a -= (int)(a / period) * period;
	b -= (int)(b / period) * period;
	c -= (int)(c / period) * period;
	int flicker = (int)(fabsf(bSin(b)) * fabsf(bSin(a)) * NeonFlickerAlpha);
	float pulse = fabsf(bSin(c));

	car_render_info->UnderglowNeonCurrentColour = CarRenderInfo_PulseColour(car_render_info->UnderglowNeonColour, car_render_info->UnderglowNeonColourDiff, pulse, flicker);
	int road_alpha = (int)((car_render_info->UnderglowNeonCurrentColour >> 24) * underglow_up) * 4;
	if (road_alpha > 255) road_alpha = 255;
	car_render_info->UnderglowRoadColour = (car_render_info->UnderglowNeonCurrentColour & 0xFFFFFF) | (road_alpha << 24);

	if (neon_engine)
		car_render_info->EngineNeonColour.CurrentColour = CarRenderInfo_PulseColour(car_render_info->EngineNeonColour.Colour, car_render_info->EngineNeonColour.ColourDiff, pulse, flicker);
	if (CabinNeonFix && (neon_engine || neon_cabin)) // CarRenderInfo_Render_CabinNeonFixCodeCave2 @ 0x622BD9 (required an engine neon there)
		car_render_info->CabinNeonColour.CurrentColour = CarRenderInfo_PulseColour(car_render_info->CabinNeonColour.Colour, car_render_info->CabinNeonColour.ColourDiff, pulse, flicker);
	if (neon_trunk)
		car_render_info->TrunkNeonColour.CurrentColour = CarRenderInfo_PulseColour(car_render_info->TrunkNeonColour.Colour, car_render_info->TrunkNeonColour.ColourDiff, pulse, flicker);
}

// MW: DrawKeithProjShadow (U2: the collision hull projected on the road)
void CarRenderInfo_DrawKeithProjShadow(CarRenderInfo* car_render_info, DWORD* view, bVector3* position, bMatrix4* local_world, bMatrix4* biased_identity,
	int body_lod, int pixel_size, float shadow_fade)
{
	Car* car = car_render_info->pCar;
	void* volume = car ? car->pCollisionVolume : nullptr;
	if (body_lod > CARPART_LOD_C || *(int*)_TheGameFlowManager == GAMEFLOW_STATE_FRONTEND || !volume || !DrawFancyCarShadow
		|| g_CarShadowEnable <= 1 || !car_render_info->ShadowRampTexture || (view && eView_ID(view) == EVIEW_PLAYER1_RVM))
		return;

	void* polytope = (*(void* (__thiscall**)(void*, int))(*(BYTE**)volume + 0x7C))(volume, 0);
	int num_points = ((GJKPolytope*)polytope)->NumPoints;
	sh_Setup(position);

	float ground_z = position->z;
	for (int i = 0; i < num_points; i++)
	{
		BYTE vertex[0x20] = {};
		GJKPolytope_GetPoint(polytope, i, vertex);
		bVector3 point(*(float*)(vertex + 0x10), *(float*)(vertex + 0x14), *(float*)(vertex + 0x18) + ShadowVolumeLift);
		bVector3 world;
		eMulVector(&world, local_world, &point); // the game transforms with an uninitialised w; a point here
		float drop = -((world.z - ground_z) * ShadowProjectionScale);
		ShadowHullPoints[i].x = drop * ShadowLightDirection[0] + world.x;
		ShadowHullPoints[i].y = drop * ShadowLightDirection[1] + world.y;
	}

	convex_hull(ShadowHullPoints, &num_points, (void*)car->mTopology, ShadowGroundPosition.z + ShadowHullLift, ShadowHullLift, body_lod >= CARPART_LOD_C);

	bVector3* hull;
	if (body_lod != CARPART_LOD_A && ShadowSkipSmoothing)
		hull = ShadowHullPoints2;
	else
	{
		num_points = smooth_shadow_corners(num_points);
		hull = ShadowSmoothedPoints;
	}
	if (num_points < 3) return;

	bVector3 centre((hull[0].x + hull[num_points / 2].x) * 0.5f, (hull[0].y + hull[num_points / 2].y) * 0.5f, (hull[0].z + hull[num_points / 2].z) * 0.5f);
	float alpha = shadow_fade * ShadowAlphaScale + ShadowAlphaBase;
	FancyCarShadowEdgeMult = (ShadowEdgeMultMax - ShadowEdgeMultMin) * shadow_fade + ShadowEdgeMultMin;
	if (body_lod == CARPART_LOD_C)
		alpha *= ((float)pixel_size - CarBodyLodSwapSize[2]) / (CarBodyLodSwapSize[1] - CarBodyLodSwapSize[2]);
	int a = (int)alpha;
	if (a < 0) a = 0;
	if (a > 254) a = 254;
	unsigned int colour = 0x808080 | (a << 24);
	DWORD* texture = car_render_info->ShadowRampTexture;

	if (DrawShadowCentre)
	{
		for (int i = 0; i < (num_points & ~1) - 1; i += 2)
		{
			if (!eBeginStrip(texture, 4, biased_identity)) continue;
			eAddVertex(&hull[i]); eAddVertex(&centre); eAddVertex(&hull[i + 1]); eAddVertex(&hull[(i + 2) % num_points]);
			for (int k = 0; k < 4; k++) eAddColour(colour);
			eAddUV(ShadowRampU, 0.0f); eAddUV(0.0f, 0.0f); eAddUV(ShadowRampU, 0.0f); eAddUV(ShadowRampU, 0.0f);
			eEndStrip();
		}
		if ((num_points & 1) && eBeginStrip(texture, 3, biased_identity))
		{
			eAddVertex(&hull[num_points - 1]); eAddVertex(&centre); eAddVertex(&hull[0]);
			for (int k = 0; k < 3; k++) eAddColour(colour);
			eAddUV(ShadowRampU, 0.0f); eAddUV(0.0f, 0.0f); eAddUV(ShadowRampU, 0.0f);
			eEndStrip();
		}
	}

	int third = num_points / 3;
	for (int strip = 0, first = 0; strip < 3; strip++, first += third)
	{
		int count = strip == 2 ? num_points - first : third;
		if (!eBeginStrip(texture, 2 * count + 2, biased_identity)) continue;
		for (int n = 0; n <= count; n++)
		{
			int i = first + n;
			if (n == count && i >= num_points) i = 0;
			bVector3 outer;
			FancyShadow_EdgeLerp(&outer, &hull[i], &centre);
			eAddVertex(&hull[i]); eAddVertex(&outer);
			exAddColour(colour); exAddColour(colour);
			eAddUV(ShadowRampU, 0.0f); eAddUV(1.0f, 0.0f);
		}
		eEndStrip();
	}
}

// MW: DrawAmbientShadow (U2: the shadow grid, plus the underglow on the road in Render)
void CarRenderInfo_DrawAmbientShadow(CarRenderInfo* car_render_info, bVector3* position, bMatrix4* local_world, bMatrix4* biased_identity,
	float shadow_fade, bVector3* car_centre, bool with_underglow)
{
	if (!g_CarShadowEnable) return;

	bool in_front_end = *(int*)_TheGameFlowManager == GAMEFLOW_STATE_FRONTEND;
	float shadow_w = in_front_end ? ShadowWidthFE : ShadowWidthGame;
	float shadow_l = in_front_end ? ShadowLengthFE : ShadowLengthGame;
	float inner_lift = in_front_end ? ShadowInnerLiftFE : ShadowInnerLiftGame;
	float grow = ShadowGrowWithHeight * shadow_fade + 1.0f;
	float min_y = car_render_info->AABBMin.y * grow * shadow_w, max_y = car_render_info->AABBMax.y * grow * shadow_w;
	float min_x = car_render_info->AABBMin.x * grow * shadow_l, max_x = car_render_info->AABBMax.x * grow * shadow_l;

	bVector3 grid[16];
	float grid_uv[16][2];
	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col < 4; col++)
		{
			bVector3 local(min_x + col * (max_x - min_x) / 3.0f, min_y + row * (max_y - min_y) / 3.0f, 0.0f);
			eMulVector(&grid[row * 4 + col], local_world, &local);
			grid[row * 4 + col].z = position->z;
			grid_uv[row * 4 + col][0] = col / 3.0f;
			grid_uv[row * 4 + col][1] = row / 3.0f;
		}
	}

	int dropped_points[4] = {}; // per grid row
	Car* car = car_render_info->pCar;
	if (!in_front_end && car)
	{
		// a road plane under each wheel, used where the topology has no surface
		bVector3 wheel_ground[4], wheel_normal[4];
		bool wheel_valid[4];
		CarPhysicsInfo* physics = (CarPhysicsInfo*)RidePhysicsInfo_GetCarPhysicsInfo((DWORD*)&car_render_info->pRideInfo->mPhysics, true);
		for (int w = 0; w < 4; w++)
		{
			eMulVector(&wheel_ground[w], local_world, (bVector3*)&physics->Wheels[w].Position);
			wheel_ground[w].z = TopologyCoordinate_GetElevation((void*)car->mTopology, &wheel_ground[w], nullptr, &wheel_normal[w], &wheel_valid[w]);
			float k = -1.0f / wheel_normal[w].z;
			wheel_normal[w].x *= k; wheel_normal[w].y *= k; wheel_normal[w].z *= k;
		}
		static const int grid_wheel[16] = { 2, 2, 1, 1, 2, 2, 1, 1, 3, 3, 0, 0, 3, 3, 0, 0 };
		float last_good_z = car_centre->z;
		for (int i = 0; i < 16; i++)
		{
			bool valid = false;
			grid[i].z = TopologyCoordinate_GetElevation((void*)car->mTopology, &grid[i], nullptr, nullptr, &valid);
			int w = grid_wheel[i];
			if (!valid && wheel_valid[w])
			{
				grid[i].z = (grid[i].y - wheel_ground[w].y) * wheel_normal[w].y + (grid[i].x - wheel_ground[w].x) * wheel_normal[w].x + wheel_ground[w].z;
				valid = true;
			}
			if (((i ^ (i >> 1)) & 5) == 5) // the four inner points
				grid[i].z += inner_lift;
			if (valid && ShadowPointNearGround(grid[i].z, ShadowGroundPosition.z) && ShadowPointOnRoad(&grid[i]))
			{
				last_good_z = grid[i].z;
				grid[i].z += ShadowGridLift;
			}
			else
			{
				grid[i].z = last_good_z + ShadowGridLift;
				dropped_points[i / 4]++;
			}
		}
	}
	else
	{
		for (int i = 0; i < 16; i++)
			grid[i].z = ShadowGridHeightFE + ((((i ^ (i >> 1)) & 5) == 5) ? inner_lift : 0.0f);
	}

	float lit = 1.0f - shadow_fade;
	float up = local_world->v2.z < 0.0f ? 0.0f : local_world->v2.z > 1.0f ? lit : local_world->v2.z * lit;
	int base = in_front_end ? 0x80 : 0;
	int top = in_front_end ? 0x80 : 0x72;
	int alpha = (int)(fabsf(local_world->v2.z) * lit * (top - base) * 2.0f + base * 2.0f);
	if (alpha < 0) alpha = 0;
	if (alpha > 254) alpha = 254;
	unsigned int shadow_colour = 0x808080 | (alpha << 24);

	if (with_underglow)
		CarRenderInfo_UpdateNeonPulse(car_render_info, up);

	for (int pass = 0; pass < (with_underglow ? 2 : 1); pass++) // the shadow, then the underglow light on the road
	{
		DWORD* texture = pass == 0 ? car_render_info->ShadowTexture : car_render_info->NeonTexture;
		unsigned int colour = pass == 0 ? shadow_colour : car_render_info->UnderglowRoadColour;
		if (!texture || !(colour & 0xFF000000)) continue;
		for (int row = 0; row < 3; row++)
		{
			if (dropped_points[row] + dropped_points[row + 1] >= 4) continue;
			if (!eBeginStrip(texture, 8, biased_identity)) continue;
			for (int col = 0; col < 4; col++)
			{
				int t = row * 4 + col, b = (row + 1) * 4 + col;
				eAddVertex(&grid[t]); exAddColour(colour); eAddUV(grid_uv[t][0], grid_uv[t][1]);
				eAddVertex(&grid[b]); exAddColour(colour); eAddUV(grid_uv[b][0], grid_uv[b][1]);
			}
			eEndStrip();
		}
	}
}

// shadow fade with height above the road
float CarRenderInfo_GetShadowFade(Car* car, bMatrix4* local_world, bVector3* car_centre)
{
	bVector3 origin(0.0f, 0.0f, 0.0f);
	eMulVector(car_centre, local_world, &origin);
	float height = 0.0f;
	if (*(int*)_TheGameFlowManager != GAMEFLOW_STATE_FRONTEND && car)
		height = car_centre->z - TopologyCoordinate_GetElevation((void*)car->mTopology, car_centre, nullptr, nullptr, nullptr);
	float fade = height > ShadowFadeEnd ? 1.0f : 0.0f;
	if (height > ShadowFadeStart && height < ShadowFadeEnd)
		fade = (height - ShadowFadeStart) / (ShadowFadeEnd - ShadowFadeStart);
	if (fade < 0.0f) fade = 0.0f;
	if (fade > 1.0f) fade = 1.0f;
	if (ShadowFadeOverride != 0.0f) fade = ShadowFadeOverride;
	return fade;
}

// hood / trunk / door animation matrix of a part
bMatrix4* CarRenderInfo_GetAnimatedPartMatrix(int car_hash, int location, int piece, eModel* base_model, bMatrix4* local_world, bMatrix4* biased_local_world)
{
	bMatrix4 inverse_local_world;
	bInvertMatrix(&inverse_local_world, local_world);
	bMatrix4* anim = eFrameMallocMatrix(1);
	if (!anim) return nullptr;
	*anim = *biased_local_world;

	bMatrix4 rest, current;
	PartAnim_GetCarPartInitAnimMatrix(car_hash, location, &rest, piece); // 0x6235C4
	PartAnim_GetCarPartAnimMatrix(car_hash, location, &current, piece);  // 0x6235F5

	bVector3 moved(current.v3.x - rest.v3.x, current.v3.y - rest.v3.y, current.v3.z - rest.v3.z);
	current.v3.x = current.v3.y = current.v3.z = 0.0f;
	bVector4 pivot;
	eModel_GetPivotPosition(base_model, &pivot);
	bVector3 to_pivot(pivot.x - rest.v3.x, pivot.y - rest.v3.y, pivot.z - rest.v3.z);
	bVector3 from_pivot(-to_pivot.x, -to_pivot.y, -to_pivot.z);

	eMulMatrix(anim, anim, &inverse_local_world);
	eTranslate(anim, anim, &to_pivot);

	bMatrix4 inverse_rest;
	bInvertMatrix(&inverse_rest, &rest);
	inverse_rest.v3.x = inverse_rest.v3.y = inverse_rest.v3.z = 0.0f;
	bool undo_rest;
	if (location == CarSlotAnimLocation::LeftDoor || location == CarSlotAnimLocation::RightDoor)
	{
		int style = CarAnimManager_GetAnimStyle(car_hash, location, piece);
		undo_rest = style == 1 || style == 3 || style == 4 || style == 5 || style == 6;
	}
	else
	{
		undo_rest = location == CarSlotAnimLocation::Hood;
	}
	if (undo_rest)
		eMulMatrix(anim, anim, &inverse_rest);

	eMulMatrix(anim, anim, &current);
	eTranslate(anim, anim, &moved);
	eTranslate(anim, anim, &from_pivot);
	eMulMatrix(anim, anim, local_world);
	return anim;
}

struct CarRenderInfo_WheelCamber
{
	unsigned short angle[4] = {}; // FL, FR, RR, RL
	float push_down[4] = {}; // FL, FR, RR, RL
};

unsigned short CarRenderInfo_CamberToAngle(float camber)
{
	return (unsigned short)((int)(CamberToAngle * camber * DegToAng) / 360); // 0x6270CC
}

// CarRenderInfo::Render only cambers the front wheels. Before it reads its tire, brake and spinner matrix arguments (0x62710D),
// point them to frame copies with the rear wheels cambered by CAMBER + REAR_CAMBER. The game then cambers the front ones as usual.
void __cdecl CarRenderInfo_Render_CamberRearWheels(RidePhysicsInfo* ride_physics_info, bMatrix4** wheel_matrices)
{
	unsigned short angle = CarRenderInfo_CamberToAngle(RidePhysicsInfo_GetAxleCamberPercent(ride_physics_info, true));
	if (!angle) return;

	for (int i = 0; i < 3; i++) // tire, brake, spinner
	{
		bMatrix4* matrices = wheel_matrices[i];
		if (!matrices) continue;
		bMatrix4* copy = eFrameMallocMatrix(4);
		if (!copy) continue;
		for (int w = 0; w < 4; w++) copy[w] = matrices[w];
		CarRenderInfo_CamberMatrix(&copy[2], &copy[2], (unsigned short)-angle); // RR, like FR
		CarRenderInfo_CamberMatrix(&copy[3], &copy[3], angle);                  // RL, like FL
		wheel_matrices[i] = copy;
	}
}

// CarRenderInfo::Render @ 0x6270C7 (call RidePhysicsInfo::GetCamberPercent): reached only at LOD A and B when CamberTweak is 0. ebp is Render's frame.
void __declspec(naked) CarRenderInfo_Render_RearCamberCodeCave()
{
	_asm
	{
		push ecx                                // RidePhysicsInfo*
		lea eax, dword ptr [ebp + 0x18]         // tire_matrices, brake_matrices, spinner_matrices arguments
		push eax
		push ecx
		call CarRenderInfo_Render_CamberRearWheels
		add esp, 8
		pop ecx
		jmp RidePhysicsInfo_GetCamberPercent    // returns to 0x6270CC with the front camber
	}
}

CarRenderInfo_WheelCamber CarRenderInfo_GetWheelCamber(CarRenderInfo* car_render_info, int body_lod, bool in_render_fast)
{
	CarRenderInfo_WheelCamber wheel_camber;
	if (body_lod > CARPART_LOD_B && !RenderRewriteFullWheelCamber) return wheel_camber;

	for (int axle = 0; axle < 2; axle++) // 0 = front (FL, FR), 1 = rear (RR, RL)
	{
		bool rear = axle == 1;
		if (rear && !RenderRewriteFullWheelCamber) break; // the game only cambers the front wheels

		// 0x6270C7 / 0x617554, per axle: FRONT_CAMBER / REAR_CAMBER on top of CAMBER
		float camber = CamberTweak != 0.0f ? CamberTweak : RidePhysicsInfo_GetAxleCamberPercent(&car_render_info->pRideInfo->mPhysics, rear);
		unsigned short angle = CarRenderInfo_CamberToAngle(camber);
		if (in_render_fast && !RenderRewriteFullWheelCamber) angle = 0;
		float push_down = CamberPushDown * (RenderRewriteCamberPushDownFromCamber ? camber : CamberTweak); // the game uses the tweak (0)

		int left = rear ? 3 : 0, right = rear ? 2 : 1;
		wheel_camber.angle[left] = angle;
		wheel_camber.angle[right] = (unsigned short)-angle;
		wheel_camber.push_down[left] = push_down;
		wheel_camber.push_down[right] = push_down;
	}
	return wheel_camber;
}

eModel* CarRenderInfo_GetRearTireModel(CarRenderInfo* car_render_info, eModel* tire, int tire_lod, bMatrix4* tire_world, DWORD* view, bool in_game_only)
{
	if (RenderRewriteNoEdgeOnTireLOD || tire_lod != CARPART_LOD_A) return tire;
	if (in_game_only && *(int*)_TheGameFlowManager != GAMEFLOW_STATE_RACING) return tire;
	if (TireFace(tire_world, view) < FaceCos)
		return car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][0][CARPART_LOD_B];
	return tire;
}

// Body kit attributes read from the visible WIDE_BODY or BODY, added to the car (0 without one)
float CarRenderInfo_GetBodyKitAttribute(CarRenderInfo* car_render_info, DWORD hash)
{
	CarPart* BodyKitPart = car_render_info ? RideInfo_GetBodyKitPart(car_render_info->pRideInfo) : nullptr;
	return BodyKitPart ? CarPart_GetAppliedAttributeFParam(BodyKitPart, nullptr, hash, 0.0f) : 0.0f;
}

// FRONT_TIRE_RADIUS / REAR_TIRE_RADIUS scale the drawn wheel from the car's own radius. The wheel also moves up by the difference, so the tire stays on the road.
struct CarRenderInfo_WheelRadius
{
	float scale = 1.0f;
	float lift = 0.0f;
};

CarRenderInfo_WheelRadius CarRenderInfo_GetWheelRadius(CarRenderInfo* car_render_info, int wheel) // FL, FR, RR, RL
{
	CarRenderInfo_WheelRadius result;
	if (!car_render_info || !car_render_info->pCarTypeInfo) return result;
	float own = car_render_info->pCarTypeInfo->PhysicsInfo.BasePhysicsInfo.Wheels[wheel].Radius;
	float radius = CarRenderInfo_GetBodyKitAttribute(car_render_info, wheel >= 2 ? CT_bStringHash("REAR_TIRE_RADIUS") : CT_bStringHash("FRONT_TIRE_RADIUS"));
	if (own <= 0.0f || radius <= 0.0f) return result;
	result.scale = radius / own;
	result.lift = radius - own;
	return result;
}

// How the body sits on the fitted wheels, in the car's own space. False when it sits as usual.
// FRONT/REAR_TIRE_RADIUS raise the body at each axle as much as its wheels, so different radii front and rear tilt it.
// RIDE_HEIGHT raises it further along its up axis, EXTRA_PITCH tilts it further in degrees (positive nose down).
bool CarRenderInfo_GetBodyKitStance(CarRenderInfo* car_render_info, bMatrix4* stance)
{
	memset(stance, 0, sizeof(bMatrix4));
	stance->v0.x = stance->v1.y = stance->v2.z = stance->v3.w = 1.0f;
	if (!car_render_info) return false;

	float height = CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("RIDE_HEIGHT"));
	float angle = CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("EXTRA_PITCH")) * 3.14159265f / 180.0f;
	float front = CarRenderInfo_GetWheelRadius(car_render_info, 0).lift;
	float rear = CarRenderInfo_GetWheelRadius(car_render_info, 2).lift;
	if (front != 0.0f || rear != 0.0f) // only with a car type
	{
		WheelInfo* wheels = car_render_info->pCarTypeInfo->PhysicsInfo.BasePhysicsInfo.Wheels;
		float front_x = wheels[0].Position.x, wheelbase = wheels[0].Position.x - wheels[2].Position.x;
		float slope = wheelbase > 0.1f ? (rear - front) / wheelbase : 0.0f; // rise per metre towards the back
		height += front + slope * front_x; // at the car's origin
		angle += atanf(slope);
	}
	if (height == 0.0f && angle == 0.0f) return false;

	float c = cosf(angle), s = sinf(angle);
	stance->v0 = bVector4(c, 0.0f, -s, 0.0f);
	stance->v2 = bVector4(s, 0.0f, c, 0.0f);
	stance->v3.z = height;
	return true;
}

void CarRenderInfo_ApplyBodyKitStance(CarRenderInfo* car_render_info, bMatrix4* body_world)
{
	bMatrix4 stance;
	if (CarRenderInfo_GetBodyKitStance(car_render_info, &stance)) eMulMatrix(body_world, &stance, body_world);
}

// REFLECTION_OFFSET moves the reflection along the mirrored car's up axis, so positive pushes it further under the road
void CarRenderInfo_ApplyReflectionOffset(CarRenderInfo* car_render_info, bMatrix4* local_world)
{
	float offset = CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("REFLECTION_OFFSET"));
	if (offset == 0.0f) return;
	local_world->v3.x += local_world->v2.x * offset;
	local_world->v3.y += local_world->v2.y * offset;
	local_world->v3.z += local_world->v2.z * offset;
}

// The same attributes in the game's own CarRenderInfo::Render, which keeps the biased local world matrix in ebx
// and uses it inline for the body (until 0x62700E and from 0x6304C4) and for the tires and brakes (in between)
// (VanillaRenderBodyMatrix and VanillaRenderWheelMatrix are above CarRenderInfo_Render_ShowEngineAttrCodeCave, which swaps back at 0x6304C4)
bMatrix4 VanillaRenderWheelMatrixCopy;
CarRenderInfo* VanillaRenderCarRenderInfo = nullptr;

void __stdcall CarRenderInfo_Render_ApplyBodyKitStance(CarRenderInfo* car_render_info, bMatrix4* biased_local_world)
{
	VanillaRenderCarRenderInfo = car_render_info;
	VanillaRenderWheelMatrixCopy = *biased_local_world;
	VanillaRenderWheelMatrix = &VanillaRenderWheelMatrixCopy;
	VanillaRenderBodyMatrix = biased_local_world;
	CarRenderInfo_ApplyBodyKitStance(car_render_info, biased_local_world);
}

// 0x62132C: right after fCarFudgeElevation is added to the biased local world (ebx)
void __declspec(naked) CarRenderInfo_Render_BodyKitStanceCodeCave()
{
	_asm
	{
		pushad
		push ebx // biased_local_world
		push dword ptr[esp + 0x24 + 0x58] // CarRenderInfo
		call CarRenderInfo_Render_ApplyBodyKitStance
		popad
		mov eax, dword ptr ds : [0x8900B4] // Player::pPlayersByIndex
		push 0x621331
		retn
	}
}

// 0x62700E: tires and brakes use the matrix without the stance
void __declspec(naked) CarRenderInfo_Render_WheelMatrixCodeCave()
{
	_asm
	{
		cmp ebx, VanillaRenderBodyMatrix
		jne WheelMatrixCodeCave_Continue
		mov ebx, VanillaRenderWheelMatrix

	WheelMatrixCodeCave_Continue:
		fld dword ptr ds : [0x7A668C] // TweakBrakeMarkerY
		push 0x627014
		retn
	}
}

// 0x620ED2: REFLECTION_OFFSET on the local world matrix (edi) of a reflection
void __declspec(naked) CarRenderInfo_Render_ReflectionOffsetCodeCave()
{
	_asm
	{
		cmp dword ptr[ebp + 0x2C], 0 // reflexion
		je ReflectionOffsetCodeCave_Continue
		pushad
		push edi // local_world
		push dword ptr[esp + 0x24 + 0x58] // CarRenderInfo
		call CarRenderInfo_ApplyReflectionOffset
		add esp, 8
		popad

	ReflectionOffsetCodeCave_Continue:
		mov ecx, dword ptr[esp + 0x58]
		lea eax, [ecx + 0x20]
		push 0x620ED9
		retn
	}
}

// The wheel draw calls: FRONT/REAR_TIRE_RADIUS scale and lift the tires and spinners and lift the brakes,
// and EXTRA_REAR_TIRE_OFFSET draws the rear tires again, shifted along the car
typedef void(__fastcall* CarRenderInfo_Render_WheelDraw)(DWORD* view, void* EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, bMatrix4* blending_matricies);

enum { WHEEL_DRAW_TIRE, WHEEL_DRAW_SPINNER, WHEEL_DRAW_BRAKE };

template <int Address, int Wheel, int Part>
struct CarRenderInfo_Render_WheelDrawHook
{
	static inline CarRenderInfo_Render_WheelDraw Original = nullptr;

	static void __fastcall Draw(DWORD* view, void* EDX_Unused, eModel* model, bMatrix4* local_world, DWORD* light_context, unsigned int flags, bMatrix4* blending_matricies)
	{
		CarRenderInfo_WheelRadius radius = CarRenderInfo_GetWheelRadius(VanillaRenderCarRenderInfo, Wheel);
		if (local_world && VanillaRenderWheelMatrix && radius.lift != 0.0f)
		{
			bMatrix4* world = eFrameMallocMatrix(1);
			if (world)
			{
				bMatrix4 m;
				bIdentity(&m);
				if (Part != WHEEL_DRAW_BRAKE) m.v0.x = m.v2.z = radius.scale;
				eMulMatrix(world, &m, local_world);
				world->v3.x += VanillaRenderWheelMatrix->v2.x * radius.lift; // the car's up axis
				world->v3.y += VanillaRenderWheelMatrix->v2.y * radius.lift;
				world->v3.z += VanillaRenderWheelMatrix->v2.z * radius.lift;
				local_world = world;
			}
		}
		Original(view, nullptr, model, local_world, light_context, flags, blending_matricies);

		if (Part != WHEEL_DRAW_TIRE || Wheel < 2) return;
		float offset = CarRenderInfo_GetBodyKitAttribute(VanillaRenderCarRenderInfo, CT_bStringHash("EXTRA_REAR_TIRE_OFFSET"));
		if (offset == 0.0f || !local_world || !VanillaRenderWheelMatrix) return;

		bMatrix4* extra_world = eFrameMallocMatrix(1);
		if (!extra_world) return;
		*extra_world = *local_world;
		extra_world->v3.x += VanillaRenderWheelMatrix->v0.x * offset; // the car's forward axis
		extra_world->v3.y += VanillaRenderWheelMatrix->v0.y * offset;
		extra_world->v3.z += VanillaRenderWheelMatrix->v0.z * offset;
		Original(view, nullptr, model, extra_world, light_context, flags, blending_matricies);
	}

	static void Install() // after every other hook on the call, which it keeps
	{
		Original = (CarRenderInfo_Render_WheelDraw)injector::GetBranchDestination(Address, true).as_int();
		injector::MakeCALL(Address, Draw, true);
	}
};

void CarRenderInfo_Render_InstallWheelDrawHooks()
{
	CarRenderInfo_Render_WheelDrawHook<0x62871D, 0, WHEEL_DRAW_TIRE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62A084, 1, WHEEL_DRAW_TIRE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62B68D, 2, WHEEL_DRAW_TIRE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62D049, 3, WHEEL_DRAW_TIRE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62959B, 0, WHEEL_DRAW_SPINNER>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62AB64, 1, WHEEL_DRAW_SPINNER>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62C169, 2, WHEEL_DRAW_SPINNER>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62DEA8, 3, WHEEL_DRAW_SPINNER>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62EAC5, 0, WHEEL_DRAW_BRAKE>::Install(); // with the tire's light context
	CarRenderInfo_Render_WheelDrawHook<0x62EB44, 0, WHEEL_DRAW_BRAKE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62F2B0, 1, WHEEL_DRAW_BRAKE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x62FA79, 2, WHEEL_DRAW_BRAKE>::Install();
	CarRenderInfo_Render_WheelDrawHook<0x6304BF, 3, WHEEL_DRAW_BRAKE>::Install();
}

int __fastcall CarRenderInfo_Render(CarRenderInfo* car_render_info, void* EDX_Unused, DWORD* view, void* shaper_lights, bVector3* world_position,
	bMatrix4* body_matrix, bMatrix4* tire_matrices, bMatrix4* brake_matrices, bMatrix4* spinner_matrices, unsigned int extra_render_flags,
	int force_light_state, int reflexion, int tireLOD, int carLOD)
{
	if (!DisableTextureReplacement && !DisableMaterialBasedReplacement) // CarRenderInfo_Render_GetCurrCRICodeCave @ 0x620AF8
		CurrCarRenderInfo = (DWORD*)car_render_info;

	CarRenderInfo* anim_render_info = (CarRenderInfo*)car_render_info->pAnimRenderInfo;
	int car_hash = anim_render_info ? anim_render_info->pCarTypeInfo->CarTypeNameHash : 0;
	int trunk_open = anim_render_info && CarAnimManager_GetLocationState(car_hash, CarSlotAnimLocation::Trunk) != 1;
	int hood_open = anim_render_info && CarAnimManager_GetLocationState(car_hash, CarSlotAnimLocation::Hood) != 1;
	int left_door_open = anim_render_info && CarAnimManager_GetLocationState(car_hash, CarSlotAnimLocation::LeftDoor) != 1;
	int right_door_open = anim_render_info && CarAnimManager_GetLocationState(car_hash, CarSlotAnimLocation::RightDoor) != 1;
	float hood_light = hood_open ? CarAnimManager_GetAnimationTime(car_hash, CarSlotAnimLocation::Hood, 0) : 1.0f;    // 0x620BC9: was 0
	float trunk_light = trunk_open ? CarAnimManager_GetAnimationTime(car_hash, CarSlotAnimLocation::Trunk, 0) : 0.7f; // 0x620C02: was 0
	int show_inner_parts = 1;                                                                                          // 0x620C32: was (in front end)

	Car* car = car_render_info->pCar;
	if (PartDamage_Test && car)
	{
		DWORD* part_damage = Car_GetCarPartDamage((DWORD*)car);
		if (part_damage)
		{
			CarPartDamage_SetDamageAmount(part_damage, 0);
			PartDamage_Test = 0;
		}
	}

	int pixel_size = eView_GetPixelSize(view, world_position, 3.0f);
	if (eGetCurrentViewMode() == EVIEWMODE_TWOH && *(int*)_TheGameFlowManager != GAMEFLOW_STATE_FRONTEND)
	{
		pixel_size = (int)((float)pixel_size * CarTwoPlayerLODFactor);
		carLOD = tireLOD = CARPART_LOD_B;
	}
	if (pixel_size < 4) return 0;

	CarDriver* controls = car ? car->pControls : nullptr;
	bVector3* camera_position = eView_CameraPosition(view);
	bool in_front_end = *(int*)_TheGameFlowManager == GAMEFLOW_STATE_FRONTEND;
	bool racing = *(int*)_TheGameFlowManager == GAMEFLOW_STATE_RACING;

	DWORD* light_context = (DWORD*)eFrameMalloc(LIGHT_CONTEXT_SIZE);
	bMatrix4* local_world = eFrameMallocMatrix(1);
	bMatrix4* cpy_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_identity = eFrameMallocMatrix(1);
	if (!light_context || !local_world || !cpy_local_world || !biased_local_world || !biased_identity) return 0;

	bCopy(local_world, body_matrix);
	local_world->v3 = bVector4(world_position->x, world_position->y, world_position->z, 1.0f);
	if (reflexion && !in_front_end && car)
	{
		float elevation = TopologyCoordinate_GetElevation((void*)car->mTopology, world_position, nullptr, nullptr, nullptr);
		local_world->v3.z = elevation - (world_position->z - elevation); // mirrored under the road
	}
	if (reflexion) CarRenderInfo_ApplyReflectionOffset(car_render_info, local_world);
	if (!eView_GetVisibleState(view, &car_render_info->AABBMin, &car_render_info->AABBMax, local_world)) return 0;

	bVector4 camera_world_position(camera_position->x, camera_position->y, camera_position->z, 1.0f);

	if (PrintQueryLightMat) PrintLightQuery = 1;
	if (car) *cpy_local_world = *Car_GetRenderBodyMatrix((DWORD*)car, (char)eView_ID(view));
	else bCopy(cpy_local_world, body_matrix);
	cpy_local_world->v3 = bVector4(world_position->x, world_position->y, world_position->z, 1.0f);
	if (racing) eRemoveDynamicLightPack((DWORD*)car_render_info->CarLights);
	DWORD base_light_context[LIGHT_CONTEXT_SIZE / 4];
	elResetLightContext(base_light_context);
	elSetupLights(base_light_context, shaper_lights, world_position, nullptr, hack_man_matrix, view);
	elCloneLightContext(light_context, cpy_local_world, hack_man_matrix, &camera_world_position, view, base_light_context);
	if (DisableTrafficCarReflections) CarRenderInfo_SetTrafficCarReflection(car, light_context, base_light_context);
	car_render_info->AmbientColour = *(bVector3*)LightContext_Lights(light_context);
	if (racing) eAddDynamicLightPack((DWORD*)car_render_info->CarLights);
	if (PrintQueryLightMat) PrintLightQuery = 0;

	if (!DisableTextureReplacement) CarRenderInfo_UpdateLightStateTextures(car_render_info, nullptr); // 0x621079
	else CarRenderInfo_UpdateLightStateTextures_Game((DWORD*)car_render_info);

	CarDamage* damage = car ? car->pDamage : nullptr;
	unsigned int env_flag = (!EnableEnvMap || (float)pixel_size < DisableEnvMapSize) ? 1 : 0;

	int body_lod = carLOD, tire_lod_wanted = tireLOD;
	while ((float)pixel_size < CarBodyLodSwapSize[body_lod])
	{
		body_lod++;
		tire_lod_wanted++;
	}
	if (IsInShowcase())
		body_lod = tire_lod_wanted = CARPART_LOD_A;
	else if (body_lod > CARPART_LOD_C)
	{
		body_lod = CARPART_LOD_D;
		if (car && car->NumWheelsOnGround == 0 && car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_UNDERNEATH].IsVisible)
			body_lod = CARPART_LOD_C;
	}
	if (ForceLODA(car_render_info->pRideInfo)) body_lod = tire_lod_wanted = CARPART_LOD_A;
	if (ForceCarLOD != CARPART_LOD_OFF) body_lod = ForceCarLOD;
	if (ForceTireLOD != CARPART_LOD_OFF) tire_lod_wanted = ForceTireLOD;
	if (body_lod == CARPART_LOD_OFF)
	{
		if (tire_lod_wanted == CARPART_LOD_OFF) return 0;
	}
	else if (body_lod >= CARPART_LOD_B) extra_render_flags |= 0x800;

	bMatrix4 world_local;
	bVector3 camera_eye;
	bInvertMatrix(&world_local, local_world);
	bMulMatrix(&camera_eye, &world_local, camera_position);
	float distance = bDistBetween((float*)camera_position, (float*)&local_world->v3);
	if (body_lod == CARPART_LOD_A && distance < NearCameraDistance && eView_ID(view) == EVIEW_PLAYER1)
	{
		camera_eye.z += 0.5f;
		if (bBoundingBoxIsInside(&car_render_info->AABBMin, &car_render_info->AABBMax, &camera_eye, 0.0f)) return 0;
		camera_eye.z -= 0.5f;
	}
	CarPartCuller_CullParts((DWORD*)&car_render_info->TheCarPartCuller, &camera_eye, controls ? controls->Steering : 0);

	bCopy(biased_local_world, local_world);
	biased_local_world->v3.z += fCarFudgeElevation;
	bMatrix4 wheel_local_world = *biased_local_world; // tires and brakes stay put
	CarRenderInfo_ApplyBodyKitStance(car_render_info, biased_local_world);
	float bias = (distance - fCarFudgeBias) / distance;
	Player* player = (Player*)Player_pPlayersByIndex[0];
	if (player && player->field_238 && *(int*)((BYTE*)player->field_238 + 0xC) != 1)
		bias = (distance - fCarFudgeBiasNoTarget) / distance;

	// shadows
	if (!reflexion)
	{
		bCopy_Position(biased_identity, eMathIdentityMatrix, world_position);
		eView_BiasMatrixForZSorting(view, biased_identity, bias);
		bMatrix4 pre_translate;
		bIdentity(&pre_translate);
		pre_translate.v3 = bVector4(-world_position->x, -world_position->y, -world_position->z, 1.0f);
		eMulMatrix(biased_identity, &pre_translate, biased_identity);

		ShadowGroundPosition = *world_position;
		if (car) ShadowGroundPosition.z = TopologyCoordinate_GetElevation((void*)car->mTopology, &ShadowGroundPosition, nullptr, ShadowGroundNormal, nullptr);
		bVector3 car_centre;
		float fade = CarRenderInfo_GetShadowFade(car, local_world, &car_centre);
		CarRenderInfo_DrawKeithProjShadow(car_render_info, view, world_position, local_world, biased_identity, body_lod, pixel_size, fade);
		CarRenderInfo_DrawAmbientShadow(car_render_info, world_position, local_world, biased_identity, fade, &car_centre, true);
	}

	// body parts
	unsigned int body_render_flags = racing ? 0x8000 : 0;
	unsigned int body_flags = extra_render_flags | env_flag | body_render_flags;
	int material_carskin = (int)car_render_info->LightMaterial_CarSkin;
	int material_carbon = (int)car_render_info->LightMaterial_Carbon;
	int material_spoiler = car_render_info->LightMaterial_Spoiler ? (int)car_render_info->LightMaterial_Spoiler : material_carskin;
	int material_roof = car_render_info->LightMaterial_Roof ? (int)car_render_info->LightMaterial_Roof : material_carskin;
	int material_mirror = car_render_info->LightMaterial_Mirror ? (int)car_render_info->LightMaterial_Mirror : material_carskin;
	RideInfo* ride_info = car_render_info->pRideInfo;
	int has_wide_body = CarPart_GetUpgradeLevel(ride_info->mPartsTable[CARSLOTID_WIDE_BODY]) != 0;
	int car_type = ride_info->Type;

	left_door_open |= damage && TheCarDamageMap_LeftDoor && damage->LeftDoor > CarPartDamageCutoff;
	right_door_open |= damage && TheCarDamageMap_RightDoor && damage->RightDoor > CarPartDamageCutoff;

	bMatrix4* trunk_matrix = nullptr, * left_door_matrix = nullptr, * right_door_matrix = nullptr;
	for (int slot = CARSLOTID_MODEL_FIRST; slot < CARSLOTID_MODEL_NUM; slot++)
	{
		switch (slot) // drawn further down
		{
		case CARSLOTID_LEFT_SIDE_MIRROR: case CARSLOTID_RIGHT_SIDE_MIRROR: case CARSLOTID_ROOF:
		case CARSLOTID_SPOILER: case CARSLOTID_ENGINE: case CARSLOTID_EXHAUST:
			continue;
		}
		if (slot >= CARSLOTID_FRONT_BRAKE && slot <= CARSLOTID_TRUNK_AUDIO_COMP_11) // brakes, wheels, spinner, mirrors, plate, trunk audio
			continue;
		for (int piece = 0; piece < 2; piece++)
		{
			eModel** lods = car_render_info->mCarPartModels[slot][piece];
			eModel* model = lods[0] ? lods[body_lod] : nullptr;
			if (!model) continue;

			int draw = ride_info->mPartsEnabled[slot];
			int damage_index = GetCarDamageWobblingPartFromCAR_SLOT_ID(slot);
			int material = material_carskin;
			bool lod_ok = true;
			switch (slot)
			{
			case CARSLOTID_FRONT_BUMPER:
				if (car_render_info->CarbonFrontBumper) material = material_carbon;
				lod_ok = body_lod < CARPART_LOD_D;
				break;
			case CARSLOTID_REAR_BUMPER:
				if (car_render_info->CarbonRearBumper) material = material_carbon;
				lod_ok = body_lod < CARPART_LOD_D;
				break;
			case CARSLOTID_WIDE_BODY:
				if (car_render_info->CarbonWideBody) material = material_carbon;
				break;
			case CARSLOTID_TOP:
			{
				// sunroof cars: piece 1 with a roof part installed, piece 0 without
				bool roof_installed = HasSunroof(car_type) && CarPart_GetUpgradeLevel(ride_info->mPartsTable[CARSLOTID_ROOF]);
				if (piece == (roof_installed ? 0 : 1)) draw = 0;
				draw &= 1;
				break;
			}
			case CARSLOTID_HOOD:
				if (car_render_info->CarbonHood) material = material_carbon;
				draw = piece == 1 ? body_lod <= CARPART_LOD_A : 1;
				lod_ok = body_lod < CARPART_LOD_D;
				break;
			case CARSLOTID_TRUNK:
				if (*(int*)_DrawTrunkAudio) draw = 0;
				if (car_render_info->CarbonTrunk) material = material_carbon;
				lod_ok = body_lod < CARPART_LOD_D;
				break;
			case CARSLOTID_SKIRT:
				lod_ok = body_lod < CARPART_LOD_D;
				break;
			case CARSLOTID_DOOR_LEFT:
			case CARSLOTID_DOOR_RIGHT:
				if (CFDoorsFix ? car_render_info->CarbonDoors : car_render_info->CarbonWideBody) material = material_carbon; // 0x6231FD
				draw &= 1;
				lod_ok = !(has_wide_body && body_lod > CARPART_LOD_C);
				break;
			case CARSLOTID_DOOR_PANEL_LEFT:
				draw = left_door_open || show_inner_parts;
				damage_index = 4;
				lod_ok = body_lod <= CARPART_LOD_A;
				break;
			case CARSLOTID_DOOR_PANEL_RIGHT:
				draw = right_door_open || show_inner_parts;
				damage_index = 5;
				lod_ok = body_lod <= CARPART_LOD_A;
				break;
			case CARSLOTID_DOOR_SILL_LEFT:
				draw = left_door_open || show_inner_parts;
				lod_ok = body_lod <= CARPART_LOD_A;
				break;
			case CARSLOTID_DOOR_SILL_RIGHT:
				draw = right_door_open || show_inner_parts;
				lod_ok = body_lod <= CARPART_LOD_A;
				break;
			case CARSLOTID_HOOD_UNDER:
				draw = hood_open;
				break;
			case CARSLOTID_TRUNK_UNDER:
				if (*(int*)_DrawTrunkAudio) continue;
				draw = show_inner_parts ? (trunk_open || ShowTrunkUnderInFE(car_type)) : trunk_open; // 0x62331B
				lod_ok = body_lod <= CARPART_LOD_A;
				break;
			default:
				draw &= 1;
				break;
			}
			if (!lod_ok || !draw) continue;

			// fender/quarter with the carbon body kit, CARBONFIBRE_<SOURCE> parts (0x623197 in the game's Render)
			if (CarbonFibre_IsSlotCarbon(car_render_info, slot)) material = material_carbon;

			model->ReplaceLightMaterial(STRINGHASH_CARSKIN, material);
			model->ReplaceLightMaterial(STRINGHASH_WINDSHIELD, (int)car_render_info->LightMaterial_WindowTint);
			model->ReplaceLightMaterial(STRINGHASH_CARSKIN_CARBONFIBRE, car_render_info->CarbonBodyKit ? material_carbon : material_carskin);

			// CarRenderInfo_Render_AnimLocationForExtraAttachmentCodeCave @ 0x623458
			PartAnim_RenderCarRenderInfo = (DWORD*)car_render_info;
			PartAnim_RenderSlotPiece = slot * 2 + piece;
			int location = AnimLocationForExtraAttachment(car_type, slot, GetCarSlotAnim(slot, piece));
			if (slot == CARSLOTID_DECAL_REAR_WINDOW)
			{
				if (LinkRearWindowDecalToTrunk(car_type)) location = CarSlotAnimLocation::Trunk; // 0x623479
			}
			else if (slot == CARSLOTID_HEADLIGHT && car_type == CAR_TYPE_POPUP_HEADLIGHTS)
				location = CarSlotAnimLocation::Hood;

			int part_location = PartAnim_GetPartAnimLocation((DWORD*)ride_info->mPartsTable[slot], piece);
			if (part_location != PARTANIM_LOCATION_UNKNOWN) location = part_location;

			int state = anim_render_info ? CarAnimManager_GetLocationState(car_hash, location) : 1;
			if (state != 1 && state != -1)
			{
				int anim_piece = (part_location == PARTANIM_LOCATION_UNKNOWN && slot == CARSLOTID_HEADLIGHT && car_type == CAR_TYPE_POPUP_HEADLIGHTS && car_render_info->mHoodVertSplit) ? 1 : piece;
				bMatrix4 stance_local_world = *local_world; // the hinges move with the body
				CarRenderInfo_ApplyBodyKitStance(car_render_info, &stance_local_world);
				bMatrix4* anim = CarRenderInfo_GetAnimatedPartMatrix(car_hash, location, anim_piece, lods[0], &stance_local_world, biased_local_world);
				if (!anim) return 0;
				if (slot == CARSLOTID_TRUNK) trunk_matrix = anim;
				else if (slot == CARSLOTID_DOOR_LEFT) left_door_matrix = anim;
				else if (slot == CARSLOTID_DOOR_RIGHT) right_door_matrix = anim;
				CarRenderInfo_RenderPart(view, model, anim, light_context, body_flags);
			}
			else if (!damage || !CarPartDamage_IsPartDamaged((DWORD*)damage, damage_index))
			{
				CarRenderInfo_RenderPart(view, model, biased_local_world, light_context, body_flags);
			}
			else if (!RenderRewriteNoDamagedPartAlloc && !eFrameMallocMatrix(1))
			{
				return 0; // the game allocates a matrix for a damaged part and draws nothing
			}
		}
	}

	// exhaust tips and license plates on their markers (LOD A models)
	CarRenderInfo_RenderMarkerParts(car_render_info, view, light_context, biased_local_world, trunk_matrix, body_lod, reflexion, body_flags, true);

	// spoiler, roof scoop, mirrors
	if (body_lod < CARPART_LOD_D)
	{
		bMatrix4* spoiler_world = eFrameMallocMatrix(2);
		for (int piece = 0; spoiler_world && piece < 2; piece++)
		{
			eModel* spoiler = car_render_info->mCarPartModels[CARSLOTID_SPOILER][piece][body_lod];
			if (!spoiler) continue;
			bMatrix4* where = biased_local_world;
			if (car_render_info->SpoilerPositionMarker)
			{
				eMulMatrix(&spoiler_world[piece], &car_render_info->SpoilerPositionMarker->Matrix, (trunk_matrix && piece == 0) ? trunk_matrix : biased_local_world);
				where = &spoiler_world[piece];
			}
			spoiler->ReplaceLightMaterial(STRINGHASH_CARSKIN, material_spoiler);
			CarRenderInfo_RenderPart(view, spoiler, where, light_context, body_flags);
		}

		bMatrix4* roof_world = eFrameMallocMatrix(1);
		if (roof_world)
		{
			bMatrix4* where = biased_local_world;
			if (car_render_info->RoofScoopPositionMarker)
			{
				eMulMatrix(roof_world, &car_render_info->RoofScoopPositionMarker->Matrix, biased_local_world);
				where = roof_world;
			}
			for (int piece = 0; piece < 2; piece++)
			{
				eModel* scoop = car_render_info->mCarPartModels[CARSLOTID_ROOF][piece][body_lod];
				if (!scoop) continue;
				scoop->ReplaceLightMaterial(STRINGHASH_CARSKIN, material_roof);
				CarRenderInfo_RenderPart(view, scoop, where, light_context, body_flags);
			}
		}

		if (CarPart_GetUpgradeLevel(ride_info->mPartsTable[CARSLOTID_WING_MIRROR]))
		{
			// aftermarket mirrors on the body mirror markers, following the doors
			for (int side = 0; side < 2; side++)
			{
				bMatrix4* mirror_world = eFrameMallocMatrix(1);
				ePositionMarker* marker = side == 0 ? car_render_info->MirrorBodyLeftPositionMarker : car_render_info->MirrorBodyRightPositionMarker;
				eModel* mirror = car_render_info->mCarPartModels[CARSLOTID_WING_MIRROR][side][body_lod];
				if (!mirror_world || !marker || !mirror) continue;
				*mirror_world = marker->Matrix;
				if (side == 1) mirror_world->v1.y = -mirror_world->v1.y;
				bool broken = damage && (side == 0 ? TheCarDamageMap_LeftMirror : TheCarDamageMap_RightMirror)
					&& (side == 0 ? damage->LeftMirror : damage->RightMirror) > CarPartDamageCutoff;
				if (broken) continue;
				bMatrix4* door = side == 0 ? left_door_matrix : right_door_matrix;
				eMulMatrix(mirror_world, mirror_world, door ? door : biased_local_world);
				mirror->ReplaceLightMaterial(STRINGHASH_MIRROR, material_mirror);
				CarRenderInfo_RenderPart(view, mirror, mirror_world, light_context, body_flags);
			}
		}
		else
		{
			// stock mirrors: piece 0 left, piece 1 right
			for (int piece = 0; piece < 2; piece++)
			{
				eModel* stock = car_render_info->mCarPartModels[CARSLOTID_WING_MIRROR][piece][body_lod];
				if (!stock) continue;
				bMatrix4* door = piece == 0 ? left_door_matrix : right_door_matrix;
				bMatrix4* where;
				if (RenderRewriteStockMirrorsPerDoor) where = door;
				else where = left_door_matrix ? door : nullptr; // the game: follow the doors only while the left one animates
				if (!where) where = biased_local_world;
				stock->ReplaceLightMaterial(STRINGHASH_CARSKIN, material_mirror);
				CarRenderInfo_RenderPart(view, stock, where, light_context, body_flags);
			}
		}
	}

	// wheel matrices
	float standard_width = *(float*)_WheelStandardWidth;
	float front_brake_marker = TweakBrakeMarkerY[0] != 0.0f ? TweakBrakeMarkerY[0] : car_render_info->WheelBrakeMarkerY[0];
	float rear_brake_marker = TweakBrakeMarkerY[1] != 0.0f ? TweakBrakeMarkerY[1] : car_render_info->WheelBrakeMarkerY[1];
	CarRenderInfo_WheelCamber camber = CarRenderInfo_GetWheelCamber(car_render_info, body_lod, false);

	bMatrix4 trans_pivot[4], trans_axle[4], brake_axle[4], spinner_axle[4];
	for (int w = 0; w < 4; w++)
	{
		float width = car_render_info->WheelWidths[w];
		float y_offset = car_render_info->WheelYRenderOffset[w][has_wide_body];
		float spinner_offset = car_render_info->WheelSpinnerOffset[w][has_wide_body];
		float brake_marker = w >= 2 ? rear_brake_marker : front_brake_marker;
		float pivot_y = width * WheelPivotTranslationAmount; // the game: 0 when the width is 0
		if (width == 0.0f) width = standard_width;
		if (RenderRewriteWheelPivotUsesFallbackWidth) pivot_y = width * WheelPivotTranslationAmount;
		float scale = width / standard_width;

		bIdentity(&trans_pivot[w]);
		bIdentity(&trans_axle[w]);
		bIdentity(&brake_axle[w]);
		bIdentity(&spinner_axle[w]);
		CarRenderInfo_WheelRadius radius = CarRenderInfo_GetWheelRadius(car_render_info, w);
		trans_pivot[w].v0.x = radius.scale;
		trans_pivot[w].v1.y = scale;
		trans_pivot[w].v2.z = radius.scale;
		trans_pivot[w].v3.y = -pivot_y;
		trans_axle[w].v3.z = spinner_axle[w].v3.z = brake_axle[w].v3.z = radius.lift;
		float axle_y = -(y_offset >= 0.0f ? y_offset - pivot_y : pivot_y + y_offset);
		trans_axle[w].v3.y = axle_y;
		spinner_axle[w].v3.y = y_offset >= 0.0f ? axle_y - spinner_offset : axle_y + spinner_offset;
		float brake_pivot = brake_marker != 0.0f ? scale * brake_marker : pivot_y;
		brake_axle[w].v3.y = y_offset >= 0.0f ? -(y_offset - brake_pivot) : -(y_offset + brake_pivot);
		if (w < 2 || camber.angle[w])
		{
			trans_axle[w].v3.z -= camber.push_down[w];
			spinner_axle[w].v3.z -= camber.push_down[w];
			brake_axle[w].v3.z -= camber.push_down[w];
		}
		tire_matrices[w].v3.y = 0.0f;
		brake_matrices[w].v3.y = 0.0f;
		spinner_matrices[w].v3.y = 0.0f;
	}

	// tires and spinners
	bool has_spinners[2] = {
		car_render_info->mCarPartModels[CARSLOTID_FRONT_WHEEL][1][CARPART_LOD_A] != nullptr,
		car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][1][CARPART_LOD_A] != nullptr };
	DWORD* tire_light_context = nullptr;
	int tire_visible[4] = {};
	if (ride_info->mPartsEnabled[CARSLOTID_FRONT_WHEEL] && body_lod <= CARPART_LOD_C)
	{
		bMatrix4* tire_world = eFrameMallocMatrix(4);
		bMatrix4* spinner_world = eFrameMallocMatrix(4);
		tire_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);
		DWORD* spinner_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);
		if (tire_world && tire_light_context && spinner_world && spinner_light_context)
		{
			for (int w = 0; w < 4; w++)
				tire_visible[w] = car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_TIRE_FL + w].IsVisible && (!car || car->WheelAttached[w]);
			int tire_lod = tire_lod_wanted > CARPART_LOD_C ? CARPART_LOD_C : tire_lod_wanted;
			bMatrix4 flip;
			bIdentity(&flip);
			eRotateZ(&flip, &flip, 0x8000);

			// piece 0 tire and rim, piece 1 spinner
			eModel* front_models[2], * rear_models[2];
			for (int piece = 0; piece < 2; piece++)
			{
				front_models[piece] = car_render_info->mCarPartModels[CARSLOTID_FRONT_WHEEL][piece][tire_lod];
				rear_models[piece] = car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][piece][tire_lod];
			}
			CarRenderInfo_PaintRims(front_models[0], rear_models[0], car_render_info->LightMaterial_WheelRim);
			CarRenderInfo_PaintRims(front_models[1], rear_models[1], car_render_info->LightMaterial_Spinner);
			float extra_rear_tire_offset = CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("EXTRA_REAR_TIRE_OFFSET"));

			for (int w = 0; w < 4; w++)
			{
				if (!tire_visible[w]) continue;
				bool front = w < 2, left = w == 0 || w == 3;
				bMatrix4* axles[2] = { &trans_axle[w], &spinner_axle[w] };
				bMatrix4* inputs[2] = { &tire_matrices[w], &spinner_matrices[w] };
				bMatrix4* outputs[2] = { &tire_world[w], &spinner_world[w] };
				DWORD* contexts[2] = { tire_light_context + w * (LIGHT_CONTEXT_SIZE / 4), spinner_light_context + w * (LIGHT_CONTEXT_SIZE / 4) };
				for (int piece = 0; piece < 2; piece++)
				{
					if (piece == 1 && !has_spinners[front ? 0 : 1]) break;
					bMatrix4 cambered;
					bMatrix4* wheel_matrix = inputs[piece];
					if (camber.angle[w])
					{
						CarRenderInfo_CamberMatrix(&cambered, wheel_matrix, camber.angle[w]);
						wheel_matrix = &cambered;
					}
					bMatrix4 m;
					if (left) eMulMatrix(&m, &trans_pivot[w], &flip);
					else m = trans_pivot[w];
					eMulMatrix(&m, &m, wheel_matrix);
					eMulMatrix(&m, &m, axles[piece]);
					eMulMatrix(outputs[piece], &m, &wheel_local_world);
					CarRenderInfo_CloneWheelLightContext(contexts[piece], outputs[piece], hack_man_matrix, &camera_world_position, view, base_light_context);

					eModel* model = front ? front_models[piece] : rear_models[piece];
					if (piece == 0)
					{
						if (!front) model = CarRenderInfo_GetRearTireModel(car_render_info, model, tire_lod, outputs[0], view, true);
						CarRenderInfo_RenderPart(view, model, outputs[0], contexts[0], extra_render_flags | env_flag | body_render_flags, true);
					}
					else
					{
						CarRenderInfo_RenderPart(view, model, outputs[1], contexts[1], extra_render_flags | env_flag);
					}

					// EXTRA_REAR_TIRE_OFFSET: a second rear tire (and spinner) shifted along the car, for dually and tandem trucks
					if (!front && extra_rear_tire_offset != 0.0f)
					{
						bMatrix4* extra_world = eFrameMallocMatrix(1);
						if (extra_world)
						{
							m.v3.x += extra_rear_tire_offset;
							eMulMatrix(extra_world, &m, &wheel_local_world);
							CarRenderInfo_RenderPart(view, model, extra_world, contexts[piece], extra_render_flags | env_flag | (piece == 0 ? body_render_flags : 0), piece == 0);
						}
					}
				}
			}
		}
	}

	// brakes
	CarPart* front_brake_part = ride_info->mPartsTable[CARSLOTID_FRONT_BRAKE];
	if (body_lod <= CARPART_LOD_B && front_brake_part && car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][0][CARPART_LOD_A])
	{
		int brake_visible[4];
		for (int w = 0; w < 4; w++)
			brake_visible[w] = car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_BRAKE_FL + w].IsVisible;
		bMatrix4* brake_world = nullptr;
		DWORD* brake_light_context = nullptr;
		if (brake_visible[0] | brake_visible[1] | brake_visible[2] | brake_visible[3])
		{
			brake_world = eFrameMallocMatrix(4);
			brake_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);
		}
		if (brake_world && brake_light_context)
		{
			int rear_piece = CarPart_GetUpgradeLevel(front_brake_part) == 0; // stock brakes use piece 1 at the back
			eModel* front_brake = car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][0][CARPART_LOD_A]; // 0x62E01D: LOD A in game too
			eModel* rear_brake = car_render_info->mCarPartModels[CARSLOTID_FRONT_BRAKE][rear_piece][CARPART_LOD_A];
			for (eModel* brake : { front_brake, rear_brake })
			{
				CarRenderInfo_PaintCaliper(brake, car_render_info->LightMaterial_Caliper);
			}
			bMatrix4 brake_mirror;
			bIdentity(&brake_mirror);
			brake_mirror.v0.x = BrakeMirrorX;
			brake_mirror.v1.y = BrakeMirrorY;
			brake_mirror.v2.z = BrakeMirrorZ;

			// RotatingBrakeDiscs: the rotor is drawn a second time on the tire matrix, which is the brake matrix with the wheel's spin
			bool rotating_discs = CarConfigs[ride_info->Type].RenderInfo.RotatingBrakeDiscs;
			bMatrix4* rotor_world = rotating_discs ? eFrameMallocMatrix(4) : nullptr;
			DWORD* rotor_light_context = rotating_discs ? (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE) : nullptr;
			if (!rotor_world || !rotor_light_context) rotating_discs = false;

			for (int w = 0; w < 4; w++)
			{
				if (!brake_visible[w]) continue;
				bool front = w < 2, left = w == 0 || w == 3;
				bMatrix4* brake_matrix = &brake_matrices[w];
				bMatrix4 cambered;
				if (camber.angle[w])
				{
					if (RenderRewriteBrakeCamberOnCopy || !front)
					{
						CarRenderInfo_CamberMatrix(&cambered, brake_matrix, camber.angle[w]);
						brake_matrix = &cambered;
					}
					else
					{
						CarRenderInfo_CamberMatrix(brake_matrix, brake_matrix, camber.angle[w]); // the game: in place
					}
				}
				bMatrix4 m;
				if (left) eMulMatrix(&m, &brake_mirror, brake_matrix);
				else m = *brake_matrix;
				eMulMatrix(&m, &m, &brake_axle[w]);
				eMulMatrix(&brake_world[w], &m, &wheel_local_world);

				eModel* brake = front ? front_brake : rear_brake;
				if (!brake) continue;
				brake->AttachReplacementTextureTable(left ? (DWORD*)car_render_info->BrakeLeftReplacementTextureTable : (DWORD*)car_render_info->BrakeRightReplacementTextureTable, 2, 0);
				DWORD* context = tire_light_context ? tire_light_context + w * (LIGHT_CONTEXT_SIZE / 4) : nullptr;
				if (!(tire_visible[w] && racing) || !context || rotating_discs) // the tire's context spins with it, so a still caliper gets its own
				{
					context = brake_light_context + w * (LIGHT_CONTEXT_SIZE / 4);
					CarRenderInfo_CloneWheelLightContext(context, &brake_world[w], hack_man_matrix, &camera_world_position, view, base_light_context);
				}

				if (!rotating_discs)
				{
					CarRenderInfo_RenderPart(view, brake, &brake_world[w], context, extra_render_flags | body_render_flags);
					continue;
				}

				// Caliper: everything but the rotor, on the brake matrix
				CurrentBrakeRenderPass = BRAKE_RENDER_PASS_CALIPER;
				CarRenderInfo_RenderPart(view, brake, &brake_world[w], context, extra_render_flags | body_render_flags);

				// Rotor: built like the brake, but from the tire matrix
				bMatrix4* rotor_matrix = &tire_matrices[w];
				bMatrix4 rotor_cambered;
				if (camber.angle[w])
				{
					CarRenderInfo_CamberMatrix(&rotor_cambered, rotor_matrix, camber.angle[w]);
					rotor_matrix = &rotor_cambered;
				}
				bMatrix4 r;
				if (left) eMulMatrix(&r, &brake_mirror, rotor_matrix);
				else r = *rotor_matrix;
				eMulMatrix(&r, &r, &brake_axle[w]);
				eMulMatrix(&rotor_world[w], &r, &wheel_local_world);

				DWORD* rotor_context = rotor_light_context + w * (LIGHT_CONTEXT_SIZE / 4);
				CarRenderInfo_CloneWheelLightContext(rotor_context, &rotor_world[w], hack_man_matrix, &camera_world_position, view, base_light_context);

				CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ROTOR;
				CarRenderInfo_RenderPart(view, brake, &rotor_world[w], rotor_context, extra_render_flags | body_render_flags);
				CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ALL;
			}
		}
	}

	// engine (CarRenderInfo_Render_ShowEngineAttrCodeCave @ 0x6304C4: a SHOWENGINE hood shows it too)
	CarPart* hood_part = ride_info->mPartsTable[CARSLOTID_HOOD];
	if (hood_open || (hood_part && CarPart_GetAppliedAttributeUParam((DWORD*)hood_part, CT_bStringHash("SHOWENGINE"), 0)))
	{
		CarPart* engine_part = ride_info->mPartsTable[CARSLOTID_ENGINE];
		DWORD* engine_light_context = CarRenderInfo_MakePartLightContext(light_context, EngineLightScale * hood_light,
			car_render_info->EngineNeonColour.CurrentColour, EngineNeonScale * hood_light, CarPart_GetUpgradeLevel(engine_part) == 3);
		for (int piece = 0; engine_light_context && piece < 2; piece++)
		{
			eModel* engine = car_render_info->mCarPartModels[CARSLOTID_ENGINE][piece][CARPART_LOD_A];
			if (!engine) continue;
			engine->ReplaceLightMaterial(STRINGHASH_CARSKIN, material_carskin);
			CarRenderInfo_RenderPart(view, engine, biased_local_world, piece == 0 ? engine_light_context : light_context, extra_render_flags | body_render_flags);
		}
	}

	// trunk audio (player cars only)
	CarPart* audio_part = ride_info->mPartsTable[CARSLOTID_TRUNK_AUDIO];
	if ((!car || car->pDriverInfo->DriverType == 1) && audio_part)
	{
		int audio_level = CarPart_GetUpgradeLevel(audio_part);
		DWORD* trunk_light_context = CarRenderInfo_MakePartLightContext(light_context, TrunkLightScale * trunk_light,
			car_render_info->TrunkNeonColour.CurrentColour, TrunkNeonScale * trunk_light, audio_level == 3);
		if (!trunk_light_context) return 0;
		int comp_piece = audio_level > 1;
		unsigned int in_game_flag = racing && !IsInShowcase();
		for (int piece = 0; piece < 2; piece++) // the trunk box
		{
			eModel* box = &car_render_info->TrunkAudioModels[piece][0];
			if (!box->Solid) continue;
			box->ReplaceLightMaterial(STRINGHASH_CARSKIN, material_carskin);
			box->ReplaceLightMaterial(STRINGHASH_AUDIO, CarRenderInfo_IsTrunkBoxPainted(audio_part) ? (int)car_render_info->LightMaterial_Audio : material_carskin);
			CarRenderInfo_RenderPart(view, box, biased_local_world, piece == 0 ? trunk_light_context : light_context, extra_render_flags | body_render_flags | in_game_flag);
		}
		const int num_comps = CARSLOTID_TRUNK_AUDIO_COMP_11 - CARSLOTID_TRUNK_AUDIO_COMP_0 + 1;
		bMatrix4* comp_world = eFrameMallocMatrix(num_comps);
		ePositionMarker** markers = car_render_info->TrunkAudioCompMarkers;
		for (int c = 0; comp_world && c < num_comps; c++)
		{
			if (!markers[c]) continue;
			eMulMatrix(&comp_world[c], &markers[c]->Matrix, biased_local_world);
			eModel* comp = &car_render_info->TrunkAudioCompModels[c][comp_piece][0]; // 0x630C27: the real components in game too
			if (!comp->Solid) continue;
			comp->ReplaceLightMaterial(STRINGHASH_CARSKIN, (int)car_render_info->LightMaterial_Audio);
			CarRenderInfo_RenderPart(view, comp, &comp_world[c], trunk_light_context, body_render_flags | extra_render_flags);
		}
	}
	return 1;
}

void __fastcall CarRenderInfo_RenderFast(CarRenderInfo* car_render_info, void* EDX_Unused, DWORD* view, void* shaper_lights, bVector3* world_position,
	bMatrix4* body_matrix, bMatrix4* tire_matrices, bMatrix4* brake_matrices, bMatrix4* spinner_matrices, unsigned int extra_render_flags,
	int force_light_state, int reflexion, int tireLOD, int carLOD)
{
	if (!DisableTextureReplacement && !DisableMaterialBasedReplacement) // CarRenderInfo_RenderFast_GetCurrCRICodeCave @ 0x6162FD
		CurrCarRenderInfo = (DWORD*)car_render_info;

	int pixel_size = eView_GetPixelSize(view, world_position, 3.0f);
	if (eGetCurrentViewMode() == EVIEWMODE_TWOH && *(int*)_TheGameFlowManager != GAMEFLOW_STATE_FRONTEND)
	{
		pixel_size = (int)((float)pixel_size * CarTwoPlayerLODFactor);
		carLOD = tireLOD = CARPART_LOD_B;
	}
	if (pixel_size < 4) return;

	Car* car = car_render_info->pCar;
	CarDriver* controls = car ? car->pControls : nullptr;
	bVector3* camera_position = eView_CameraPosition(view);
	bool racing = *(int*)_TheGameFlowManager == GAMEFLOW_STATE_RACING;

	DWORD* light_context = (DWORD*)eFrameMalloc(LIGHT_CONTEXT_SIZE);
	bMatrix4* local_world = eFrameMallocMatrix(1);
	bMatrix4* cpy_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_local_world = eFrameMallocMatrix(1);
	bMatrix4* biased_identity = eFrameMallocMatrix(1);
	if (!light_context || !local_world || !cpy_local_world || !biased_local_world || !biased_identity) return;

	bCopy(local_world, body_matrix);
	local_world->v3 = bVector4(world_position->x, world_position->y, world_position->z, 1.0f);
	if (reflexion) CarRenderInfo_ApplyReflectionOffset(car_render_info, local_world);
	if (!eView_GetVisibleState(view, &car_render_info->AABBMin, &car_render_info->AABBMax, local_world)) return;
	bVector4 camera_world_position(camera_position->x, camera_position->y, camera_position->z, 1.0f);

	if (PrintQueryLightMat) PrintLightQuery = 1;
	if (car) *cpy_local_world = *Car_GetRenderBodyMatrix((DWORD*)car, (char)eView_ID(view));
	else bCopy(cpy_local_world, body_matrix);
	cpy_local_world->v3 = bVector4(world_position->x, world_position->y, world_position->z, 1.0f);
	if (racing) eRemoveDynamicLightPack((DWORD*)car_render_info->CarLights);
	DWORD base_light_context[LIGHT_CONTEXT_SIZE / 4];
	elResetLightContext(base_light_context);
	elSetupLights(base_light_context, shaper_lights, world_position, nullptr, hack_man_matrix, view);
	elCloneLightContext(light_context, cpy_local_world, hack_man_matrix, &camera_world_position, view, base_light_context);
	if (DisableTrafficCarReflections) CarRenderInfo_SetTrafficCarReflection(car, light_context, base_light_context);
	car_render_info->AmbientColour = *(bVector3*)LightContext_Lights(light_context);
	if (racing) eAddDynamicLightPack((DWORD*)car_render_info->CarLights);
	if (PrintQueryLightMat) PrintLightQuery = 0;

	unsigned int env_flag = (!EnableEnvMap || (float)pixel_size < DisableEnvMapSize) ? 1 : 0;

	int body_lod = carLOD, tire_lod_wanted = tireLOD;
	while ((float)pixel_size < CarBodyLodSwapSizeFast[body_lod])
	{
		body_lod++;
		tire_lod_wanted++;
	}
	if (body_lod > CARPART_LOD_C)
	{
		body_lod = CARPART_LOD_D;
		if (car && car->NumWheelsOnGround == 0 && car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_UNDERNEATH].IsVisible)
			body_lod = CARPART_LOD_C;
	}
	if (ForceLODA(car_render_info->pRideInfo)) body_lod = tire_lod_wanted = CARPART_LOD_A;
	if (ForceCarLOD != CARPART_LOD_OFF) body_lod = ForceCarLOD;
	if (ForceTireLOD != CARPART_LOD_OFF) tire_lod_wanted = ForceTireLOD;
	if (body_lod == CARPART_LOD_OFF && tire_lod_wanted == CARPART_LOD_OFF) return;
	unsigned int render_flags = extra_render_flags | 0x800;

	bMatrix4 world_local;
	bVector3 camera_eye;
	bInvertMatrix(&world_local, local_world);
	bMulMatrix(&camera_eye, &world_local, camera_position);
	CarPartCuller_CullParts((DWORD*)&car_render_info->TheCarPartCuller, &camera_eye, controls ? controls->Steering : 0);
	bCopy(biased_local_world, local_world);
	biased_local_world->v3.z += fCarFudgeElevation;
	bMatrix4 wheel_local_world = *biased_local_world; // tires and brakes stay put
	CarRenderInfo_ApplyBodyKitStance(car_render_info, biased_local_world);

	// shadow grid (no projected shadow, no underglow)
	if (!reflexion)
	{
		bCopy_Position(biased_identity, eMathIdentityMatrix, world_position);
		bMatrix4 pre_translate;
		bIdentity(&pre_translate);
		pre_translate.v3 = bVector4(-world_position->x, -world_position->y, -world_position->z, 1.0f);
		eMulMatrix(biased_identity, &pre_translate, biased_identity);

		ShadowGroundPosition = *world_position;
		if (car) ShadowGroundPosition.z = TopologyCoordinate_GetElevation((void*)car->mTopology, &ShadowGroundPosition, nullptr, ShadowGroundNormal, nullptr);
		bVector3 car_centre;
		float fade = CarRenderInfo_GetShadowFade(car, local_world, &car_centre);
		CarRenderInfo_DrawAmbientShadow(car_render_info, world_position, local_world, biased_identity, fade, &car_centre, false);
	}

	// body: every enabled model slot, with the same paint choices as Render (the game used car skin everywhere)
	RideInfo* ride_info = car_render_info->pRideInfo;
	int has_wide_body = CarPart_GetUpgradeLevel(ride_info->mPartsTable[CARSLOTID_WIDE_BODY]) != 0;
	int material_carskin = (int)car_render_info->LightMaterial_CarSkin;
	int material_carbon = (int)car_render_info->LightMaterial_Carbon;
	unsigned int body_flags = render_flags | env_flag | 0x8000;
	for (int slot = CARSLOTID_MODEL_FIRST; slot < CARSLOTID_MODEL_NUM; slot++)
	{
		if (slot == CARSLOTID_FRONT_WHEEL || slot == CARSLOTID_REAR_WHEEL || slot == CARSLOTID_LICENSE_PLATE) continue;
		if (!(ride_info->mPartsEnabled[slot] & 1)) continue;
		for (int piece = 0; piece < 2; piece++)
		{
			eModel** lods = car_render_info->mCarPartModels[slot][piece];
			eModel* model = lods[0] ? lods[body_lod] : nullptr;
			if (!model) continue;
			bool carbon = (slot == CARSLOTID_FRONT_BUMPER && car_render_info->CarbonFrontBumper)
				|| (slot == CARSLOTID_REAR_BUMPER && car_render_info->CarbonRearBumper)
				|| (slot == CARSLOTID_WIDE_BODY && car_render_info->CarbonWideBody)
				|| (slot == CARSLOTID_HOOD && car_render_info->CarbonHood)
				|| (slot == CARSLOTID_TRUNK && car_render_info->CarbonTrunk)
				|| ((slot == CARSLOTID_DOOR_LEFT || slot == CARSLOTID_DOOR_RIGHT) && (CFDoorsFix ? car_render_info->CarbonDoors : car_render_info->CarbonWideBody))
				|| CarbonFibre_IsSlotCarbon(car_render_info, slot);
			model->ReplaceLightMaterial(STRINGHASH_CARSKIN, carbon ? material_carbon : material_carskin);
			model->ReplaceLightMaterial(STRINGHASH_WINDSHIELD, (int)car_render_info->LightMaterial_WindowTint);
			model->ReplaceLightMaterial(STRINGHASH_CARSKIN_CARBONFIBRE, car_render_info->CarbonBodyKit ? material_carbon : material_carskin);
			CarRenderInfo_RenderPart(view, model, biased_local_world, light_context, body_flags);
			if (!RenderRewriteFastAllPieces) break; // the game draws only the first piece of a slot
		}
	}

	// exhaust tips and license plates on their markers (the game drew none in RenderFast)
	CarRenderInfo_RenderMarkerParts(car_render_info, view, light_context, biased_local_world, nullptr, body_lod, reflexion, body_flags, true);

	// tires (no spinners or brakes in RenderFast)
	float standard_width = *(float*)_WheelStandardWidth;
	CarRenderInfo_WheelCamber camber = CarRenderInfo_GetWheelCamber(car_render_info, body_lod, true);
	bMatrix4 trans_pivot[4], trans_axle[4];
	for (int w = 0; w < 4; w++)
	{
		float width = car_render_info->WheelWidths[w];
		float y_offset = car_render_info->WheelYRenderOffset[w][has_wide_body]; // the game always used [w][0]
		float pivot_y = width * WheelPivotTranslationAmount;
		if (width == 0.0f) width = standard_width;
		if (RenderRewriteWheelPivotUsesFallbackWidth) pivot_y = width * WheelPivotTranslationAmount;
		bIdentity(&trans_pivot[w]);
		bIdentity(&trans_axle[w]);
		CarRenderInfo_WheelRadius radius = CarRenderInfo_GetWheelRadius(car_render_info, w);
		trans_pivot[w].v0.x = radius.scale;
		trans_pivot[w].v1.y = width / standard_width;
		trans_pivot[w].v2.z = radius.scale;
		trans_pivot[w].v3.y = -pivot_y;
		trans_axle[w].v3.z = radius.lift;
		trans_axle[w].v3.y = -(y_offset >= 0.0f ? y_offset - pivot_y : pivot_y + y_offset);
		if (w < 2 || camber.angle[w]) trans_axle[w].v3.z -= camber.push_down[w];
		tire_matrices[w].v3.y = 0.0f;
	}

	if (!ride_info->mPartsEnabled[CARSLOTID_FRONT_WHEEL] || body_lod > CARPART_LOD_C) return;
	bMatrix4* tire_world = eFrameMallocMatrix(4);
	DWORD* tire_light_context = (DWORD*)eFrameMalloc(4 * LIGHT_CONTEXT_SIZE);
	if (!tire_world || !tire_light_context) return;
	int tire_lod = tire_lod_wanted > CARPART_LOD_C ? CARPART_LOD_C : tire_lod_wanted;
	bMatrix4 flip;
	bIdentity(&flip);
	eRotateZ(&flip, &flip, 0x8000);
	eModel* front_tire = car_render_info->mCarPartModels[CARSLOTID_FRONT_WHEEL][0][tire_lod];
	eModel* rear_tire = car_render_info->mCarPartModels[CARSLOTID_REAR_WHEEL][0][tire_lod];
	CarRenderInfo_PaintRims(front_tire, rear_tire, car_render_info->LightMaterial_WheelRim);
	float extra_rear_tire_offset = CarRenderInfo_GetBodyKitAttribute(car_render_info, CT_bStringHash("EXTRA_REAR_TIRE_OFFSET"));
	for (int w = 0; w < 4; w++)
	{
		if (!(car_render_info->TheCarPartCuller.CarPartInfoTable[CULLABLE_CAR_PART_TIRE_FL + w].IsVisible && (!car || car->WheelAttached[w]))) continue;
		bool front = w < 2, left = w == 0 || w == 3;
		bMatrix4 cambered;
		bMatrix4* tire_matrix = &tire_matrices[w];
		if (camber.angle[w])
		{
			CarRenderInfo_CamberMatrix(&cambered, tire_matrix, camber.angle[w]);
			tire_matrix = &cambered;
		}
		bMatrix4 m;
		if (left) eMulMatrix(&m, &trans_pivot[w], &flip);
		else m = trans_pivot[w];
		eMulMatrix(&m, &m, tire_matrix);
		eMulMatrix(&m, &m, &trans_axle[w]);
		eMulMatrix(&tire_world[w], &m, &wheel_local_world);
		DWORD* context = tire_light_context + w * (LIGHT_CONTEXT_SIZE / 4);
		CarRenderInfo_CloneWheelLightContext(context, &tire_world[w], hack_man_matrix, &camera_world_position, view, base_light_context);
		eModel* tire = front ? front_tire : CarRenderInfo_GetRearTireModel(car_render_info, rear_tire, tire_lod, &tire_world[w], view, false);
		CarRenderInfo_RenderPart(view, tire, &tire_world[w], context, render_flags | env_flag | 0x8000, true);

		// EXTRA_REAR_TIRE_OFFSET, like Render
		if (!front && extra_rear_tire_offset != 0.0f)
		{
			bMatrix4* extra_world = eFrameMallocMatrix(1);
			if (extra_world)
			{
				m.v3.x += extra_rear_tire_offset;
				eMulMatrix(extra_world, &m, &wheel_local_world);
				CarRenderInfo_RenderPart(view, tire, extra_world, context, render_flags | env_flag | 0x8000, true);
			}
		}
	}
}
