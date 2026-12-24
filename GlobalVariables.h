#pragma once

#define SingleCarTypeInfoBlockSize 0x890
#define SingleCarPartSize 0xE

#define _FECarConfigRef 0x8389AC
#define _FEDatabase 0x850078
#define _FEDatabase_0 0x83A9D0
#define _FEPlayerCarDBPlayer1 0x83AD90
#define _CarPartDB 0x8A2B68
#define _CarTypeInfoArray 0x8A1CCC
#define _CarPartPartsTable 0x8A1CC0
#define _CarPartStringTable 0x8A1CB0
#define _TheGameFlowManager 0x8654A4
#define _CarSlotIDNames 0x802DE8
#define _CarPartIDNames 0x803338
#define _WheelStandardWidth 0x8026C4
#define gTheRideInfo 0x8392C0
#define gCarCustomizeManager 0x838980
#define gIceSideBarOverlayName 0x7FA204
#define TopOrFullScreenRide 0x8371B0
#define ThePlayerCareer 0x85AD40
#define PlayerCareerState_CurrentStage *(int*)(ThePlayerCareer + 0x7AF8)
#define _DrawTrunkAudio 0x8A1BEC
#define _CareerStringTable 0x838428
#define _PerformanceClassRange 0x7A1A84
#define _UnlockAllThings 0x838464
#define _g_pEAXSound 0x82B884
#define _TheRaceParameters 0x89E7A0
#define ForceHeadlightsOn 0x8A1BF0
#define ForceBrakelightsOn 0x8A1BF4
#define ForceReverselightsOn 0x8A1BF8
#define _eFrameCounter 0x870818
#define StreamingTexturePackLoader 0x83579C

// Unlock conditions of preset cars and car parts
#define PRESET_UNLOCK_NONE 0
#define PRESET_UNLOCK_CODE 1
#define PRESET_UNLOCK_EVENT 2
#define PRESET_UNLOCK_STAGE 3

#define _FEGroup_vtbl 0x79B8E8
#define _CategoryNode_vtbl 0x79BE34


#define _gCC_CHOOSE_CUSTOMIZE_CATEGORY 0x7FA1B0
#define _gCC_CHOOSE_PERF_CATEGORY 0x7FA1B4
#define _gCC_GENERIC_PARTS_BROWSER 0x7FA1B8
#define _gCC_CHOOSE_PAINT_CATEGORY 0x7FA1BC
#define _gCC_CHOOSE_ICE_CATEGORY 0x7FA1C0
#define _gCC_NEON_MAIN 0x7FA1C4
#define _gCC_CHOOSE_PERF_PACKAGE 0x7FA1C8
#define _gCC_BUY_PERF_PARTS 0x7FA1CC
#define _gCC_DEBUG_CUSTOMIZE 0x7FA1D0
#define _gCC_CHOOSE_BRANDS 0x7FA1D4
#define _gCC_PAINT_BROWSER 0x7FA1D8
#define _gCC_CHOOSE_VINYL_LAYER 0x7FA1DC
#define _gCC_DECALS_MAIN 0x7FA1E0
#define _gCC_DECALS_OVERLAY 0x7FA1E4
#define _gCC_ONLINE_CAR_LOT 0x7FA1E8
#define _gCC_CHOOSE_UNIQUE_PART 0x7FA1EC
#define _gCC_CHOOSE_RIM_BRAND 0x7FA1F0
#define _gCC_RIMS_BROWSER 0x7FA1F4
#define _gCC_CHOOSE_SPINNERS 0x7FA1F8
#define aGenericDialog_SMALL_fng 0x78FA24

#define TheGameFlowManager 0x8654A4
#define PlayerCash 0x861E74
#define __PaintMenuState 0x8389A0 // unofficial name
#define _RenderFECarFlares 0x8A1C68

#define ForceCarLOD *(int*)0x802728
#define ForceTireLOD *(int*)0x80272C
#define PrintQueryLightMat *(int*)0x8A1C04
#define PrintLightQuery *(int*)0x82DAD8
#define PartDamage_Test *(int*)0x8A1C64
#define EnableEnvMap *(int*)0x7FEE4C
#define DisableEnvMapSize *(float*)0x7A66FC
#define CarTwoPlayerLODFactor *(float*)0x7A6700
#define CarBodyLodSwapSize ((float*)0x7A66DC)     // [4]
#define CarBodyLodSwapSizeFast ((float*)0x7A66EC) // [4]
#define NearCameraDistance *(float*)0x7844F8
#define fCarFudgeElevation *(float*)0x7A66C0
#define fCarFudgeBias *(float*)0x7A66C4
#define fCarFudgeBiasNoTarget *(float*)0x7A66C8
#define CarPartDamageCutoff *(float*)0x803934
#define TheCarDamageMap_LeftMirror *(int*)0x803698
#define TheCarDamageMap_RightMirror *(int*)0x8036A8
#define TheCarDamageMap_LeftDoor *(int*)0x8036D8
#define TheCarDamageMap_RightDoor *(int*)0x8036E8
#define BreakableCarDamageInfoTable ((int*)0x8036A4) // 6 entries of 16 bytes, CAR_SLOT_ID first
#define FaceCos *(float*)0x8A1C5C
#define WheelPivotTranslationAmount *(float*)0x8026C0
#define TweakBrakeMarkerY ((float*)0x7A668C)
#define CamberTweak *(float*)0x7A6750
#define CamberToAngle *(float*)0x7A6754
#define CamberPushDown *(float*)0x7A6758
#define DegToAng *(float*)0x784238
#define BrakeMirrorX *(float*)0x7A66CC
#define BrakeMirrorY *(float*)0x7A66D0
#define BrakeMirrorZ *(float*)0x7A66D4
#define RealTimer *(int*)0x8651AC
#define WorldTimer *(int*)0x86518C
#define hack_man_matrix ((bMatrix4*)0x871B50)
#define eMathIdentityMatrix ((bMatrix4*)0x872E90)
#define Player_pPlayersByIndex ((DWORD**)0x8900B4)
// car shadow
#define g_CarShadowEnable *(int*)0x870CC0
#define DrawFancyCarShadow *(int*)0x8026B8
#define FancyCarShadowEdgeMult *(float*)0x8026BC
#define DrawShadowCentre *(int*)0x802918
#define ShadowRampU *(float*)0x7A6650
#define ShadowProjectionScale *(float*)0x89EBBC
#define ShadowVolumeLift *(float*)0x7A665C
#define ShadowHullLift *(float*)0x7A66B8
#define ShadowSkipSmoothing *(int*)0x8A1C60
#define ShadowAlphaScale *(float*)0x7A88B8
#define ShadowAlphaBase *(float*)0x7A65AC
#define ShadowEdgeMultMax *(float*)0x7A6654
#define ShadowEdgeMultMin *(float*)0x7A6658
#define ShadowFadeStart *(float*)0x7A6660
#define ShadowFadeEnd *(float*)0x7A6664
#define ShadowFadeOverride *(float*)0x8A1BE8
#define ShadowGrowWithHeight *(float*)0x7A6668
#define ShadowWidthGame *(float*)0x7A6698
#define ShadowLengthGame *(float*)0x7A669C
#define ShadowWidthFE *(float*)0x7A66A0
#define ShadowLengthFE *(float*)0x7A66A4
#define ShadowInnerLiftGame *(float*)0x7A66AC
#define ShadowInnerLiftFE *(float*)0x7A66B0
#define ShadowGridLift *(float*)0x7A66B4
#define ShadowGridHeightFE *(float*)0x7A66BC
#define ShadowGroundPosition (*(bVector3*)0x8A1F00)
#define ShadowGroundNormal ((bVector3*)0x8A2CD0)
#define ShadowLightDirection ((float*)0x8A1EF0)
#define ShadowHullPoints ((bVector3*)0x8A3B50)
#define ShadowHullPoints2 ((bVector3*)0x8A2CF0)
#define ShadowSmoothedPoints ((bVector3*)0x8A1F50)
// neon, engine bay and trunk light
#define NeonTimeScale *(float*)0x784268
#define NeonFreqA *(float*)0x7A666C
#define NeonFreqB *(float*)0x7A6670
#define NeonFreqC *(float*)0x7A6674
#define NeonPeriod *(float*)0x7A65B8
#define NeonFlickerAlpha *(float*)0x7A6678
#define EngineLightScale *(float*)0x7A65F0
#define EngineNeonScale *(float*)0x7A65F4
#define TrunkLightScale *(float*)0x7A65E0
#define TrunkNeonScale *(float*)0x7A65E4
#define ByteToFloat *(float*)0x7A0700
#define NeonGreenScale *(double*)0x7A88B0

char AttachmentString[64];
char AttachmentDefaultString[64];
char CarTypeName[15];
char CarININame[MAX_PATH];
char RimBrandID[15];
char RimBrandString[64];
char RimBrandIcon[64];
char VinylBrandID[15];
char VinylBrandString[64];
char VinylBrandIcon[64];
char DecalMenuTexture[64];
char DecalMenuString[64];
char DecalMenuDefaultTexture[64];
char DecalMenuDefaultString[64];

//int RenderFECarFlares = -1;
bool RemoveRimSizeRestrictions = 0;
int RimsToCustomize = 0; // -1 = Rear, 0 = All, 1 = Front

// Default values for Rim Brands if _RimBrands.ini is N/A
#define DefaultRimBrandCount 23
#define MaximumRimBrandCount 64

char* DefaultRimBrandNames[]
{
	(char*)"",
	(char*)"5ZIGEN",
	(char*)"ADVAN",
	(char*)"AVUS",
	(char*)"BBS",
	(char*)"DONZ",
	(char*)"ENKEI",
	(char*)"FOXX",
	(char*)"GIANELLE",
	(char*)"GIOVANNA",
	(char*)"KAIZER",
	(char*)"KONIG",
	(char*)"LEXANI",
	(char*)"LOWENHART",
	(char*)"MOMO",
	(char*)"NFSU",
	(char*)"OASIS",
	(char*)"OZ",
	(char*)"RACINGHART",
	(char*)"ROTA",
	(char*)"DAVIN",
	(char*)"VOLK",
	(char*)"WELDWHEEL",
	(char*)"WORK"
};

DWORD DefaultRimBrandStrings[]
{
	CT_bStringHash("RIMS_BRAND_CUSTOM"),
	CT_bStringHash("RIMS_BRAND_5ZIGEN"),
	CT_bStringHash("RIMS_BRAND_ADVAN"),
	CT_bStringHash("RIMS_BRAND_AVUS"),
	CT_bStringHash("RIMS_BRAND_BBS"),
	CT_bStringHash("RIMS_BRAND_DONZ"),
	CT_bStringHash("RIMS_BRAND_ENKEI"),
	CT_bStringHash("RIMS_BRAND_FOXX"),
	CT_bStringHash("RIMS_BRAND_GIANELLE"),
	CT_bStringHash("RIMS_BRAND_GIOVANNA"),
	CT_bStringHash("RIMS_BRAND_KAIZER"),
	CT_bStringHash("RIMS_BRAND_KONIG"),
	CT_bStringHash("RIMS_BRAND_LEXANI"),
	CT_bStringHash("RIMS_BRAND_LOWENHART"),
	CT_bStringHash("RIMS_BRAND_MOMO"),
	CT_bStringHash("RIMS_BRAND_NFSU"),
	CT_bStringHash("RIMS_BRAND_OASIS"),
	CT_bStringHash("RIMS_BRAND_OZ"),
	CT_bStringHash("RIMS_BRAND_RACINGHART"),
	CT_bStringHash("RIMS_BRAND_ROTA"),
	CT_bStringHash("RIMS_BRAND_STREETSPIN"),
	CT_bStringHash("RIMS_BRAND_VOLK"),
	CT_bStringHash("RIMS_BRAND_WELD_RACING"),
	CT_bStringHash("RIMS_BRAND_WORK")
};

DWORD DefaultRimBrandTextures[]
{
	CT_bStringHash("VISUAL_RIMS_BRAND_CUSTOM"),
	CT_bStringHash("DECAL_ICON_5ZIGEN"),
	CT_bStringHash("VISUAL_RIMS_BRAND_ADVAN"),
	CT_bStringHash("DECAL_ICON_AVUS"),
	CT_bStringHash("VISUAL_RIMS_BRAND_BBS"),
	CT_bStringHash("DECAL_ICON_DONZ"),
	CT_bStringHash("VISUAL_RIMS_BRAND_ENKEI"),
	CT_bStringHash("DECAL_ICON_FOXX"),
	CT_bStringHash("VISUAL_RIMS_BRAND_GIANELLE"),
	CT_bStringHash("DECAL_ICON_GIOVANNA"),
	CT_bStringHash("DECAL_ICON_KAIZER"),
	CT_bStringHash("VISUAL_RIMS_BRAND_KONIG"),
	CT_bStringHash("VISUAL_RIMS_BRAND_LEXANI"),
	CT_bStringHash("DECAL_ICON_LOWENHART"),
	CT_bStringHash("VISUAL_RIMS_BRAND_MOMO"),
	CT_bStringHash("DECAL_ICON_NFSU2"),
	CT_bStringHash("VISUAL_RIMS_BRAND_OASIS"),
	CT_bStringHash("VISUAL_RIMS_BRAND_OZ"),
	CT_bStringHash("VISUAL_RIMS_BRAND_RACINGHART"),
	CT_bStringHash("DECAL_ICON_ROTA"),
	CT_bStringHash("DECAL_ICON_STREETSPIN"),
	CT_bStringHash("DECAL_ICON_VOLK"),
	CT_bStringHash("DECAL_ICON_WELD_RACING"),
	CT_bStringHash("DECAL_ICON_WORK")
};

bool DefaultRimBrandAvailableForRegularCars[]
{ 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1 };

bool DefaultRimBrandAvailableForSUVs[]
{ 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0 };

// Default values for Vinyl Groups if _VinylGroups.ini is N/A
#define DefaultVinylGroupCount 29
#define MaximumVinylGroupCount 32

int DefaultVinylGroupIndexes[]
{
	31, 1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10, 13, 12, 15, 14, 17, 16, 19, 18, 20, 21, 23, 24, 25, 26, 27, 22, 28
};

DWORD DefaultVinylGroupStrings[]
{
	CT_bStringHash("VINYL_CATEGORY_CUSTOM"),
	CT_bStringHash("VINYL_CATEGORY_TEARSET"),
	CT_bStringHash("VINYL_CATEGORY_TEAR"),
	CT_bStringHash("VINYL_CATEGORY_STRIPESET"),
	CT_bStringHash("VINYL_CATEGORY_STRIPE"),
	CT_bStringHash("VINYL_CATEGORY_SPLASHSET"),
	CT_bStringHash("VINYL_CATEGORY_SPLASH"),
	CT_bStringHash("VINYL_CATEGORY_MODERNSET"),
	CT_bStringHash("VINYL_CATEGORY_MODERN"),
	CT_bStringHash("VINYL_CATEGORY_FLAMESET"),
	CT_bStringHash("VINYL_CATEGORY_FLAMES"),
	CT_bStringHash("VINYL_CATEGORY_LIGHTNINGSET"),
	CT_bStringHash("VINYL_CATEGORY_LIGHTNING"),
	CT_bStringHash("VINYL_CATEGORY_RACINGSET"),
	CT_bStringHash("VINYL_CATEGORY_RACING"),
	CT_bStringHash("VINYL_CATEGORY_FLAGSET"),
	CT_bStringHash("VINYL_CATEGORY_FLAG"),
	CT_bStringHash("VINYL_CATEGORY_TRIBALSET"),
	CT_bStringHash("VINYL_CATEGORY_TRIBAL"),
	CT_bStringHash("VINYL_CATEGORY_WILDSET"),
	CT_bStringHash("VINYL_CATEGORY_WILD"),
	CT_bStringHash("VINYL_CATEGORY_HOODS"),
	CT_bStringHash("VINYL_CATEGORY_AFTERMARKET"),
	CT_bStringHash("VINYL_CATEGORY_BODY"),
	CT_bStringHash("VINYL_CATEGORY_UNIQUE"),
	CT_bStringHash("VINYL_CATEGORY_TOP_LAYER"),
	CT_bStringHash("VINYL_CATEGORY_ARTFACTORY"),
	CT_bStringHash("VINYL_CATEGORY_CONTEST"),
	CT_bStringHash("VINYL_CATEGORY_MANUFACTURER"),
	CT_bStringHash("VINYL_CATEGORY_SPECIAL")
};

DWORD DefaultVinylGroupTextures[]
{
	CT_bStringHash("VINYL_GROUP_CUSTOM"),
	CT_bStringHash("VINYL_GROUP_TEAR_SET"),
	CT_bStringHash("VINYL_GROUP_TEAR"),
	CT_bStringHash("VINYL_GROUP_STRIPES_SET"),
	CT_bStringHash("VINYL_GROUP_STRIPES"),
	CT_bStringHash("VINYL_GROUP_SPLASH_SET"),
	CT_bStringHash("VINYL_GROUP_SPLASH"),
	CT_bStringHash("VINYL_GROUP_MODERN_SET"),
	CT_bStringHash("VINYL_GROUP_MODERN"),
	CT_bStringHash("VINYL_GROUP_FLAMES_SET"),
	CT_bStringHash("VINYL_GROUP_FLAMES"),
	CT_bStringHash("VINYL_GROUP_LIGHTNING_SET"),
	CT_bStringHash("VINYL_GROUP_LIGHTNING"),
	CT_bStringHash("VINYL_GROUP_RACING_SET"),
	CT_bStringHash("VINYL_GROUP_RACING"),
	CT_bStringHash("VINYL_GROUP_FLAG_SET"),
	CT_bStringHash("VINYL_GROUP_FLAG"),
	CT_bStringHash("VINYL_GROUP_TRIBAL_SET"),
	CT_bStringHash("VINYL_GROUP_TRIBAL"),
	CT_bStringHash("VINYL_GROUP_WILD_SET"),
	CT_bStringHash("VINYL_GROUP_WILD"),
	CT_bStringHash("VINYL_GROUP_HOOD"),
	CT_bStringHash("VINYL_GROUP_AFTER_MARKET"),
	CT_bStringHash("VINYL_GROUP_BODY"),
	CT_bStringHash("VINYL_GROUP_UNIQUE"),
	CT_bStringHash("VINYL_GROUP_TOP_LAYER"),
	CT_bStringHash("VINYL_GROUP_ART_FACTORY"),
	CT_bStringHash("VINYL_GROUP_CONTEST"),
	CT_bStringHash("VINYL_GROUP_MANUFACTURER"),
	CT_bStringHash("VINYL_GROUP_SPECIAL")
};

// Default values for Paint Groups if _PaintGroups.ini is N/A
#define DefaultPaintBrandCount 8
#define MaximumPaintBrandCount 64

#define NumPaintSwatchObjects 60

bool UnifyPaints = 0;
int DatumOffset = 0;

DWORD DefaultPaintBrandNames[]
{
	CT_bStringHash(""),
	CT_bStringHash("GLOSS"),
	CT_bStringHash("METAL"),
	CT_bStringHash("PEARL"),
	CT_bStringHash("HOSE"),
	CT_bStringHash("CALIPER"),
	CT_bStringHash("MUFFLER"),
	CT_bStringHash("RIM"),
	CT_bStringHash("VINYL")
};

DWORD DefaultPaintBrandStrings[]
{
	CT_bStringHash("CUSTOM_PAINT"),
	CT_bStringHash("GLOSS_PAINT"),
	CT_bStringHash("METAL_PAINT"),
	CT_bStringHash("PEARL_PAINT"),
	CT_bStringHash("HOSE_PAINT"),
	CT_bStringHash("CALIPER_PAINT"),
	CT_bStringHash("MUFFLER_PAINT"),
	CT_bStringHash("RIM_PAINT"),
	CT_bStringHash("VINYL_PAINT")
};

bool DefaultPaintBrandAvailableForBody[]
{ 1, 1, 1, 1, 1, 0, 1, 0, 0 };

bool DefaultPaintBrandAvailableForRims[]
{ 0, 0, 0, 0, 0, 0, 0, 1, 0 };

bool DefaultPaintBrandAvailableForBrakes[]
{ 0, 0, 0, 0, 0, 1, 0, 0, 0 };

bool DefaultPaintBrandAvailableForHoses[]
{ 1, 1, 1, 1, 1, 0, 1, 0, 0 };

bool DefaultPaintBrandAvailableForTrunk[]
{ 1, 1, 1, 1, 1, 0, 1, 0, 0 };

bool DefaultPaintBrandAvailableForMuffler[]
{ 1, 1, 1, 1, 1, 0, 1, 0, 0 };

bool DefaultPaintBrandAvailableForVinyl[]
{ 0, 0, 0, 0, 0, 0, 0, 0, 1 };

int PaintCarSlotIDsToLookFor[]
{
	63, // BASE_PAINT
	70, // PAINT_BRAKE
	73, // PAINT_RIM
	77, // VINYL_COLOUR0_0
	164 // HUD_BACKING_COLOUR
};

// Default values for Star Gazer if _StarGazer.ini is N/A
#define DefaultStarGazerMaxStars 10
#define StarGazerMaxStars 100

int DefaultRepForStars[]
{
	0,
	500,
	1000,
	1500,
	2000,
	2500,
	3000,
	3500,
	4000,
	4500,
	5000
};

// _General.ini & CARNAME.ini
struct MainSection
{
	int InitiallyUnlocked;
	bool ForceLODA;
	int GameType; // 0 = Default, 1 = UG1, 2 = UG2, 3 = SUV, 4+ = None
	int InductionType; // 0 = Turbo, 1 = Supercharger, 2+ = Twincharger??
	bool ScaleBrakesWithRims;
	bool SyncVisualPartsWithPhysics;
	bool SyncBrakesWithPhysics;
	bool MirrorBrakes;
	bool AlwaysShowHoodUnder;
	bool AlwaysShowTrunkUnder;
	bool AlwaysShowDoorPanels;
	bool AlwaysShowDoorSills;
	bool CanBeDrivenByAI;
};

struct TextureSection
{
	bool HeadlightOn;
	bool BrakelightOn;
	bool CentreBrakelightOn;
	bool ReverseOn;
	bool DamageLights;
	bool CentreBrake;
	bool Reverse;
	bool BrakelightOnfInGame;
	bool TireInnerMask;
};

struct CarRenderInfoSection
{
	bool LinkLicensePlateToTrunk;
	bool ShowTrunkUnderInFE;
	bool LinkRearWindowDecalToTrunk;
	bool RemoveCentreBrakeWithCustomSpoiler;
	bool HasSunroof;
	int LinkSpoiler; // 0 = base marker, opens with the trunk, 1 = trunk part's marker, 2 = base marker, stays put
	bool RotatingBrakeDiscs;
	bool DamageZoneTextures;
};

struct PhysicsSection
{
	float CamberStock;
	float CamberKit;
	float CamberCoilOver;
};

struct PartLinkSection
{
	bool Enabled;
};

struct StatsSection
{
	float TimingKludgeFactor060;
	float TimingKludgeFactor0100;
};

struct StarGazerSection
{
	bool Enabled;
	int StartingRep;
};

struct CategorySection
{
	bool BodyShop;
	bool Performance;
	bool Paint;
	bool Specialties;
};

struct BodyShopSection
{
	bool FrontBumper;
	bool RearBumper;
	bool Skirt;
	bool Fender;
	bool Quarter;
	bool Spoiler;
	bool Hood;
	bool Engine;
	bool Trunk;
	bool RoofScoops;
	bool Interior;
	bool Roof;
	bool Tires;
	bool Brakes;
	bool Headlights;
	bool Taillights;
	bool Mirrors;
	bool Exhaust;
	bool Rims;
	bool RimsCustom;
	bool CarbonFiber;
	bool WideBodyKits;
	int Attachments;
	bool Attachment0;
	bool Attachment1;
	bool Attachment2;
	bool Attachment3;
	bool Attachment4;
	bool Attachment5;
	bool Attachment6;
	bool Attachment7;
	bool Attachment8;
	bool Attachment9;
	bool Attachment10;
};

struct PerformanceSection
{
	bool Engine;
	bool ECU;
	bool Transmission;
	bool Chassis;
	bool Nitrous;
	bool Tires;
	bool Brakes;
	bool WeightReduction;
	bool Induction;
	bool Aerodynamics;
	bool TestDyno;
};

struct PaintSection
{
	bool Paint;
	bool PaintCustom;
	bool BasePaint;
	bool SpoilerPaint;
	bool RoofScoopPaint;
	bool MirrorPaint;
	bool RimPaint;
	bool SpinnerPaint;
	bool BrakePaint;
	bool EnginePaint;
	bool TrunkPaint;
	bool ExhaustPaint;
	bool Vinyls;
	bool VinylsCustom;
	bool VinylLayers;
	bool Decals;
	bool DecalsWindshield;
	bool DecalsRearWindow;
	bool DecalsHood;
	bool DecalsLeftDoor;
	bool DecalsRightDoor;
	bool DecalsLeftQuarter;
	bool DecalsRightQuarter;
};

struct SpecialtiesSection
{
	bool CustomGauges;
	bool Neon;
	bool UnderglowNeon;
	bool EngineNeon;
	bool CabinNeon;
	bool TrunkNeon;
	bool WindowTint;
	bool HeadlightColor;
	bool NosPurge;
	bool ExhaustFlame;
	bool TireSmoke;
	bool Hydrualics;
	bool TrunkAudio;
	bool Spinners;
	bool SplitHoods;
	bool Doors;
	bool LicensePlate;
};

struct IconsSection
{
	DWORD CategoryBodyShop;
	DWORD CategoryPerformance;
	DWORD CategoryPaint;
	DWORD CategorySpecialties;
	DWORD BodyShop;
	DWORD Performance;
	DWORD Paint;
	DWORD Specialties;
	DWORD BodyShopFrontBumper;
	DWORD BodyShopRearBumper;
	DWORD BodyShopSkirt;
	DWORD BodyShopFender;
	DWORD BodyShopQuarter;
	DWORD BodyShopSpoiler;
	DWORD BodyShopHood;
	DWORD BodyShopEngine;
	DWORD BodyShopTrunk;
	DWORD BodyShopRoofScoops;
	DWORD BodyShopInterior;
	DWORD BodyShopRoof;
	DWORD BodyShopHeadlights;
	DWORD BodyShopTaillights;
	DWORD BodyShopMirrors;
	DWORD BodyShopExhaust;
	DWORD BodyShopRims;
	DWORD BodyShopRimsCustom;
	DWORD BodyShopBrakes;
	DWORD BodyShopTires;
	DWORD BodyShopCarbonFiber;
	DWORD BodyShopCarbonFiberHood;
	DWORD BodyShopCarbonFiberSpoiler;
	DWORD BodyShopCarbonFiberRoofScoop;
	DWORD BodyShopCarbonFiberMirrors;
	DWORD BodyShopCarbonFiberDoor;
	DWORD BodyShopCarbonFiberRevertDoor;
	DWORD BodyShopCarbonFiberTrunk;
	DWORD BodyShopCarbonFiberRevertTrunk;
	DWORD BodyShopCarbonFiberWidebody;
	DWORD BodyShopCarbonFiberRevertWidebody;
	DWORD BodyShopWideBodyKits;
	DWORD BodyShopAttachment0;
	DWORD BodyShopAttachment1;
	DWORD BodyShopAttachment2;
	DWORD BodyShopAttachment3;
	DWORD BodyShopAttachment4;
	DWORD BodyShopAttachment5;
	DWORD BodyShopAttachment6;
	DWORD BodyShopAttachment7;
	DWORD BodyShopAttachment8;
	DWORD BodyShopAttachment9;
	DWORD BodyShopAttachment10;
	DWORD PerformanceEngine;
	DWORD PerformanceECU;
	DWORD PerformanceTransmission;
	DWORD PerformanceChassis;
	DWORD PerformanceNitrous;
	DWORD PerformanceTires;
	DWORD PerformanceBrakes;
	DWORD PerformanceWeightReduction;
	DWORD PerformanceTurbo;
	DWORD PerformanceSupercharger;
	DWORD PerformanceAerodynamics;
	DWORD PerformanceTestDyno;
	DWORD PaintPaint;
	DWORD PaintBasePaint;
	DWORD PaintSpoilerPaint;
	DWORD PaintRoofScoopPaint;
	DWORD PaintMirrorPaint;
	DWORD PaintRimPaint;
	DWORD PaintSpinnerPaint;
	DWORD PaintBrakePaint;
	DWORD PaintEnginePaint;
	DWORD PaintTrunkPaint;
	DWORD PaintExhaustPaint;
	DWORD PaintVinyls;
	DWORD PaintVinylsCustom;
	DWORD PaintDecals;
	DWORD PaintDecalsWindshield;
	DWORD PaintDecalsWindshield1;
	DWORD PaintDecalsWindshield2;
	DWORD PaintDecalsWindshield3;
	DWORD PaintDecalsWindshield4;
	DWORD PaintDecalsWindshield5;
	DWORD PaintDecalsWindshield6;
	DWORD PaintDecalsWindshield7;
	DWORD PaintDecalsWindshield8;
	DWORD PaintDecalsRearWindow;
	DWORD PaintDecalsRearWindow1;
	DWORD PaintDecalsRearWindow2;
	DWORD PaintDecalsRearWindow3;
	DWORD PaintDecalsRearWindow4;
	DWORD PaintDecalsRearWindow5;
	DWORD PaintDecalsRearWindow6;
	DWORD PaintDecalsRearWindow7;
	DWORD PaintDecalsRearWindow8;
	DWORD PaintDecalsHood;
	DWORD PaintDecalsHoodLayout1;
	DWORD PaintDecalsHoodLayout2;
	DWORD PaintDecalsHoodLayout1Slot1;
	DWORD PaintDecalsHoodLayout1Slot2;
	DWORD PaintDecalsHoodLayout1Slot3;
	DWORD PaintDecalsHoodLayout1Slot4;
	DWORD PaintDecalsHoodLayout1Slot5;
	DWORD PaintDecalsHoodLayout1Slot6;
	DWORD PaintDecalsHoodLayout1Slot7;
	DWORD PaintDecalsHoodLayout1Slot8;
	DWORD PaintDecalsHoodLayout2Slot1;
	DWORD PaintDecalsHoodLayout2Slot2;
	DWORD PaintDecalsHoodLayout2Slot3;
	DWORD PaintDecalsHoodLayout2Slot4;
	DWORD PaintDecalsHoodLayout2Slot5;
	DWORD PaintDecalsHoodLayout2Slot6;
	DWORD PaintDecalsHoodLayout2Slot7;
	DWORD PaintDecalsHoodLayout2Slot8;
	DWORD PaintDecalsLeftDoor;
	DWORD PaintDecalsLeftDoor1;
	DWORD PaintDecalsLeftDoor2;
	DWORD PaintDecalsLeftDoor3;
	DWORD PaintDecalsLeftDoor4;
	DWORD PaintDecalsLeftDoor5;
	DWORD PaintDecalsLeftDoor6;
	DWORD PaintDecalsLeftDoor7;
	DWORD PaintDecalsLeftDoor8;
	DWORD PaintDecalsRightDoor;
	DWORD PaintDecalsRightDoor1;
	DWORD PaintDecalsRightDoor2;
	DWORD PaintDecalsRightDoor3;
	DWORD PaintDecalsRightDoor4;
	DWORD PaintDecalsRightDoor5;
	DWORD PaintDecalsRightDoor6;
	DWORD PaintDecalsRightDoor7;
	DWORD PaintDecalsRightDoor8;
	DWORD PaintDecalsLeftQuarter;
	DWORD PaintDecalsLeftQuarterLayout1;
	DWORD PaintDecalsLeftQuarterLayout2;
	DWORD PaintDecalsLeftQuarterLayout1Slot1;
	DWORD PaintDecalsLeftQuarterLayout1Slot2;
	DWORD PaintDecalsLeftQuarterLayout1Slot3;
	DWORD PaintDecalsLeftQuarterLayout1Slot4;
	DWORD PaintDecalsLeftQuarterLayout1Slot5;
	DWORD PaintDecalsLeftQuarterLayout1Slot6;
	DWORD PaintDecalsLeftQuarterLayout1Slot7;
	DWORD PaintDecalsLeftQuarterLayout1Slot8;
	DWORD PaintDecalsLeftQuarterLayout2Slot1;
	DWORD PaintDecalsLeftQuarterLayout2Slot2;
	DWORD PaintDecalsLeftQuarterLayout2Slot3;
	DWORD PaintDecalsLeftQuarterLayout2Slot4;
	DWORD PaintDecalsLeftQuarterLayout2Slot5;
	DWORD PaintDecalsLeftQuarterLayout2Slot6;
	DWORD PaintDecalsLeftQuarterLayout2Slot7;
	DWORD PaintDecalsLeftQuarterLayout2Slot8;
	DWORD PaintDecalsRightQuarter;
	DWORD PaintDecalsRightQuarterLayout1;
	DWORD PaintDecalsRightQuarterLayout2;
	DWORD PaintDecalsRightQuarterLayout1Slot1;
	DWORD PaintDecalsRightQuarterLayout1Slot2;
	DWORD PaintDecalsRightQuarterLayout1Slot3;
	DWORD PaintDecalsRightQuarterLayout1Slot4;
	DWORD PaintDecalsRightQuarterLayout1Slot5;
	DWORD PaintDecalsRightQuarterLayout1Slot6;
	DWORD PaintDecalsRightQuarterLayout1Slot7;
	DWORD PaintDecalsRightQuarterLayout1Slot8;
	DWORD PaintDecalsRightQuarterLayout2Slot1;
	DWORD PaintDecalsRightQuarterLayout2Slot2;
	DWORD PaintDecalsRightQuarterLayout2Slot3;
	DWORD PaintDecalsRightQuarterLayout2Slot4;
	DWORD PaintDecalsRightQuarterLayout2Slot5;
	DWORD PaintDecalsRightQuarterLayout2Slot6;
	DWORD PaintDecalsRightQuarterLayout2Slot7;
	DWORD PaintDecalsRightQuarterLayout2Slot8;
	DWORD PaintInstallSetup;
	DWORD PaintPurchaseSetup;
	DWORD SpecialtiesCustomGauges;
	DWORD SpecialtiesNeon;
	DWORD SpecialtiesUnderglowNeon;
	DWORD SpecialtiesEngineNeon;
	DWORD SpecialtiesCabinNeon;
	DWORD SpecialtiesCabinNeonLayout;
	DWORD SpecialtiesTrunkNeon;
	DWORD SpecialtiesWindowTint;
	DWORD SpecialtiesHeadlightColor;
	DWORD SpecialtiesNosPurge;
	DWORD SpecialtiesExhaustFlame;
	DWORD SpecialtiesTireSmoke;
	DWORD SpecialtiesHydraulics;
	DWORD SpecialtiesTrunkAudio;
	DWORD SpecialtiesTrunkAudioLayout;
	DWORD SpecialtiesTrunkAudioComponents;
	DWORD SpecialtiesTrunkAudioSlot1;
	DWORD SpecialtiesTrunkAudioSlot2;
	DWORD SpecialtiesTrunkAudioSlot3;
	DWORD SpecialtiesTrunkAudioSlot4;
	DWORD SpecialtiesTrunkAudioSlot5;
	DWORD SpecialtiesTrunkAudioSlot6;
	DWORD SpecialtiesTrunkAudioSlot7;
	DWORD SpecialtiesTrunkAudioSlot8;
	DWORD SpecialtiesTrunkAudioSlot9;
	DWORD SpecialtiesTrunkAudioSlot10;
	DWORD SpecialtiesTrunkAudioSlot11;
	DWORD SpecialtiesTrunkAudioSlot12;
	DWORD SpecialtiesSpinners;
	DWORD SpecialtiesSplitHoods;
	DWORD SpecialtiesDoors;
	DWORD SpecialtiesLicensePlate;
	DWORD PerformanceEngineLevel1;
	DWORD PerformanceEngineLevel2;
	DWORD PerformanceEngineLevel3;
	DWORD PerformanceECULevel1;
	DWORD PerformanceECULevel2;
	DWORD PerformanceECULevel3;
	DWORD PerformanceTransmissionLevel1;
	DWORD PerformanceTransmissionLevel2;
	DWORD PerformanceTransmissionLevel3;
	DWORD PerformanceChassisLevel1;
	DWORD PerformanceChassisLevel2;
	DWORD PerformanceChassisLevel3;
	DWORD PerformanceNitrousLevel1;
	DWORD PerformanceNitrousLevel2;
	DWORD PerformanceNitrousLevel3;
	DWORD PerformanceTiresLevel1;
	DWORD PerformanceTiresLevel2;
	DWORD PerformanceTiresLevel3;
	DWORD PerformanceBrakesLevel1;
	DWORD PerformanceBrakesLevel2;
	DWORD PerformanceBrakesLevel3;
	DWORD PerformanceWeightReductionLevel1;
	DWORD PerformanceWeightReductionLevel2;
	DWORD PerformanceWeightReductionLevel3;
	DWORD PerformanceTurboLevel1;
	DWORD PerformanceTurboLevel2;
	DWORD PerformanceTurboLevel3;
	DWORD PerformanceSuperchargerLevel1;
	DWORD PerformanceSuperchargerLevel2;
	DWORD PerformanceSuperchargerLevel3;
	DWORD PerformanceAerodynamicsLevel1;
	DWORD PerformanceAerodynamicsLevel2;
	DWORD PerformanceAerodynamicsLevel3;
};

struct NamesSection
{
	DWORD CategoryBodyShop;
	DWORD CategoryPerformance;
	DWORD CategoryPaint;
	DWORD CategorySpecialties;
	DWORD BodyShop;
	DWORD Performance;
	DWORD Paint;
	DWORD Specialties;
	DWORD BodyShopFrontBumper;
	DWORD BodyShopRearBumper;
	DWORD BodyShopSkirt;
	DWORD BodyShopFender;
	DWORD BodyShopQuarter;
	DWORD BodyShopSpoiler;
	DWORD BodyShopHood;
	DWORD BodyShopEngine;
	DWORD BodyShopTrunk;
	DWORD BodyShopRoofScoops;
	DWORD BodyShopInterior;
	DWORD BodyShopRoof;
	DWORD BodyShopHeadlights;
	DWORD BodyShopTaillights;
	DWORD BodyShopMirrors;
	DWORD BodyShopExhaust;
	DWORD BodyShopRims;
	DWORD BodyShopRimsCustom;
	DWORD BodyShopBrakes;
	DWORD BodyShopTires;
	DWORD BodyShopCarbonFiber;
	DWORD BodyShopCarbonFiberHood;
	DWORD BodyShopCarbonFiberSpoiler;
	DWORD BodyShopCarbonFiberRoofScoop;
	DWORD BodyShopCarbonFiberMirrors;
	DWORD BodyShopCarbonFiberDoor;
	DWORD BodyShopCarbonFiberRevertDoor;
	DWORD BodyShopCarbonFiberTrunk;
	DWORD BodyShopCarbonFiberRevertTrunk;
	DWORD BodyShopCarbonFiberWidebody;
	DWORD BodyShopCarbonFiberRevertWidebody;
	DWORD BodyShopWideBodyKits;
	DWORD BodyShopAttachment0;
	DWORD BodyShopAttachment1;
	DWORD BodyShopAttachment2;
	DWORD BodyShopAttachment3;
	DWORD BodyShopAttachment4;
	DWORD BodyShopAttachment5;
	DWORD BodyShopAttachment6;
	DWORD BodyShopAttachment7;
	DWORD BodyShopAttachment8;
	DWORD BodyShopAttachment9;
	DWORD BodyShopAttachment10;
	DWORD PerformanceEngine;
	DWORD PerformanceECU;
	DWORD PerformanceTransmission;
	DWORD PerformanceChassis;
	DWORD PerformanceNitrous;
	DWORD PerformanceTires;
	DWORD PerformanceBrakes;
	DWORD PerformanceWeightReduction;
	DWORD PerformanceTurbo;
	DWORD PerformanceSupercharger;
	DWORD PerformanceAerodynamics;
	DWORD PerformanceTestDyno;
	DWORD PaintPaint;
	DWORD PaintPaintCustom;
	DWORD PaintBasePaint;
	DWORD PaintSpoilerPaint;
	DWORD PaintRoofScoopPaint;
	DWORD PaintMirrorPaint;
	DWORD PaintRimPaint;
	DWORD PaintSpinnerPaint;
	DWORD PaintBrakePaint;
	DWORD PaintEnginePaint;
	DWORD PaintTrunkPaint;
	DWORD PaintExhaustPaint;
	DWORD PaintVinyls;
	DWORD PaintVinylsCustom;
	DWORD PaintDecals;
	DWORD PaintDecalsWindshield;
	DWORD PaintDecalsWindshield1;
	DWORD PaintDecalsWindshield2;
	DWORD PaintDecalsWindshield3;
	DWORD PaintDecalsWindshield4;
	DWORD PaintDecalsWindshield5;
	DWORD PaintDecalsWindshield6;
	DWORD PaintDecalsWindshield7;
	DWORD PaintDecalsWindshield8;
	DWORD PaintDecalsRearWindow;
	DWORD PaintDecalsRearWindow1;
	DWORD PaintDecalsRearWindow2;
	DWORD PaintDecalsRearWindow3;
	DWORD PaintDecalsRearWindow4;
	DWORD PaintDecalsRearWindow5;
	DWORD PaintDecalsRearWindow6;
	DWORD PaintDecalsRearWindow7;
	DWORD PaintDecalsRearWindow8;
	DWORD PaintDecalsHood;
	DWORD PaintDecalsHoodLayout1;
	DWORD PaintDecalsHoodLayout2;
	DWORD PaintDecalsHoodLayout1Slot1;
	DWORD PaintDecalsHoodLayout1Slot2;
	DWORD PaintDecalsHoodLayout1Slot3;
	DWORD PaintDecalsHoodLayout1Slot4;
	DWORD PaintDecalsHoodLayout1Slot5;
	DWORD PaintDecalsHoodLayout1Slot6;
	DWORD PaintDecalsHoodLayout1Slot7;
	DWORD PaintDecalsHoodLayout1Slot8;
	DWORD PaintDecalsHoodLayout2Slot1;
	DWORD PaintDecalsHoodLayout2Slot2;
	DWORD PaintDecalsHoodLayout2Slot3;
	DWORD PaintDecalsHoodLayout2Slot4;
	DWORD PaintDecalsHoodLayout2Slot5;
	DWORD PaintDecalsHoodLayout2Slot6;
	DWORD PaintDecalsHoodLayout2Slot7;
	DWORD PaintDecalsHoodLayout2Slot8;
	DWORD PaintDecalsLeftDoor;
	DWORD PaintDecalsLeftDoor1;
	DWORD PaintDecalsLeftDoor2;
	DWORD PaintDecalsLeftDoor3;
	DWORD PaintDecalsLeftDoor4;
	DWORD PaintDecalsLeftDoor5;
	DWORD PaintDecalsLeftDoor6;
	DWORD PaintDecalsLeftDoor7;
	DWORD PaintDecalsLeftDoor8;
	DWORD PaintDecalsRightDoor;
	DWORD PaintDecalsRightDoor1;
	DWORD PaintDecalsRightDoor2;
	DWORD PaintDecalsRightDoor3;
	DWORD PaintDecalsRightDoor4;
	DWORD PaintDecalsRightDoor5;
	DWORD PaintDecalsRightDoor6;
	DWORD PaintDecalsRightDoor7;
	DWORD PaintDecalsRightDoor8;
	DWORD PaintDecalsLeftQuarter;
	DWORD PaintDecalsLeftQuarterLayout1;
	DWORD PaintDecalsLeftQuarterLayout2;
	DWORD PaintDecalsLeftQuarterLayout1Slot1;
	DWORD PaintDecalsLeftQuarterLayout1Slot2;
	DWORD PaintDecalsLeftQuarterLayout1Slot3;
	DWORD PaintDecalsLeftQuarterLayout1Slot4;
	DWORD PaintDecalsLeftQuarterLayout1Slot5;
	DWORD PaintDecalsLeftQuarterLayout1Slot6;
	DWORD PaintDecalsLeftQuarterLayout1Slot7;
	DWORD PaintDecalsLeftQuarterLayout1Slot8;
	DWORD PaintDecalsLeftQuarterLayout2Slot1;
	DWORD PaintDecalsLeftQuarterLayout2Slot2;
	DWORD PaintDecalsLeftQuarterLayout2Slot3;
	DWORD PaintDecalsLeftQuarterLayout2Slot4;
	DWORD PaintDecalsLeftQuarterLayout2Slot5;
	DWORD PaintDecalsLeftQuarterLayout2Slot6;
	DWORD PaintDecalsLeftQuarterLayout2Slot7;
	DWORD PaintDecalsLeftQuarterLayout2Slot8;
	DWORD PaintDecalsRightQuarter;
	DWORD PaintDecalsRightQuarterLayout1;
	DWORD PaintDecalsRightQuarterLayout2;
	DWORD PaintDecalsRightQuarterLayout1Slot1;
	DWORD PaintDecalsRightQuarterLayout1Slot2;
	DWORD PaintDecalsRightQuarterLayout1Slot3;
	DWORD PaintDecalsRightQuarterLayout1Slot4;
	DWORD PaintDecalsRightQuarterLayout1Slot5;
	DWORD PaintDecalsRightQuarterLayout1Slot6;
	DWORD PaintDecalsRightQuarterLayout1Slot7;
	DWORD PaintDecalsRightQuarterLayout1Slot8;
	DWORD PaintDecalsRightQuarterLayout2Slot1;
	DWORD PaintDecalsRightQuarterLayout2Slot2;
	DWORD PaintDecalsRightQuarterLayout2Slot3;
	DWORD PaintDecalsRightQuarterLayout2Slot4;
	DWORD PaintDecalsRightQuarterLayout2Slot5;
	DWORD PaintDecalsRightQuarterLayout2Slot6;
	DWORD PaintDecalsRightQuarterLayout2Slot7;
	DWORD PaintDecalsRightQuarterLayout2Slot8;
	DWORD PaintInstallSetup;
	DWORD PaintPurchaseSetup;
	DWORD SpecialtiesCustomGauges;
	DWORD SpecialtiesNeon;
	DWORD SpecialtiesUnderglowNeon;
	DWORD SpecialtiesEngineNeon;
	DWORD SpecialtiesCabinNeon;
	DWORD SpecialtiesCabinNeonLayout;
	DWORD SpecialtiesTrunkNeon;
	DWORD SpecialtiesWindowTint;
	DWORD SpecialtiesHeadlightColor;
	DWORD SpecialtiesNosPurge;
	DWORD SpecialtiesExhaustFlame;
	DWORD SpecialtiesTireSmoke;
	DWORD SpecialtiesHydraulics;
	DWORD SpecialtiesTrunkAudio;
	DWORD SpecialtiesTrunkAudioLayout;
	DWORD SpecialtiesTrunkAudioComponents;
	DWORD SpecialtiesTrunkAudioSlot1;
	DWORD SpecialtiesTrunkAudioSlot2;
	DWORD SpecialtiesTrunkAudioSlot3;
	DWORD SpecialtiesTrunkAudioSlot4;
	DWORD SpecialtiesTrunkAudioSlot5;
	DWORD SpecialtiesTrunkAudioSlot6;
	DWORD SpecialtiesTrunkAudioSlot7;
	DWORD SpecialtiesTrunkAudioSlot8;
	DWORD SpecialtiesTrunkAudioSlot9;
	DWORD SpecialtiesTrunkAudioSlot10;
	DWORD SpecialtiesTrunkAudioSlot11;
	DWORD SpecialtiesTrunkAudioSlot12;
	DWORD SpecialtiesSpinners;
	DWORD SpecialtiesSplitHoods;
	DWORD SpecialtiesDoors;
	DWORD SpecialtiesLicensePlate;
	DWORD PerformanceEngineLevel1;
	DWORD PerformanceEngineLevel2;
	DWORD PerformanceEngineLevel3;
	DWORD PerformanceECULevel1;
	DWORD PerformanceECULevel2;
	DWORD PerformanceECULevel3;
	DWORD PerformanceTransmissionLevel1;
	DWORD PerformanceTransmissionLevel2;
	DWORD PerformanceTransmissionLevel3;
	DWORD PerformanceChassisLevel1;
	DWORD PerformanceChassisLevel2;
	DWORD PerformanceChassisLevel3;
	DWORD PerformanceNitrousLevel1;
	DWORD PerformanceNitrousLevel2;
	DWORD PerformanceNitrousLevel3;
	DWORD PerformanceTiresLevel1;
	DWORD PerformanceTiresLevel2;
	DWORD PerformanceTiresLevel3;
	DWORD PerformanceBrakesLevel1;
	DWORD PerformanceBrakesLevel2;
	DWORD PerformanceBrakesLevel3;
	DWORD PerformanceWeightReductionLevel1;
	DWORD PerformanceWeightReductionLevel2;
	DWORD PerformanceWeightReductionLevel3;
	DWORD PerformanceTurboLevel1;
	DWORD PerformanceTurboLevel2;
	DWORD PerformanceTurboLevel3;
	DWORD PerformanceSuperchargerLevel1;
	DWORD PerformanceSuperchargerLevel2;
	DWORD PerformanceSuperchargerLevel3;
	DWORD PerformanceAerodynamicsLevel1;
	DWORD PerformanceAerodynamicsLevel2;
	DWORD PerformanceAerodynamicsLevel3;
};

struct AnimationSection
{
	int AnimationType[CARSLOTID_NUM];
};


#define DefaultPerformancePartCount PERF_PART_NUM_PERF_PARTS_INCL_SC

struct PerformancePartsSection
{
	DWORD ReplacementHashes[DefaultPerformancePartCount];
};

struct StockPartsSection
{
	bool CustomStockParts;
	DWORD Parts[CARSLOTID_NUM];
};

struct RandomPartsSection
{
	int CustomRandomParts;
	int RandomRearRimProbability;
	bool MatchSideDecals;
	bool RandomizeInTraffic;
	bool Parts[CARSLOTID_NUM];
};

struct CarConfig
{
	DWORD* CarTypeInfo;
	MainSection Main;
	TextureSection Textures;
	CarRenderInfoSection RenderInfo;
	PartLinkSection PartLinking;
	PhysicsSection Physics;
	StatsSection Stats;
	StarGazerSection StarGazer;
	CategorySection Category;
	BodyShopSection BodyShop;
	PerformanceSection Performance;
	PaintSection Paint;
	SpecialtiesSection Specialties;
	IconsSection Icons;
	NamesSection Names;
	AnimationSection Animations;
	PerformancePartsSection PerformanceParts;
	StockPartsSection StockParts;
	RandomPartsSection RandomParts;
};

CarConfig DefaultCarConfig;
struct CarConfigList : std::vector<CarConfig>
{
	template <class T>
	CarConfig& operator[](T CarTypeID)
	{
		size_t Index = (size_t)CarTypeID; // a negative id becomes a huge one

		return Index < size() ? std::vector<CarConfig>::operator[](Index) : DefaultCarConfig;
	}

	CarConfigList& operator=(std::vector<CarConfig>&& Other)
	{
		std::vector<CarConfig>::operator=(std::move(Other));
		return *this;
	}
};

CarConfigList CarConfigs;

// _FNGFixes.ini
struct Child
{
	char Prefix[64];
};

struct FNGFix
{
	char FNGName[64];
	char ObjectPrefix[64];
	int NumberOfObjects;
	std::vector<Child> Children;
};

std::vector<FNGFix> FNGFixes;

// _RimBrands.ini
struct RimBrand
{
	DWORD BrandNameHash;
	DWORD StringHash;
	DWORD TextureHash;
	bool NoRimSize;
	bool HideBrandName;
	bool AvailableForRegularCars;
	bool AvailableForSUVs;
	char BrandName[32];
};

std::vector<RimBrand> RimBrands;

// _VinylGroups.ini
struct VinylGroup
{
	int Index;
	DWORD StringHash;
	DWORD TextureHash;
	char CameraInfoName[MAX_PATH];
};

std::vector<VinylGroup> VinylGroups;

// _PaintGroups.ini
struct PaintGroup
{
	DWORD BrandNameHash;
	DWORD StringHash;
	bool AvailableForBody;
	bool AvailableForRims;
	bool AvailableForBrakes;
	bool AvailableForHoses;
	bool AvailableForTrunk;
	bool AvailableForMuffler;
	bool AvailableForVinyl;
};

std::vector<PaintGroup> PaintGroups;
int PaintStockGroupID = -1; // "Stock" group (LoadPaintGroups), takes the paint off

int NumAvailablePaintGroups = 0;
int AvailablePaintGroups[MaximumPaintBrandCount];

// _StarGazer.ini
struct StarGazer
{
	int MaxStars;
	int MaxRep;
	int ForceRep;
	int Rep[StarGazerMaxStars + 1];
};

StarGazer TheStarGazer;

// Camera Info Stuff is in CameraInfo.h
bool UseCameraInfo = false;
bool StaticCameraGenericFallback = true;
bool SortStockCarsByStage = false;

float CarSelectTireSteerAngle_Backup;

std::filesystem::path CurrentWorkingDirectory;

DWORD ColorHashes[5][4] = {
	{CT_bStringHash("RED"),		CT_bStringHash("GREEN"),		CT_bStringHash("BLUE"),			CT_bStringHash("ALPHA")		 },
	{CT_bStringHash("RED2"),	CT_bStringHash("GREEN2"),		CT_bStringHash("BLUE2"),		CT_bStringHash("ALPHA2")	 },
	{CT_bStringHash("DISPRED"),	CT_bStringHash("DISPGREEN"),	CT_bStringHash("DISPBLUE"),		CT_bStringHash("DISPALPHA")	 },
	{CT_bStringHash("REDR"),	CT_bStringHash("GREENR"),		CT_bStringHash("BLUER"),		CT_bStringHash("ALPHAR")	 },
	{CT_bStringHash("REDR2"),	CT_bStringHash("GREENR2"),		CT_bStringHash("BLUER2"),		CT_bStringHash("ALPHAR2")	 }
};

char* DefaultPerformancePartNames[]
{
	(char*)"WT_REMOVE_REAR_SEATS",
	(char*)"WT_REMOVE_INTERIOR_PANELS",
	(char*)"WT_LIGHTWEIGHT_WINDOWS",
	(char*)"WT_LIGHTWEIGHT_SEATS",
	(char*)"WT_LIGHTWEIGHT_DOORS",
	(char*)"WT_FOAM_FILLED_INTERIOR",
	(char*)"TR_SHORT_THROW_SHIFT_KIT",
	(char*)"TR_LIGHT_FLYWHEEL",
	(char*)"TR_DIFFERENTIAL",
	(char*)"TR_LIMITED_SLIP_DIFFERENTIAL",
	(char*)"TR_HIGH_PERFORMANCE_CLUTCH",
	(char*)"TR_6_SPEED_TRANSMISSION",
	(char*)"NO_DRY_SHOT_OF_NITROUS",
	(char*)"NO_WET_SHOT_OF_NITROUS",
	(char*)"NO_DIRECT_PORT_NITROUS_OXIDE",
	(char*)"EN_MUFFLER",
	(char*)"EN_COLD_AIR_INTAKE_SYSTEM",
	(char*)"EN_REPLACE_HEADERS",
	(char*)"EN_MILD_CAMSHAFT_AND_CAM_GEARS",
	(char*)"EN_CAT_BACK_EXHAUST_SYSTEM",
	(char*)"EN_HIGH_FLOW_INTAKE_MANIFOLD",
	(char*)"EN_LARGER_DIAMETER_DOWNPIPE",
	(char*)"EN_RACING_CAMSHAFT_AND_GEARS",
	(char*)"EN_PORT_AND_POLISH_HEADS",
	(char*)"EN_BLUEPRINT_THE_BLOCK",
	(char*)"EN_HIGH_FLOW_HEADERS",
	(char*)"TU_STAGE_1_TURBO_KIT",
	(char*)"TU_STAGE_2_TURBO_KIT",
	(char*)"TU_STAGE_3_TURBO_KIT",
	(char*)"SU_SPORT_SPRINGS_AND_SHOCKS",
	(char*)"SU_STRUT_TOWER_BAR",
	(char*)"SU_PERFORMANCE_SPRINGS_AND_SHOCKS",
	(char*)"SU_FRONT_AND_REAR_SWAY_BARS",
	(char*)"SU_FRONT_AND_REAR_TIE_BARS",
	(char*)"SU_UPGRADE_BUSHINGS",
	(char*)"SU_COIL_OVER_SUSPENSION_SYSTEM",
	(char*)"SU_CAMBER_KIT",
	(char*)"SU_LARGE_DIAMETER_SWAY_BARS",
	(char*)"BR_STREET_COMPOUND_BRAKE_PADS",
	(char*)"BR_STEEL_BRAIDED_BRAKE_LINES",
	(char*)"BR_CROSS_DRILLED_ROTORS",
	(char*)"BR_LARGE_DIAMETER_ROTORS",
	(char*)"BR_RACE_COMPOUND_BRAKE_PADS",
	(char*)"BR_CROSS_DRILLED_AND_SLOTTED_ROTORS",
	(char*)"BR_6_PISTON_RACING_CALIPERS",
	(char*)"EC_REMOVE_SPEED_LIMITER",
	(char*)"EC_PERFORMANCE_CHIP",
	(char*)"EC_HIGH_FLOW_FUEL_PUMP",
	(char*)"EC_FUEL_PRESSURE_REGULATOR",
	(char*)"EC_FUEL_RAIL",
	(char*)"EC_FUEL_FILTER",
	(char*)"EC_ENGINE_MANAGEMENT_UNIT",
	(char*)"EC_FUEL_INJECTORS",
	(char*)"TI_STREET_PERFORMANCE_TIRES",
	(char*)"TI_PRO_PERFORMANCE_TIRES",
	(char*)"TI_EXTREME_PERFORMANCE_TIRES",
	(char*)"AE_FRONT_BUMPER_L1",
	(char*)"AE_FRONT_BUMPER_L2",
	(char*)"AE_FRONT_BUMPER_L3",
	(char*)"AE_SIDESKIRTS_L1",
	(char*)"AE_SIDESKIRTS_L2",
	(char*)"AE_SIDESKIRTS_L3",
	(char*)"AE_REAR_BUMPER_L1",
	(char*)"AE_REAR_BUMPER_L2",
	(char*)"AE_REAR_BUMPER_L3",
	(char*)"AE_SPOILER_L1",
	(char*)"AE_SPOILER_L2",
	(char*)"AE_SPOILER_L3",
	(char*)"SC_STAGE_1_SUPERCHARGER_KIT",
	(char*)"SC_STAGE_2_SUPERCHARGER_KIT",
	(char*)"SC_STAGE_3_SUPERCHARGER_KIT"
};

DWORD DefaultPerformancePartHashes[]
{
	CT_bStringHash("WT_REMOVE_REAR_SEATS"),
	CT_bStringHash("WT_REMOVE_INTERIOR_PANELS"),
	CT_bStringHash("WT_LIGHTWEIGHT_WINDOWS"),
	CT_bStringHash("WT_LIGHTWEIGHT_SEATS"),
	CT_bStringHash("WT_LIGHTWEIGHT_DOORS"),
	CT_bStringHash("WT_FOAM_FILLED_INTERIOR"),
	CT_bStringHash("TR_SHORT_THROW_SHIFT_KIT"),
	CT_bStringHash("TR_LIGHT_FLYWHEEL"),
	CT_bStringHash("TR_DIFFERENTIAL"),
	CT_bStringHash("TR_LIMITED_SLIP_DIFFERENTIAL"),
	CT_bStringHash("TR_HIGH_PERFORMANCE_CLUTCH"),
	CT_bStringHash("TR_6_SPEED_TRANSMISSION"),
	CT_bStringHash("NO_DRY_SHOT_OF_NITROUS"),
	CT_bStringHash("NO_WET_SHOT_OF_NITROUS"),
	CT_bStringHash("NO_DIRECT_PORT_NITROUS_OXIDE"),
	CT_bStringHash("EN_MUFFLER"),
	CT_bStringHash("EN_COLD_AIR_INTAKE_SYSTEM"),
	CT_bStringHash("EN_REPLACE_HEADERS"),
	CT_bStringHash("EN_MILD_CAMSHAFT_AND_CAM_GEARS"),
	CT_bStringHash("EN_CAT_BACK_EXHAUST_SYSTEM"),
	CT_bStringHash("EN_HIGH_FLOW_INTAKE_MANIFOLD"),
	CT_bStringHash("EN_LARGER_DIAMETER_DOWNPIPE"),
	CT_bStringHash("EN_RACING_CAMSHAFT_AND_GEARS"),
	CT_bStringHash("EN_PORT_AND_POLISH_HEADS"),
	CT_bStringHash("EN_BLUEPRINT_THE_BLOCK"),
	CT_bStringHash("EN_HIGH_FLOW_HEADERS"),
	CT_bStringHash("TU_STAGE_1_TURBO_KIT"),
	CT_bStringHash("TU_STAGE_2_TURBO_KIT"),
	CT_bStringHash("TU_STAGE_3_TURBO_KIT"),
	CT_bStringHash("SU_SPORT_SPRINGS_AND_SHOCKS"),
	CT_bStringHash("SU_STRUT_TOWER_BAR"),
	CT_bStringHash("SU_PERFORMANCE_SPRINGS_AND_SHOCKS"),
	CT_bStringHash("SU_FRONT_AND_REAR_SWAY_BARS"),
	CT_bStringHash("SU_FRONT_AND_REAR_TIE_BARS"),
	CT_bStringHash("SU_UPGRADE_BUSHINGS"),
	CT_bStringHash("SU_COIL_OVER_SUSPENSION_SYSTEM"),
	CT_bStringHash("SU_CAMBER_KIT"),
	CT_bStringHash("SU_LARGE_DIAMETER_SWAY_BARS"),
	CT_bStringHash("BR_STREET_COMPOUND_BRAKE_PADS"),
	CT_bStringHash("BR_STEEL_BRAIDED_BRAKE_LINES"),
	CT_bStringHash("BR_CROSS_DRILLED_ROTORS"),
	CT_bStringHash("BR_LARGE_DIAMETER_ROTORS"),
	CT_bStringHash("BR_RACE_COMPOUND_BRAKE_PADS"),
	CT_bStringHash("BR_CROSS_DRILLED_AND_SLOTTED_ROTORS"),
	CT_bStringHash("BR_6_PISTON_RACING_CALIPERS"),
	CT_bStringHash("EC_REMOVE_SPEED_LIMITER"),
	CT_bStringHash("EC_PERFORMANCE_CHIP"),
	CT_bStringHash("EC_HIGH_FLOW_FUEL_PUMP"),
	CT_bStringHash("EC_FUEL_PRESSURE_REGULATOR"),
	CT_bStringHash("EC_FUEL_RAIL"),
	CT_bStringHash("EC_FUEL_FILTER"),
	CT_bStringHash("EC_ENGINE_MANAGEMENT_UNIT"),
	CT_bStringHash("EC_FUEL_INJECTORS"),
	CT_bStringHash("TI_STREET_PERFORMANCE_TIRES"),
	CT_bStringHash("TI_PRO_PERFORMANCE_TIRES"),
	CT_bStringHash("TI_EXTREME_PERFORMANCE_TIRES"),
	CT_bStringHash("AE_FRONT_BUMPER_L1"),
	CT_bStringHash("AE_FRONT_BUMPER_L2"),
	CT_bStringHash("AE_FRONT_BUMPER_L3"),
	CT_bStringHash("AE_SIDESKIRTS_L1"),
	CT_bStringHash("AE_SIDESKIRTS_L2"),
	CT_bStringHash("AE_SIDESKIRTS_L3"),
	CT_bStringHash("AE_REAR_BUMPER_L1"),
	CT_bStringHash("AE_REAR_BUMPER_L2"),
	CT_bStringHash("AE_REAR_BUMPER_L3"),
	CT_bStringHash("AE_SPOILER_L1"),
	CT_bStringHash("AE_SPOILER_L2"),
	CT_bStringHash("AE_SPOILER_L3"),
	CT_bStringHash("SC_STAGE_1_SUPERCHARGER_KIT"),
	CT_bStringHash("SC_STAGE_2_SUPERCHARGER_KIT"),
	CT_bStringHash("SC_STAGE_3_SUPERCHARGER_KIT")
};

int DefaultUnlockedAtBootQuickRaceNorthAmerica[]
{
	0,	// PEUGOT
	1,	// FOCUS
	2,	// COROLLA
	5,	// CIVIC
	10,	// ESCALADE
	25, // GTO
	28, // LANCEREVO8
	22  // 350Z
};

int DefaultUnlockedAtBootQuickRaceRestOfWorld[]
{
	0,	// PEUGOT
	1,	// FOCUS
	2,	// COROLLA
	7,	// CORSA
	10,	// ESCALADE
	25,	// GTO
	28,	// LANCEREVO8
	22	// 350Z
};

int EUExclusiveCars[]
{
	7, // CORSA
	6 // PEUGOT106
};

int USExclusiveCars[]
{
	5, // CIVIC
	18 // RSX
};