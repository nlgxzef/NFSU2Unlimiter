#include "stdafx.h"
#include "stdio.h"
#include <string>
#include <windows.h>
#include <d3d9.h>
#include "includes\injector\injector.hpp"
#include "includes\ini.h"

using namespace std;

int CarCount, ReplacementCar, CarArraySize, CarPartCount, CarPartPartsTableSize, TrafficCarCount, TheCounter, StreamingTrafficCarManagerFix;
BYTE CarCountByte; // CarCount clamped to a byte
bool PresetCarsInCustomize, PresetCarsInQuickRace, PresetCarsInOnline, ShowPresetNames, UnlockSponsorCarsWithoutCheats, SeparateRims, AnySizeWheelComposite, KeepDamageAfterActionCameras, CarMemoryPoolFix, ReplayFreezeFix, HideVinylsWithoutTexture;
int AnySizeSkinComposite;
int SingularLightGlow;
bool DirectLightGlow;
float DirectLightGlowBrightness;
bool CustomShadersCompatibility;
int LightFlareReflectionFix;
bool DisableTrafficCarReflections;
bool CopCarsCategory, TrafficCarsCategory, ShowCarNamesEverywhere, ShowDebugCarCustomize;
bool CarRenderInfoRenderRewrite, RenderRewriteFullWheelCamber, RenderRewriteCamberPushDownFromCamber, RenderRewriteBrakeCamberOnCopy, RenderRewriteWheelPivotUsesFallbackWidth, RenderRewriteStockMirrorsPerDoor, RenderRewriteNoDamagedPartAlloc, RenderRewriteFastAllPieces, RenderRewriteNoEdgeOnTireLOD, UnpaintedRimsUseStockMaterials;

bool AllNewCarsInitiallyUnlocked, AllNewCarsCanBeDrivenByAI, DisappearingWheelsFix, ExpandMemoryPools, AddOnOpponentsPartsFix, WorldCrashFixes, EnableFNGFixes, CabinNeonFix, CFDoorsFix, RaceEngageDialogFix, RandomNameHook, ExtendFeCarLimits, DisableTextureReplacement, DisableMaterialBasedReplacement, DisableLightFlareColors, DisableExhaustFlameAndTireSmoke, DisableCamHeightAdjust, ExportCameraInfoIni, NOSGaugeColorFromExhaustFlame, PlayerTrafficCarFix, DisableExtraPositionMarkers, LightMaterialCrashFix, ScalingLightFix, ForceLightsOnInFE, LightTextureSwapInFE;

BYTE RandomlyChooseableCarConfigsNorthAmerica[256], RandomlyChooseableCarConfigsRestOfWorld[256], RandomlyChooseableSUVs[256], CarLotUnlockData[256] = { 0 };
int UnlockedAtBootQuickRaceNorthAmerica[256], UnlockedAtBootQuickRaceRestOfWorld[256];

// One table of performance setups per car, in the same order as the cars
struct PerfConfigTableEntry
{
	int NumConfigs;
	struct PerformanceConfig* Configs;
};
#define MAX_PERF_CONFIG_TABLES 256
PerfConfigTableEntry PerfConfigTables[MAX_PERF_CONFIG_TABLES]; // the game's own array holds 46
int RandomCarCount, RandomSUVCount, CarTypeID_Temp, CarTypeHash_Temp, CarOriginResultTemp, LinkLicensePlateToTrunk_Temp, ForceLightFlaresOn, FilterDecalsByInitials;

char AttachmentNameBuf[64];

#include "InGameFunctions.h"
#include "UserCalls.h"
#include "GlobalVariables.h"
#include "UnlockablesMap.h"
#include "DialogInterface.h"
#include "CameraInfo.h"
#include "CarPart.h"
#include "CarPartDatabase.h"
#include "PartAnimations.h"
#include "CarRenderInfo.h"
#include "RideInfo.h"
#include "eViewPlatInterface.h"
#include "RidePhysicsInfo.h"
#include "CarLoader.h"
#include "TrackStreamer.h"
#include "CarCustomizeManager.h"
#include "CustomizationScreenManager.h"
#include "SelectCarCameraMover.h"
#include "CubicCameraMover.h"
#include "HeadlightProjection.h"
#include "GarageMainScreen.h"
#include "PlayerCareerState.h"
#include "StarGazerGuide.h"
#include "DetailsPane.h"
#include "TexturePainter.h"
#include "PartSelectionScreen.h"
#include "ChooseRimBrand.h"
#include "IceCategoryTrunkThing.h"
#include "IceSelectionScreen.h"
#include "IcePartsBrowser.h"
#include "NeonPartsBrowser.h"
#include "CustomizeNeonMenu.h"
#include "ChooseDecalCategory.h"
#include "ChooseDecalScreen.h"
#include "ChoosePaintScreen.h"
#include "ChooseVinylLayerScreen.h"
#include "ChooseSpinnerBrand.h"
#include "ChooseCustomizeCategory.h"
#include "ChoosePerfCategory.h"
#include "ChoosePerformancePackages.h"
#include "PerfPart.h"
#include "BuyPerfPartWidget.h"
#include "PartInfoWidget.h"
#include "BuyPerformanceParts.h"
#include "ChoosePaintShopCategory.h"
#include "RimsBrowser.h"
#include "FEPackage.h"
#include "CareerEventData.h"
#include "StreamingTrafficCarManager.h"
#include "RandomCharacterNames.h"
#include "Tachometer.h"
#include "NitrousGauge.h"
#include "HUD_Customizer.h"
#include "CustomHUD_Browser.h"
#include "FeCarLimits.h"
#include "PresetCars.h"
#include "UnlockSystem.h"
#include "Helpers.h"
#include "CarSoundTuner.h"
#include "BigFileVFS.h"
#include "EngineSFXGuard.h"
#include "AIEngineBank.h"
#include "UnlimiterData.h"
#include "TrackLoader.h"
#include "Game.h"
#include "NetCarData.h"
#include "ExtraPositionMarkers.h"

int Init()
{
	CurrentWorkingDirectory = std::filesystem::current_path();

	auto UnlimiterSettings = CurrentWorkingDirectory / "NFSU2UnlimiterSettings.ini";
	mINI::INIFile NFSU2UnlimiterSettingsINIFile(UnlimiterSettings.string());
	mINI::INIStructure Settings;
	NFSU2UnlimiterSettingsINIFile.read(Settings);

	// Main
	ReplacementCar = mINI_ReadInteger(Settings, "Main", "ReplacementCar",
		mINI_ReadInteger(Settings, "Main", "ReplacementModel", 1)); 
	AllNewCarsInitiallyUnlocked = mINI_ReadInteger(Settings, "Main", "AllNewCarsInitiallyUnlocked", 0) != 0;
	AllNewCarsCanBeDrivenByAI = mINI_ReadInteger(Settings, "Main", "AllNewCarsCanBeDrivenByAI", 0) != 0;
	RandomNameHook = mINI_ReadInteger(Settings, "Main", "RandomNameHook",
		mINI_ReadInteger(Settings, "Main", "EnableRandomNameHook", 1)) != 0;
	SeparateRims = mINI_ReadInteger(Settings, "Main", "SeparateRims", 1) != 0;
	AnySizeWheelComposite = mINI_ReadInteger(Settings, "Main", "AnySizeWheelComposite", 1) != 0;
	AnySizeSkinComposite = mINI_ReadInteger(Settings, "Main", "AnySizeSkinComposite", 1);

	// Fixes
	DisappearingWheelsFix = mINI_ReadInteger(Settings, "Fixes", "DisappearingWheelsFix", 1) != 0;
	LightMaterialCrashFix = mINI_ReadInteger(Settings, "Fixes", "LightMaterialCrashFix", 0) != 0;
	ScalingLightFix = mINI_ReadInteger(Settings, "Fixes", "ScalingLightFix", 0) != 0;
	ForceLightsOnInFE = mINI_ReadInteger(Settings, "Misc", "ForceLightsOnInFE", 0) != 0;
	LightTextureSwapInFE = mINI_ReadInteger(Settings, "Misc", "LightTextureSwapInFE", 1) != 0;
	WorldCrashFixes = mINI_ReadInteger(Settings, "Fixes", "WorldCrashFixes", 1) != 0;
	CabinNeonFix = mINI_ReadInteger(Settings, "Fixes", "CabinNeonFix", 1) != 0;
	CFDoorsFix = mINI_ReadInteger(Settings, "Fixes", "CarbonFiberDoorsFix", 1) != 0;
	RaceEngageDialogFix = mINI_ReadInteger(Settings, "Fixes", "RaceEngageDialogFix", 1) != 0;
	EnableFNGFixes = mINI_ReadInteger(Settings, "Fixes", "FNGFix", 0) != 0;
	StreamingTrafficCarManagerFix = mINI_ReadInteger(Settings, "Fixes", "StreamingTrafficCarManagerFix", 0);
	HiddenSpecialtiesInGarage = ParseHiddenSpecialties(mINI_ReadString(Settings, "Fixes", "HideSpecialtiesInGarage", "0"));
	EngineSFXGuard = mINI_ReadInteger(Settings, "Fixes", "EngineSFXGuard", 1) != 0;
	AIEngineBankFix = mINI_ReadInteger(Settings, "Fixes", "AIEngineBankFix", 1) != 0;
	PlayerTrafficCarFix = mINI_ReadInteger(Settings, "Fixes", "PlayerTrafficCarFix", 1) != 0;
	KeepDamageAfterActionCameras = mINI_ReadInteger(Settings, "Fixes", "KeepDamageAfterActionCameras", 1) != 0;
	CarMemoryPoolFix = mINI_ReadInteger(Settings, "Fixes", "CarMemoryPoolFix", 1) != 0;
	ReplayFreezeFix = mINI_ReadInteger(Settings, "Fixes", "ReplayFreezeFix", 1) != 0;
	LightFlareReflectionFix = mINI_ReadInteger(Settings, "Fixes", "LightFlareReflectionFix", 2);

	// Sound
	CarSoundTunerEnabled = mINI_ReadInteger(Settings, "Sound", "CarSoundTuner", 1) != 0;
	BigFileVFSHandlePoolSize = mINI_ReadInteger(Settings, "Sound", "BigFileVFSHandlePoolSize", 64);
	SerializeBigFileVFS = mINI_ReadInteger(Settings, "Sound", "SerializeBigFileVFS", 1) != 0;
	SkipLegacyCSTCheck = mINI_ReadInteger(Settings, "Sound", "SkipLegacyCSTCheck", 0) != 0;
	ForceUpgradeFromLegacyCST = mINI_ReadInteger(Settings, "Sound", "UpgradeFromLegacyCST", 0) != 0;
	UseLegacyCSTData = mINI_ReadInteger(Settings, "Sound", "UseLegacyCSTData", 0) != 0;
	ExportCarSoundData = mINI_ReadInteger(Settings, "Sound", "ExportCarSoundData", 0) != 0;

	// Misc
	ExpandMemoryPools = mINI_ReadInteger(Settings, "Misc", "ExpandMemoryPools", 1) != 0;
	AddOnOpponentsPartsFix = mINI_ReadInteger(Settings, "Misc", "ForceStockPartsOnAddOnOpponents", 0) != 0;
	ExtendFeCarLimits = mINI_ReadInteger(Settings, "Misc", "ExtendFeCarLimits", 1) != 0;// Doubles the amount of stock and tuned cars a player can have in a profile.
	StaticCameraGenericFallback = mINI_ReadInteger(Settings, "Misc", "StaticCameraGenericFallback", 1) != 0;
	SingularLightGlow = mINI_ReadInteger(Settings, "Misc", "SingularLightGlow", 1);
	DirectLightGlow = mINI_ReadInteger(Settings, "Misc", "DirectLightGlow", 0) != 0;
	DirectLightGlowBrightness = mINI_ReadFloat(Settings, "Misc", "DirectLightGlowBrightness", 1.0f);
	if (!(DirectLightGlowBrightness >= 0.0f)) DirectLightGlowBrightness = 0.0f;
	CustomShadersCompatibility = GetModuleHandleA("NFSU2CustomShaders.asi") != NULL;
	SortStockCarsByStage = mINI_ReadInteger(Settings, "Misc", "SortStockCarsByStage", 0) != 0;
	FilterDecalsByInitials = Clamp(mINI_ReadInteger(Settings, "Misc", "FilterDecalsByInitials", 1), 0, 2);
	HoodDecalsOnCustomHoods = mINI_ReadInteger(Settings, "Misc", "HoodDecalsOnCustomHoods", 1) != 0;
	HideVinylsWithoutTexture = mINI_ReadInteger(Settings, "Misc", "HideVinylsWithoutTexture", 1) != 0;
	NOSGaugeColorFromExhaustFlame = mINI_ReadInteger(Settings, "Misc", "NOSGaugeColorFromExhaustFlame", 1) != 0;
	GarageShowsOwnedPartsOnly = mINI_ReadInteger(Settings, "Misc", "GarageShowsOwnedPartsOnly", 0) != 0;
	ShowDebugCarCustomize = mINI_ReadInteger(Settings, "Misc", "ShowDebugCarCustomize", 0) != 0;

	if (!ShowDebugCarCustomize && GetModuleHandleA("NFSU2ExtraOptions.asi")) // Also check ExOpts
	{
		auto ExtraOptionsSettings = CurrentWorkingDirectory / "NFSU2ExtraOptionsSettings.ini";
		mINI::INIFile NFSU2ExtraOptionsSettingsINIFile(ExtraOptionsSettings.string());
		mINI::INIStructure ExtraOptions;
		NFSU2ExtraOptionsSettingsINIFile.read(ExtraOptions);

		ShowDebugCarCustomize = mINI_ReadInteger(ExtraOptions, "Menu", "ShowDebugCarCustomize", 0) != 0;
	}

	CarRenderInfoRenderRewrite = mINI_ReadInteger(Settings, "Misc", "CarRenderInfoRenderRewrite", 0) != 0;

	// CarRenderInfo::Render Rewrite
	RenderRewriteFullWheelCamber = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "FullWheelCamber", 1) != 0;
	RenderRewriteCamberPushDownFromCamber = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "PushDownFromCamber", 1) != 0;
	RenderRewriteBrakeCamberOnCopy = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "BrakeCamberOnCopy", 1) != 0;
	RenderRewriteWheelPivotUsesFallbackWidth = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "WheelPivotUsesFallbackWidth", 1) != 0;
	RenderRewriteStockMirrorsPerDoor = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "StockMirrorsPerDoor", 1) != 0;
	RenderRewriteNoDamagedPartAlloc = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "NoDamagedPartAlloc", 1) != 0;
	RenderRewriteNoEdgeOnTireLOD = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "NoEdgeOnTireLOD", 1) != 0;
	RenderRewriteFastAllPieces = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "RenderAllModelsOnFast", 1) != 0;
	DisableTrafficCarReflections = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "DisableTrafficCarReflections", 0) != 0;
	UnpaintedRimsUseStockMaterials = mINI_ReadInteger(Settings, "CarRenderInfoRenderRewrite", "UnpaintedRimsUseStockMaterials", 1) != 0;

	// Preset Cars
	PresetCarsInCustomize = mINI_ReadInteger(Settings, "PresetCars", "EnableInCustomize", mINI_ReadInteger(Settings, "SponsorCars", "EnableInCustomize", 0)) != 0;
	PresetCarsInQuickRace = mINI_ReadInteger(Settings, "PresetCars", "EnableInQuickRace", mINI_ReadInteger(Settings, "SponsorCars", "EnableInQuickRace", 0)) != 0;
	PresetCarsInOnline = mINI_ReadInteger(Settings, "PresetCars", "EnableInOnline", mINI_ReadInteger(Settings, "SponsorCars", "EnableInOnline", 0)) != 0;
	ShowPresetNames = mINI_ReadInteger(Settings, "PresetCars", "ShowPresetNames", mINI_ReadInteger(Settings, "SponsorCars", "ShowPresetNames", 0)) != 0;
	UnlockSponsorCarsWithoutCheats = mINI_ReadInteger(Settings, "PresetCars", "UnlockWithoutCheats", mINI_ReadInteger(Settings, "SponsorCars", "UnlockWithoutCheats", 0)) != 0;
	CopCarsCategory = mINI_ReadInteger(Settings, "PresetCars", "CopCars", mINI_ReadInteger(Settings, "CarCategories", "CopCars", 0)) != 0;
	TrafficCarsCategory = mINI_ReadInteger(Settings, "PresetCars", "TrafficCars", mINI_ReadInteger(Settings, "CarCategories", "TrafficCars", 0)) != 0;
	ShowCarNamesEverywhere = mINI_ReadInteger(Settings, "PresetCars", "ShowCarNames", mINI_ReadInteger(Settings, "CarCategories", "ShowCarNames", 0)) != 0;

	// Debug
	DisableTextureReplacement = mINI_ReadInteger(Settings, "Debug", "DisableTextureReplacement", 0) != 0;
	DisableMaterialBasedReplacement = mINI_ReadInteger(Settings, "Debug", "DisableMaterialBasedReplacement", 0) != 0;
	DisableLightFlareColors = mINI_ReadInteger(Settings, "Debug", "DisableLightFlareColors", 0) != 0;
	DisableExhaustFlameAndTireSmoke = mINI_ReadInteger(Settings, "Debug", "DisableExhaustFlameAndTireSmoke", 0) != 0;
	DisableExtraPositionMarkers = mINI_ReadInteger(Settings, "Debug", "DisableExtraPositionMarkers", 0) != 0;
	DisableCamHeightAdjust = mINI_ReadInteger(Settings, "Debug", "DisableCamHeightAdjust", 0) != 0;
	UseUnlimiterEmitter = mINI_ReadInteger(Settings, "Debug", "DisableUnlimiterEmitter", 0) == 0;
	ForceLightFlaresOn = mINI_ReadInteger(Settings, "Debug", "ForceLightFlaresOn", 0);
	ExportCameraInfoIni = mINI_ReadInteger(Settings, "Debug", "ExportCameraInfo", 0) != 0;
	EnableReleasePrintf = mINI_ReadInteger(Settings, "Debug", "EnableReleasePrintf", EnableReleasePrintf) != 0;

	// Count Cars Automatically
	hb_LoaderCarInfo.fun = *(LoaderCarInfo_t*)0x7FA898;
	injector::WriteMemory(0x7FA898, &LoaderCarInfo_Hook, true); // LoaderTable

	// Fix car lot unlock crash
	for (TheCounter = 0; TheCounter < 256; TheCounter++) CarLotUnlockData[TheCounter] = 1; // fill with 1s
	injector::MakeRangedNOP(0x513C5A, 0x513C6C, true); // disable game's own array
	injector::MakeJMP(0x513CD5, PlayerCareerState_BuildUnlockedCareerCarList_CarLotFixWriteCodeCave, true); // PlayerCareerState::BuildUnlockedCareerCarList
	injector::MakeJMP(0x513CF0, PlayerCareerState_BuildUnlockedCareerCarList_CarLotFixReadCodeCave, true);

	if (AllNewCarsInitiallyUnlocked)
	{
		injector::MakeNOP(0x513CD5, 5, true);
	}

	// Fix Performance Config
	injector::WriteMemory(0x59945D, &PerfConfigTables[0].Configs, true); // LoaderPerformanceConfigChunk
	injector::WriteMemory(0x59A457, &PerfConfigTables[0].Configs, true); // GetMinMaxPerformanceMeasure
	injector::WriteMemory(0x59A460, &PerfConfigTables[0].Configs, true); // GetMinMaxPerformanceMeasure
	injector::WriteMemory(0x5B69CF, &PerfConfigTables[0].Configs, true); // RidePhysicsInfo::GetPerformanceMeasure
	injector::WriteMemory(0x5B6B41, &PerfConfigTables[0].Configs, true); // RidePhysicsInfo::MatchPerformance
	injector::WriteMemory(0x5B6BA8, &PerfConfigTables[0].Configs, true); // RidePhysicsInfo::MatchPerformance
	injector::WriteMemory(0x59A46E, PerfConfigTables, true); // GetMinMaxPerformanceMeasure
	injector::WriteMemory(0x5B6B33, PerfConfigTables, true); // RidePhysicsInfo::MatchPerformance
	injector::WriteMemory(0x5B6B99, PerfConfigTables, true); // RidePhysicsInfo::MatchPerformance
	injector::WriteMemory(0x59946E, &PerfConfigTables[MAX_PERF_CONFIG_TABLES].Configs, true); // LoaderPerformanceConfigChunk, end of the array
	injector::MakeJMP(0x5994BB, LoaderPerformanceConfigChunk_PerformanceConfigFixCodeCave, true); // LoaderPerformanceConfigChunk, Cars without a table in the file reuse the loaded ones

	// Fix Invisible Wheels
	if (DisappearingWheelsFix) injector::WriteMemory<BYTE>(0x60c5a9, 0x01, true); // CarPartCuller::CullParts

	// (Attempt to) fix a crash with replacing light materials on a missing model
	if (LightMaterialCrashFix) injector::MakeJMP(0x48D860, eModel_ReplaceLightMaterial, true); // eModel::ReplaceLightMaterial

	// Light the scaled tires, spinners and brakes without their scale
	if (ScalingLightFix)
	{
		// CarRenderInfo::Render
		injector::MakeCALL(0x6286D7, elCloneLightContext_Unscaled, true); // tire FL
		injector::MakeCALL(0x62955E, elCloneLightContext_Unscaled, true); // spinner FL
		injector::MakeCALL(0x62A036, elCloneLightContext_Unscaled, true); // tire FR
		injector::MakeCALL(0x62AB1F, elCloneLightContext_Unscaled, true); // spinner FR
		injector::MakeCALL(0x62B5FB, elCloneLightContext_Unscaled, true); // tire RR
		injector::MakeCALL(0x62C127, elCloneLightContext_Unscaled, true); // spinner RR
		injector::MakeCALL(0x62CFCD, elCloneLightContext_Unscaled, true); // tire RL
		injector::MakeCALL(0x62DE7D, elCloneLightContext_Unscaled, true); // spinner RL
		injector::MakeCALL(0x62EB16, elCloneLightContext_Unscaled, true); // brake FL
		injector::MakeCALL(0x62F277, elCloneLightContext_Unscaled, true); // brake FR
		injector::MakeCALL(0x62FA3E, elCloneLightContext_Unscaled, true); // brake RR
		injector::MakeCALL(0x630498, elCloneLightContext_Unscaled, true); // brake RL

		// CarRenderInfo::RenderFast
		injector::MakeCALL(0x61875D, elCloneLightContext_Unscaled, true); // tire FL
		injector::MakeCALL(0x619156, elCloneLightContext_Unscaled, true); // tire FR
		injector::MakeCALL(0x619C11, elCloneLightContext_Unscaled, true); // tire RR
		injector::MakeCALL(0x61AAC1, elCloneLightContext_Unscaled, true); // tire RL
	}

	// Draw the light flares on front end cars all the time, not only while browsing headlights
	if (ForceLightsOnInFE)
	{
		injector::WriteMemory<BYTE>(0x61ACE0, 0xB8, true); // RenderFEFlares: mov eax, 1 instead of reading RenderFECarFlares
		injector::WriteMemory<int>(0x61ACE1, 1, true);
	}

	// Disable Tire Mask Rendering
	injector::MakeRangedNOP(0x62DEB9, 0x62DEBF, true); // CarRenderInfo::Render
	injector::MakeJMP(0x62DEB9, 0x62DF66, true);

	// Render LOD A brakes in game world
	injector::MakeRangedNOP(0x62E01D, 0x62E020, true); // CarRenderInfo::Render
	injector::WriteMemory<WORD>(0x62E01D, 0xC930, true); // xor cl,cl

	// Fix logos and give traffic cars their own prefix
	injector::MakeJMP(0x511E60, GetCarTypeLogoHash, true); // 10 references

	// Extra Customization
	// Body shop
	injector::MakeCALL(0x54FAFB, PartSelectionScreen_SetupBodyShop, true); // PartSelectionScreen::Setup
	injector::MakeJMP(0x566B7A, PartSelectionScreen_NotificationMessage_WidebodyWarningCodeCave, true); // PartSelectionScreen::NotificationMessage

	// Specialties shop & Trunk Audio
	injector::MakeCALL(0x55C097, IceSelectionScreen_Setup, true); // IceSelectionScreen::IceSelectionScreen
	injector::WriteMemory(0x79D688, &IceSelectionScreen_Setup, true); // IceSelectionScreen::vtable
	injector::WriteMemory(0x79BE58, &IceCategoryTrunkThing_React, true); // IceCategoryTrunkThing::vtable, React

	// Rims menu
	injector::MakeCALL(0x5530A7, ChooseRimBrand_Setup, true); // ChooseRimBrand::ChooseRimBrand
	injector::WriteMemory(0x79CA8C, &ChooseRimBrand_Setup, true); // ChooseRimBrand::vtable

	// Remove rim size restrictions
	injector::MakeJMP(0x539B70, IsRimAvailable, true); // 4 references

	// Allow brands to hide their names on rim selection screen + details pane
	injector::WriteMemory(0x79D87C, &RimsBrowser_NotificationMessage, true); // RimsBrowser::vtable
	injector::WriteMemory(0x79D884, &RimsBrowser_RefreshHeader, true); // RimsBrowser::vtable
	injector::MakeCALL(0x567D34, RimsBrowser_StartBrowsingRims, true); // RimsBrowser::NotificationMessage
	injector::MakeCALL(0x568010, RimsBrowser_StartBrowsingRims, true); // RimsBrowser::NotificationMessage
	injector::MakeCALL(0x567C4B, RimsBrowser_StopBrowsingRims, true); // RimsBrowser::NotificationMessage
	injector::MakeCALL(0x567D0C, RimsBrowser_StopBrowsingRims, true); // RimsBrowser::NotificationMessage
	injector::MakeCALL(0x567E65, RimsBrowser_StopBrowsingRims, true); // RimsBrowser::NotificationMessage
		
	// Vinyls menu
	injector::MakeCALL(0x54FAF2, PartSelectionScreen_SetupVinyls, true); // PartSelectionScreen::SetupVinyls
	injector::MakeCALL(0x5221A8, GetIconHashForVinylGroup, true); // ChooseVinylLayerScreen::AddLayerOption
	injector::MakeCALL(0x5221E9, GetIconHashForVinylGroup, true); // ChooseVinylLayerScreen::AddLayerOption

	// Neon menu
	injector::MakeCALL(0x55356B, CustomizeNeonMenu_Setup, true); // CustomizeNeonMenu::CustomizeNeonMenu
	injector::WriteMemory(0x79CB04, &CustomizeNeonMenu_NotificationMessage, true); // CustomizeNeonMenu::vtable
	injector::WriteMemory(0x79CB10, &CustomizeNeonMenu_Setup, true); // CustomizeNeonMenu::vtable

	// Decals menu
	injector::MakeCALL(0x553195, ChooseDecalCategory_Setup, true); // ChooseDecalCategory::ChooseDecalCategory
	injector::WriteMemory(0x79CAA8, &ChooseDecalCategory_Setup, true); // ChooseDecalCategory::vtable
	injector::MakeJMP(0x521940, CarCustomizeManager_GetLayoutPart, true); //CarCustomizeManager::GetLayoutPart, 4 references
	injector::MakeCALL(0x56B5F0, ChooseDecalCategory_InstallNeededLayoutPart, true); //ChooseDecalCategory::NotificationMessage
	injector::MakeCALL(0x56B823, ChooseDecalCategory_InstallNeededLayoutPart, true); //ChooseDecalCategory::NotificationMessage
	injector::MakeCALL(0x56B58D, ChooseDecalCategory_NeedsNewLayoutPart, true); //ChooseDecalCategory::NotificationMessage
	injector::WriteMemory<BYTE>(0x56B557, 0xEB, true); // ChooseDecalCategory::NotificationMessage, force enable hood decals menu

	// Paint menu
	injector::MakeCALL(0x563C64, ChoosePaintScreen_BuildPaintCategoryList, true); // ChoosePaintScreen::Setup
	injector::MakeCALL(0x5635C5, ChoosePaintScreen_CanPaintThisPart, true); // ChoosePaintScreen::NotificationMessage
	injector::WriteMemory(0x79D8FC, &ChoosePaintScreen_RefreshHeader, true); // ChoosePaintScreen::vtable
	//injector::MakeCALL(0x530885, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::IsPaintMenuLocked (shows locked)
	injector::MakeCALL(0x53C122, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::BuildPaintCategoryList
	injector::MakeCALL(0x55CC67, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::StartBrowsingPaints
	injector::MakeCALL(0x55D09C, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::StopBrowsingPaints
	//injector::MakeCALL(0x56344C, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::NotificationMessage (crash)
	//injector::MakeCALL(0x563A1E, ChoosePaintScreen_GetPaintBrandHashFromCarSlotId, true); // ChoosePaintScreen::NotificationMessage (crash)
	// Restore trunk audio paint
	injector::WriteMemory<BYTE>(0x50F625, 1, true); // PAINT_AUDIO - ChoosePaintScreen::GetPaintBrandHashFromCarSlotId
	injector::MakeRangedNOP(0x55CCE9, 0x55CCFA, true); // ChoosePaintScreen::StartBrowsingPaints, Disable vanilla anim thingy
	injector::MakeRangedNOP(0x55CECD, 0x55CEDE, true); // ChoosePaintScreen::StopBrowsingPaints, Disable vanilla anim thingy
	injector::MakeCALL(0x5635D0, ChoosePaintScreen_StartBrowsingPaints, true); // ChoosePaintScreen::NotificationMessage
	injector::MakeCALL(0x563CA1, ChoosePaintScreen_StartBrowsingPaints, true); // ChoosePaintScreen::Setup
	injector::MakeCALL(0x563B78, CarCustomizeManager_AddPaintDatumToSetup, true); // ChoosePaintScreen::NotificationMessage
	injector::MakeCALL(0x5638D5, ChoosePaintScreen_StopBrowsingPaints, true);  // ChoosePaintScreen::NotificationMessage
	injector::MakeCALL(0x563AE6, ChoosePaintScreen_StopBrowsingPaints, true);  // ChoosePaintScreen::NotificationMessage
	injector::MakeCALL(0x563B81, ChoosePaintScreen_StopBrowsingPaints, true);  // ChoosePaintScreen::NotificationMessage
	injector::WriteMemory(0x563C4C, &PushCantPaintTrunkDialogText, true); // ChoosePaintScreen::NotificationMessage
	injector::MakeCALL(0x55CC75, ChoosePaintScreen_BuildPaintList, true); // ChoosePaintScreen::StartBrowsingPaints
	injector::MakeCALL(0x55CCA9, ChoosePaintScreen_BuildPaintList, true); // ChoosePaintScreen::StartBrowsingPaints
	injector::MakeCALL(0x55D146, ChoosePaintScreen_BuildPaintList, true); // ChoosePaintScreen::ScrollPaintTypes
	injector::MakeCALL(0x563C9A, ChoosePaintScreen_BuildPaintList, true); // ChoosePaintScreen::Setup
	injector::MakeCALL(0x55D313, ChoosePaintScreen_ScrollVertically, true); // ChoosePaintScreen::ScrollPaints
	injector::MakeCALL(0x563A01, ChoosePaintScreen_ScrollPaints, true); // ChoosePaintScreen::NotificationMessage

	// Carbon fiber menu
	injector::MakeCALL(0x567091, PartSelectionScreen_SetupCarbonParts, true); // PartSelectionScreen::NotificationMessage
	injector::MakeCALL(0x5677C8, PartSelectionScreen_SetupCarbonParts, true); // PartSelectionScreen::NotificationMessage

	// Add details pane for Parts
	injector::MakeCALL(0x54FB02, PartSelectionScreen_RefreshHeader, true); // PartSelectionScreen::Setup
	injector::MakeCALL(0x546019, PartSelectionScreen_RefreshHeader, true); // PartSelectionScreen::SetupCarbonParts
	//injector::MakeCALL(0x54FA96, PartSelectionScreen_RefreshHeader, true); // PartSelectionScreen::ScrollHorizontal
	injector::MakeCALL(0x55EEDF, PartSelectionScreen_RefreshHeader, true); // PartSelectionScreen::StartBrowsingParts
	injector::MakeCALL(0x55ED53, PartSelectionScreen_RefreshHeader, true); // PartSelectionScreen::ScrollVertical

	// Add animations + details pane
	injector::MakeCALL(0x566854, PartSelectionScreen_StartBrowsingParts, true); // PartSelectionScreen::NotificationMessage
	injector::MakeCALL(0x56659A, PartSelectionScreen_StopBrowsingParts, true); // PartSelectionScreen::NotificationMessage

	// Add animations for Specialties & other stuff
	injector::MakeCALL(0x556A87, IceSelectionScreen_DoSpecialScroll, true); // IceSelectionScreen::StartBrowsingParts
	injector::MakeCALL(0x568B7B, IceSelectionScreen_DoSpecialScroll, true); // IceSelectionScreen::NotificationMessage
	injector::MakeCALL(0x56892C, IceSelectionScreen_StartBrowsingParts, true); // IceSelectionScreen::NotificationMessage
	injector::MakeCALL(0x5594DF, IceSelectionScreen_StartBrowsingParts, true); // IceSelectionScreen::Setup
	injector::MakeCALL(0x56945B, IcePartsBrowser_DoTheAnimation, true); // IcePartsBrowser::NotificationMessage
	injector::MakeCALL(0x54E8C9, HelpBar_GetButtonText, true); // sub_54E6E0, help bar button labels
	injector::MakeCALL(0x568AF6, IceSelectionScreen_StopBrowsingParts, true); // IceSelectionScreen::NotificationMessage
	injector::MakeCALL(0x568C34, IceSelectionScreen_ForwardHelpBarButton1, true); // IceSelectionScreen::NotificationMessage, help bar button -> PAD_BUTTON1

	// Add animations for Neon
	injector::MakeJMP(0x50F290, CustomizeNeonMenu_DoSpecialScroll, true); // 4 references

	// Custom part icons
	injector::MakeCALL(0x55EE65, PartSelectionScreen_BuildPartsList, true); // PartSelectionScreen::StartBrowsingParts

	// Custom part color
	injector::MakeCALL(0x56C069, IcePartsBrowser_BuildPartsList, true); // IcePartsBrowser::IcePartsBrowser

	// New NotificationMessages
	injector::WriteMemory(0x79D760, &PartSelectionScreen_NotificationMessage, true); // PartSelectionScreen::vtable - Rear Rims, CF Doors
	injector::WriteMemory(0x79BA1C, &IcePartsBrowser_NotificationMessage, true); // IcePartsBrowser::vtable - Exhaust Flame, Tire Smoke

	injector::WriteMemory(0x79D684, &IceSelectionScreen_RefreshHeader, true); // IceSelectionScreen::vtable - Part links

	// Add details pane for ICE
	injector::MakeCALL(0x560A32, IcePartsBrowser_Scroll_RefreshHeader, true); // IcePartsBrowser::Scroll (part changed)
	//injector::MakeCALL(0x560A32, IcePartsBrowser_RefreshHeader, true); // IcePartsBrowser::Scroll
	injector::MakeCALL(0x56C070, IcePartsBrowser_RefreshHeader, true); // IcePartsBrowser::IcePartsBrowser

	// Add details pane for Neon
	injector::MakeCALL(0x55CBCC, NeonPartsBrowser_RefreshHeader, true); // NeonPartsBrowser::Scroll
	injector::MakeCALL(0x5533FE, NeonPartsBrowser_RefreshHeader, true); // NeonPartsBrowser::NeonPartsBrowser

	// Add details pane for Decals
	injector::MakeCALL(0x560175, ChooseDecalScreen_RefreshHeader, true); // ChooseDecalScreen::ScrollParts
	injector::MakeCALL(0x56858B, ChooseDecalScreen_RefreshHeader, true); // ChooseDecalScreen::ChooseDecalScreen
	injector::MakeCALL(0x56BCB8, ChooseDecalScreen_RefreshHeader, true); // ChooseDecalScreen::NotificationMessage

	// Decal Initials
	if (FilterDecalsByInitials)
	{
		injector::WriteMemory(0x79D898, &ChooseDecalScreen_NotificationMessage, true); // ChooseDecalScreen::vtable
	}
	
	// Fix double message while changing colors for Decals (now done in NotificationMessage by adding PAD_BUTTON1_RELEASED message response to make it trigger for a 3rd time)
	//injector::MakeJMP(0x56BE1D, ChooseDecalScreen_NotificationMessage_DoubleMessageFixCodeCave, true); // ChooseDecalScreen::NotificationMessage

	// Add details pane for Spinners
	injector::WriteMemory(0x79D8A8, &ChooseSpinnerBrand_NotificationMessage, true); // ChooseSpinnerBrand::vtable
	injector::WriteMemory(0x79D8B0, &ChooseSpinnerBrand_RefreshHeader, true); // ChooseSpinnerBrand::vtable
	injector::MakeCALL(0x569895, ChooseSpinnerBrand_StartBrowsingRims, true); // ChooseSpinnerBrand::NotificationMessage
	injector::MakeCALL(0x569A52, ChooseSpinnerBrand_StartBrowsingRims, true); // ChooseSpinnerBrand::NotificationMessage
	injector::MakeCALL(0x5697B0, ChooseSpinnerBrand_StopBrowsingRims, true); // ChooseSpinnerBrand::NotificationMessage
	injector::MakeCALL(0x56986B, ChooseSpinnerBrand_StopBrowsingRims, true); // ChooseSpinnerBrand::NotificationMessage
	injector::MakeCALL(0x5698AF, ChooseSpinnerBrand_StopBrowsingRims, true); // ChooseSpinnerBrand::NotificationMessage

	// Fix going back to ice browser from any neon selection
	//injector::MakeCALL(0x55BE07, CustomizationScreenManager_CalcPrevScreen, true); // CustomizationScreenManager::ChangeToPrevScreen

	// refreshheader crash workaround for "empty" part
	//injector::MakeCALL(0x545662, PartSelectionScreen_GetPartName, true); // PartSelectionScreen::RefreshHeader

	// Performance Menu
	injector::MakeCALL(0x556D6C, ChoosePerfCategory_Setup, true); // ChoosePerfCategory::ChoosePerfCategory
	injector::WriteMemory(0x79CD94, &ChoosePerfCategory_Setup, true); // ChoosePerfCategory::vtable

	// Performance Packages Menu
	injector::MakeCALL(0x559EAE, ChoosePerformancePackages_Setup, true); // ChoosePerformancePackages::ChoosePerformancePackages
	injector::WriteMemory(0x79D2E4, &ChoosePerformancePackages_Setup, true); // ChoosePerformancePackages::vtable
	injector::MakeCALL(0x56214D, ChoosePerformancePackages_GetLangHashForPackageType, true); // ChoosePerformancePackages::RefreshHeader

	// Performance Parts Menu
	injector::MakeCALL(0x569E1E, BuyPerformanceParts_Setup, true); // BuyPerformanceParts::BuyPerformanceParts
	injector::WriteMemory(0x79D8CC, &BuyPerformanceParts_Setup, true); // BuyPerformanceParts::vtable
	injector::WriteMemory(0x79B62C, &BuyPerfPartWidget_Draw, true); // BuyPerfPartWidget::vtable
	injector::WriteMemory(0x79B5C4, &PartInfoWidget_Draw, true); // PartInfoWidget::vtable

	// Customize Main Menu
	injector::MakeCALL(0x556732, ChooseCustomizeCategory_Setup, true); // ChooseCustomizeCategory::ChooseCustomizeCategory
	injector::WriteMemory(0x79CD78, &ChooseCustomizeCategory_Setup, true); // ChooseCustomizeCategory::vtable

	// Paint Shop Menu
	injector::MakeCALL(0x557210, ChoosePaintShopCategory_Setup, true); // ChoosePaintShopCategory::ChoosePaintShopCategory
	injector::WriteMemory(0x79CDE4, &ChoosePaintShopCategory_Setup, true); // ChoosePaintShopCategory::vtable

	// Clean out (null) and (badptr) strings
	injector::WriteMemory<unsigned char>(0x786D58, 0x00, true);
	injector::WriteMemory<unsigned char>(0x786D4C, 0x00, true);

	// Allow user to reinstall and customize stock gauges
	injector::MakeNOP(0x564154, 2, true);
	injector::WriteMemory<unsigned char>(0x5641A8, 0xEB, true);

	// Hook RideInfo_SetPart (78 references)
	injector::MakeJMP(0x631D20, RideInfo_SetPart, true);

	// Hook RideInfo_UpdatePartsEnabled (31 references)
	injector::MakeJMP(0x61BCD0, RideInfo_UpdatePartsEnabled, true);

	// Slot type overrides from part attributes (MAINOVERRIDE_ / STOCKOVERRIDE_)
	injector::MakeCALL(0x61B991, SlotOverride_GetTypesFromSlot, true); // CarPartDatabase::NewGetCarPart

	// Hook RideInfo_SetStockParts (8 references)
	injector::MakeJMP(0x637040, RideInfo_SetStockParts, true);

	// Hook RideInfo_BuildRandomRide (custom random parts)
	injector::MakeCALL(0x639A88, RideInfo_BuildRandomRide, true); // RideInfo::SyncVisualPartsWithPhysics
	injector::MakeRangedNOP(0x6371B3, 0x6371C2, true); // RideInfo::SetRandomPart - enable hood decals and hood under

	// Prevent parts with RANDOM = 0 from being picked at random
	injector::MakeCALL(0x633493, RideInfo_GetRandomPart, true); // RideInfo::BuildRandomSkin
	injector::MakeCALL(0x6371AE, RideInfo_GetRandomPart, true); // RideInfo::SetRandomPart
	injector::MakeCALL(0x6375BB, RideInfo_GetRandomPart, true); // RideInfo::BuildRandomRide
	injector::MakeCALL(0x6377D2, GetRandomWheel, true); // RideInfo::BuildRandomRide
	injector::MakeCALL(0x633100, GetRandomVinyl, true); // RideInfo::BuildRandomSkin
	injector::MakeCALL(0x63317D, GetRandomVinyl, true); // RideInfo::BuildRandomSkin
	injector::MakeCALL(0x6331B1, GetRandomVinyl, true); // RideInfo::BuildRandomSkin
	injector::MakeCALL(0x6331ED, GetRandomVinyl, true); // RideInfo::BuildRandomSkin
	injector::MakeJMP(0x6371E0, RideInfo_SetRandomPaint, true); // RideInfo::SetRandomPaint (5 references)

	// Hook RideInfo_FillWithPreset
	injector::MakeCALL(0x4DF20F, RideInfo_FillWithPreset, true); // UIMain::UIMain
	injector::MakeCALL(0x5039E2, RideInfo_FillWithPreset, true); // SponsorCarInfo::BuildRide
	injector::MakeCALL(0x5261D1, RideInfo_FillWithPreset, true); // RaceStarter::AddCareerEventAIOpponents
	injector::MakeCALL(0x52866D, RideInfo_FillWithPreset, true); // PlayerCareerState::BuildRideForPlayer

	// Hook FindPartWithLevel and make it recursive
	injector::MakeCALL(0x637077, FindPartWithLevel, true); // RideInfo::SetStockParts
	injector::MakeCALL(0x639C5B, FindPartWithLevel, true); // RideInfo::SyncVisualPartsWithPhysics
	injector::MakeCALL(0x639CB6, FindPartWithLevel, true); // RideInfo::SyncVisualPartsWithPhysics

	// Fix engine textures in the game world
	injector::WriteMemory<int>(0x57F6BF, 0xB8, true); // TrackLoader::LoadHandler
	injector::WriteMemory<float>(0x620BC9, 1, true); // CarRenderInfo::Render

	// Make trunk contents visible in the game world
	injector::WriteMemory<float>(0x620C02, 0.7f, true); // CarRenderInfo::Render (trunk audio brightness)
	injector::WriteMemory<char>(0x630C27, 0xEB, true); // CarRenderInfo::Render

	// Render door panels in the game world even if the doors are closed
	injector::MakeNOP(0x620C32, 3, true); // CarRenderInfo::Render
	injector::WriteMemory<WORD>(0x620C32, 0x01B2, true); // mov dl, 01

	// Read our custom unlockable map
	injector::WriteMemory(0x501F18, MapCarSlotToUnlockable, true); // MapCarPartToUnlockable

	// Get Parts List (customized)
	injector::MakeJMP(0x5449C0, GetPartsList, true); // 4 references
	injector::MakeJMP(0x539960, GetIcePartsList, true); // 7 references
	injector::MakeCALL(0x560323, GetDecalsList, true); // ChooseDecalScreen::Setup

	// Camera Info Stuff
	injector::MakeCALL(0x4A55F7, FindPartCameraInfo, true); // CarOrbiter::SetLookatPart
	injector::MakeCALL(0x4A5BF7, FindPartCameraInfo, true); // GarageMainScreen::SetAutoRotateParams
	injector::MakeNOP(0x4D8524, 2, true); // GarageMainScreen::HandleTick, update static camera with every car change instead of only SUV<-->Sedan
	injector::MakeJMP(0x4D855B, GarageMainScreen_HandleTick_StaticCameraInfoCodeCave, true);
	injector::MakeJMP(0x4EAF13, GarageMainScreen_ctor_StaticCameraInfoCodeCave, true);

	// Add Powder Coat and High Heat categories to Body Paint
	injector::MakeJMP(0x55D0D0, ChoosePaintScreen_ScrollPaintTypes, true); // 3 references
	injector::MakeRangedNOP(0x563A6E, 0x563A87, true); // ChoosePaintScreen::NotificationMessage, Switch and play sound for any paint type
	// ChoosePaintScreen::StartBrowsingPaints, show arrows for these paint types
	injector::WriteMemory<BYTE>(0x55CE85, 0, true); // PAINT_ENGINE
	injector::WriteMemory<BYTE>(0x55CE88, 0, true); // PAINT_EXHAUST
	injector::WriteMemory<BYTE>(0x55CE89, 0, true); // PAINT_AUDIO
	injector::WriteMemory<BYTE>(0x55CE87, 0, true); // PAINT_BRAKE
	injector::WriteMemory<BYTE>(0x55CE8A, 0, true); // PAINT_RIM
	injector::WriteMemory<BYTE>(0x55CE8B, 0, true); // PAINT_SPINNER
		
	// Apply attributes by hooking CarRenderInfo functions
	injector::MakeCALL(0x639091, CarRenderInfo_UpdateWheelYRenderOffset, true); // CarRenderInfo::CarRenderInfo
	injector::MakeRangedNOP(0x639096, 0x639108, true); // CarRenderInfo::CarRenderInfo, brake code moved into UpdateWheelYRenderOffset
	injector::MakeCALL(0x61ACD0, CarRenderInfo_RenderNeon, true); // RenderFrontEndCarNeon
	injector::MakeCALL(0x61B26E, CarRenderInfo_RenderNeon, true); // RenderCarNeon
	//injector::MakeJMP(0x61548A, CarRenderInfoAttributesCodeCave, true); // CarRenderInfo::UpdateCarReplacementTextures
	injector::MakeJMP(0x6304C4, CarRenderInfo_Render_ShowEngineAttrCodeCave, true); // CarRenderInfo::Render, also swaps back to the body kit stance matrix

	// CarRenderInfoExtra
	hb_CarRenderInfo_ctor.fun = injector::MakeCALL(0x63A5DE, CarRenderInfo_ctor_Hook, true).get(); // Car::InitRenderInfo
	injector::MakeCALL(0x63A6BC, CarRenderInfo_ctor_Hook, true); // FrontEndRenderingCar::ReInit

	hb_CarRenderInfo_dtor.fun = injector::MakeCALL(0x638114, CarRenderInfo_dtor_Hook, true).get(); // FrontEndRenderingCar::dtor
	injector::MakeCALL(0x63A62C, CarRenderInfo_dtor_Hook, true); // Car::CloseRenderInfo
	injector::MakeCALL(0x63A672, CarRenderInfo_dtor_Hook, true); // FrontEndRenderingCar::ReInit

	// Game Type Hooks
	//injector::MakeCALL(0x61B67C, IsUG1_Hash, true); // CarPartDatabase::GetCarPartDirect
	//injector::MakeCALL(0x61B686, IsUG2_Hash, true); // CarPartDatabase::GetCarPartDirect
	//injector::MakeRangedNOP(0x61B68E, 0x61B6BA, true);
	//injector::MakeJMP(0x61B68E, CarPartDatabase_GetCarPartDirect_IsSUVUnInlineCodeCave, true); // CarPartDatabase::GetCarPartDirect

	// (un)Sync Visual Parts With Physics
	// Engine & Brakes
	injector::MakeCALL(0x5263E5, RideInfo_SyncVisualPartsWithPhysics_Hook, true); // RaceStarter::AddCareerEventAIOpponents
	injector::MakeCALL(0x5322AF, RideInfo_SyncVisualPartsWithPhysics_Hook, true); // RaceStarter::MatchAICarPerformanceToPlayer
	injector::MakeCALL(0x639CF4, RideInfo_SyncVisualPartsWithPhysics_Hook, true); // RideInfo::RebuildPhysicsInfo
	// Camber
	injector::MakeCALL(0x6270C7, CarRenderInfo_Render_RearCamberCodeCave, true); // CarRenderInfo::Render (front camber, and rear wheels on copies)
	injector::MakeCALL(0x617554, RidePhysicsInfo_GetCamberPercent, true); // CarRenderInfo::RenderFast

	// Custom cost
	injector::MakeJMP(0x514280, PlayerCareerState_GetCarPartCost, true); // PlayerCareerState::GetCarPartCost, 21 references
		
	// Custom rep
	injector::MakeCALL(0x52354B, PlayerCareerState_GetCarPartRep, true); // StarGazerGuide::GetNumberOfStars

	// StarGazer
	injector::MakeCALL(0x528477, StarGazerGuide_GetNumberOfStars, true); // PlayerCareerState::GetCurrentPlayerStarRating
	injector::MakeCALL(0x53D89A, StarGazerGuide_GetNumberOfStars, true); // sub_53D870
	injector::MakeCALL(0x55B1D0, StarGazerGuide_GetNumberOfStars, true); // StarGazerGuide::NotifyVisualRatingChange
	injector::MakeCALL(0x528477, StarGazerGuide_GetNumberOfStars, true); // StarGazerGuide::NotifyVisualRatingChange

	// Fix tire skids (WIP)
	injector::MakeCALL(0x5B4DFC, CompleatCarPhysicsInfo_BuildCarPhysicsInfo_Hook, true); // RidePhysicsInfo::RebuildPhysicsInfo

	// Rim paint: paint the front and rear rim and spinner models, and put the stock materials back on unpainted ones (UnpaintedRimsUseStockMaterials)
	injector::MakeJMP(0x627774, CarRenderInfo_Render_PaintRimsCodeCave, true); // CarRenderInfo::Render
	injector::MakeJMP(0x617940, CarRenderInfo_RenderFast_PaintRimsCodeCave, true); // CarRenderInfo::RenderFast
	injector::MakeJMP(0x62E008, CarRenderInfo_Render_UnpaintCalipersCodeCave, true); // CarRenderInfo::Render, same for calipers
	injector::MakeJMP(0x624C0A, CarRenderInfo_Render_UnpaintExhaustTipCodeCave, true); // CarRenderInfo::Render, same for exhaust tips

	// Paint stock parts with UNPAINTABLE = 0
	injector::MakeJMP(0x626FB5, CarRenderInfo_Render_PaintStockMirrorCodeCave, true); // CarRenderInfo::Render
	injector::MakeJMP(0x6308DB, CarRenderInfo_Render_PaintTrunkBoxCodeCave, true); // CarRenderInfo::Render
	injector::MakeJMP(0x61D97C, CompositeSkin_TrunkSwatchCodeCave, true); // CompositeSkin(RideInfo*)

	// 4-colour vinyls: purple drives the 4th remap colour
	injector::MakeCALL(0x61DBD7, CompositeSkin_GetVinylRemap, true); // CompositeSkin(RideInfo*), REMAP
	injector::MakeCALL(0x612159, CompositeSkin_BlendVinylColours, true); // CompositeSkin32
	injector::MakeCALL(0x612671, CompositeSkin_BlendVinylColours, true); // CompositeSkin (8-bit)
	injector::MakeCALL(0x6128AB, CompositeSkin_BlendVinylColours, true); // CompositeSkin (8-bit)

	// AnySizeSkinComposite scales (1) or refuses (-1) vinyls of other sizes than the skin
	if (AnySizeSkinComposite)
	{
		injector::MakeCALL(0x61DDE4, CompositeSkin8_AnySize, true); // CompositeSkin(RideInfo*)
		injector::MakeCALL(0x61DDF0, CompositeSkin32_AnySize, true); // CompositeSkin(RideInfo*)
	}

	// Player::ClearZone repairs the player's car (CarDamage::SetDamageToZero) and turns its visible damage off
	// when a jump or ICE camera zone (action camera) ends; skip both calls.
	// Collision::CheckForWildCollision counts on that repair and breaks the whole car (CarDamage::SetDamageToFull)
	// for its crash camera; skip that too, so only the damage from the hits stays.
	if (KeepDamageAfterActionCameras)
	{
		injector::WriteMemory<WORD>(0x5FFEDE, 0x0DEB, true); // jmp short 0x5FFEED
		injector::MakeNOP(0x5A0124, 5, true); // Collision::CheckForWildCollision
	}

	// Fix rear rims
	if (SeparateRims)
	{
		injector::MakeCALL(0x61DCE5, CompositeRim, true); // CompositeSkin
		injector::MakeCALL(0x63205D, GetTempCarSkinTextures, true); // GetUsedCarTextureInfo
		injector::WriteMemory<DWORD>(0x6336BE, 0x608, true); // LoadedWheel::LoadedWheel, Separate rear rims and fix them in game
		injector::WriteMemory(0x79CA80, &ChooseRimBrand_NotificationMessage, true); // ChooseRimBrand::NotificationMessage, add messages for "Same As" options

		injector::MakeJMP(0x61C280, RideInfo_SetCompositeNameHash, true); // RideInfo::SetCompositeNameHash, 16 references
		injector::MakeJMP(0x6274CE, CarRenderInfo_Render_RearSpinnerCodeCave, true); // CarRenderInfo::Render, draw spinners when only the rear rims have them
		
		if (AnySizeWheelComposite)
		{
			injector::MakeCALL(0x61E0B8, CompositeWheel_AnySize, true); // CompositeSpinner, spinner without a mask
			injector::MakeCALL(0x61E0D9, CompositeWheel_AnySize, true); // CompositeSpinner
		}
		
		//injector::MakeRangedNOP(0x55C263, 0x55C272, true); // CarCustomizeManager::InstallPart (disable setting rear rims from front)
		//injector::MakeRangedNOP(0x55C1A4, 0x55C1B6, true); // CarCustomizeManager::PreviewPart (disable previewing rear rims from front)
		{
			injector::MakeCALL(0x55F2AC, RideInfo_SetPart_Rims, true); // ChooseRimBrand::NotificationMessage
			injector::MakeCALL(0x55F2B9, RideInfo_SetPart_Rims, true); // ChooseRimBrand::NotificationMessage
			injector::MakeCALL(0x55F69F, RideInfo_SetPart_Rims, true); // RimsBrowser::Setup
			injector::MakeCALL(0x55F6AC, RideInfo_SetPart_Rims, true); // RimsBrowser::Setup
			injector::MakeCALL(0x55F834, RideInfo_SetPart_Rims, true); // RimsBrowser::ScrollVertical
			injector::MakeCALL(0x55F841, RideInfo_SetPart_Rims, true); // RimsBrowser::ScrollVertical
			injector::MakeCALL(0x55FAA1, RideInfo_SetPart_Rims, true); // RimsBrowser::BuildPartsIconList
			injector::MakeCALL(0x55FAAE, RideInfo_SetPart_Rims, true); // RimsBrowser::BuildPartsIconList
			injector::MakeCALL(0x55FD83, RideInfo_SetPart_Rims, true); // RimsBrowser::StopBrowsingRims
			injector::MakeCALL(0x55FD90, RideInfo_SetPart_Rims, true); // RimsBrowser::StopBrowsingRims
			injector::MakeCALL(0x55FDEA, RideInfo_SetPart_Rims, true); // RimsBrowser::StopBrowsingRims
			injector::MakeCALL(0x55FDF7, RideInfo_SetPart_Rims, true); // RimsBrowser::StopBrowsingRims
			injector::MakeCALL(0x567BCB, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567BD8, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567CA9, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567CB6, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567F42, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567F4F, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567FA3, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x567FB0, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x5681DE, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x5681EB, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x568246, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x568253, RideInfo_SetPart_Rims, true); // RimsBrowser::NotificationMessage
			injector::MakeCALL(0x55C26D, RideInfo_SetPart_Rims, true); // CarCustomizeManager::InstallPart
			injector::MakeCALL(0x55C1B1, RideInfo_SetPart_Rims, true); // CarCustomizeManager::PreviewPart
		}
	}

	if (HoodDecalsOnCustomHoods)
	{
		injector::WriteMemory<BYTE>(0x55C2B0, 0xEB, true); // CarCustomizeManager::InstallPart
	}

	if (NOSGaugeColorFromExhaustFlame)
	{
		//injector::MakeRangedNOP(0x4F6BCF, 0x4F6BDD, true); // NitrousGauge::NitrousGaug disable default color
		injector::MakeCALL(0x4F8E6C, NitrousGauge_ctor_Hook, true); // FEngHud::Update
	}
		
	// Allow custom prefixes for custom HUDs
	injector::MakeCALL(0x4F571F, ChooseLoadableTextures, true); // Tachometer::Tachometer
	injector::MakeCALL(0x4F68DF, ChooseLoadableTextures, true); // DragTachometer::DragTachometer
	injector::MakeCALL(0x578031, ChooseLoadableTextures, true); // TrackLoader::LoadHudTextures
	injector::MakeCALL(0x5647A7, HUD_Customizer_DisplayCurrentHUD, true); // HUD_Customizer::NotificationMessage
	injector::MakeCALL(0x56C2AC, GetRidePartAttributes, true); // CustomHUD_Browser::CustomHUD_Browser
	injector::MakeCALL(0x55D76C, CustomHUD_Browser_RefreshHeader, true); // sub_55D660
	injector::MakeCALL(0x56C2B3, CustomHUD_Browser_RefreshHeader, true); // CustomHUD_Browser::CustomHUD_Browser
	injector::MakeRangedNOP(0x56479A, 0x56479F, true); // Refresh custom HUD menu no matter what (even when the next/prev part has the same hud index)

	if (StreamingTrafficCarManagerFix)
	{
		// Fix random traffic car skins
		injector::MakeCALL(0x4127EE, CarLoader_Load_TrafficCar, true); // StreamingTrafficCarManager::DoSnapshot
		injector::MakeCALL(0x412B97, CarLoader_Load_TrafficCar, true); // StreamingTrafficCarManager::Update
		injector::MakeCALL(0x412DFA, CarLoader_Load_TrafficCar, true); // StreamingTrafficCarManager::StartLoadingAllUnloadedCarTypes
		// CarLoader::CompositeSkin. Calls what was there before, as shader mods also hook it to build their vinyl masks
		void* CompositeSkin_Previous = injector::MakeCALL(0x633C1C, CompositeSkin_SkipTrafficSkins, true).get();
		if (CompositeSkin_Previous) CompositeSkin_Game = (int(*)(RideInfo*))CompositeSkin_Previous;
		injector::MakeCALL(0x4200AB, Car_ChangeCarType_RandomTrafficSkin, true); // StreamingTrafficCarManager::FinishedLoadingAllRideInfos
		injector::MakeCALL(0x5FB7DB, Car_SwitchSkin_TrafficSkin, true); // Car::DoSnapshot

		// Cars of a type can have different skins, so find their StreamingTrafficCar by the type only (jz -> jmp)
		injector::WriteMemory<BYTE>(0x4200CB, 0xEB, true); // StreamingTrafficCarManager::FinishedLoadingAllRideInfos
		injector::WriteMemory<BYTE>(0x412932, 0xEB, true); // StreamingTrafficCarManager::GetStreamingTrafficCar

		// Give traffic cars another random skin every time they get teleported
		if (StreamingTrafficCarManagerFix == 2) injector::MakeCALL(0x42CA87, Car_SetArtificialColour_RandomTrafficSkin, true); // TrafficTeleporter::TeleportCar

		// Relocate StreamingTrafficCarManager to allow more traffic cars
		injector::WriteMemory(0x417A8E, &TheStreamingTrafficCarManager, true); // TrafficTeleporter::ctor
		injector::WriteMemory(0x417B7F, &TheStreamingTrafficCarManager, true); // TrafficTeleporter::DoSnapshot
		injector::WriteMemory(0x4221D4, &TheStreamingTrafficCarManager, true); // TrafficTeleporter::dtor
		injector::WriteMemory(0x42F9AF, &TheStreamingTrafficCarManager, true); // TrafficTeleporter::DoTimeStep
		injector::WriteMemory(0x4FEA5C, &TheStreamingTrafficCarManager, true); // RaceStarter::AddTrafficCars
		injector::WriteMemory(0x4FEA71, &TheStreamingTrafficCarManager, true); // RaceStarter::AddTrafficCars
		injector::WriteMemory(0x57F992, &TheStreamingTrafficCarManager, true); // TrackLoader::LoadHandler
		injector::WriteMemory(0x57F99C, &TheStreamingTrafficCarManager, true); // TrackLoader::LoadHandler
		injector::WriteMemory(0x57FA0D, &TheStreamingTrafficCarManager, true); // TrackLoader::LoadHandler
		injector::WriteMemory(0x580080, &TheStreamingTrafficCarManager, true); // BeginGameFlowLoadingFrontEnd
		injector::WriteMemory(0x5F4604, &TheStreamingTrafficCarManager, true); // Car::dtor
		injector::WriteMemory(0x77A991, &TheStreamingTrafficCarManager, true); // Static init??
		injector::WriteMemory(0x7819A1, &TheStreamingTrafficCarManager, true); // Static init??
	}
	
	// Texture caves
	if (!DisableTextureReplacement)
	{
		injector::MakeCALL(0x621079, CarRenderInfo_UpdateLightStateTextures, true); // CarRenderInfo::Render
		injector::MakeJMP(0x633FC1, CarRenderInfo_UpdateCarReplacementTextures, true); // CarRenderInfo::RethinkDamage
		injector::MakeJMP(0x633F19, CarDamage_RethinkDamage_DamageZonesCodeCave, true); // CarDamage::RethinkDamage, damage zone textures
		injector::MakeCALL(0x63873D, CarRenderInfo_UpdateCarReplacementTextures, true); // CarRenderInfo::ctor
		injector::MakeCALL(0x633608, GetUsedCarTextureInfo, true); // LoadedSkin::ctor
		injector::MakeCALL(0x636855, GetUsedCarTextureInfo, true); // CarRenderInfo::SwitchSkin
		injector::MakeCALL(0x638472, GetUsedCarTextureInfo, true); // CarRenderInfo::ctor
		injector::MakeCALL(0x6340F2, GetDoorlineHash, true); // GetTempCarSkinTextures
		injector::MakeCALL(0x6340FA, GetDoorlineMaskHash, true); // GetTempCarSkinTextures
		injector::MakeCALL(0x61DAD5, GetDoorlineHash, true); // CompositeSkin

		injector::MakeRangedNOP(0x61FF70, 0x620023, true); // Free up texture replacement slots #47-72 instead of assigning unused leftover decal stuff, CarRenderInfo::UpdateDecalTextures
		// Resize TexturesToLoadPerm and Temp (Also in LoadedSkin struct)
		injector::MakeCALL(0x63B248, CarLoader_LoadSkin, true); // CarLoader::ServiceLoading
		injector::MakeCALL(0x63B279, CarLoader_LoadSkin, true); // CarLoader::ServiceLoading
		injector::MakeCALL(0x639FBB, CarLoader_UnloadSkinTemporaries, true); // CarLoader::UnloadSkin
		injector::MakeCALL(0x639FC3, CarLoader_UnloadSkinPerms, true);
		injector::MakeCALL(0x61CB4A, CarLoader_LoadedSkinCallback, true); // CarLoader::LoadedSkinCallbackBridge
		injector::MakeCALL(0x6378AE, LoadedSkin_Create, true); // LoadedRideInfo::ctor
		
		injector::WriteMemory<int>(0x63B2BE, 0x31C + MaxPermTex * 4, true); // CarLoader::ServiceLoading (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B2E2, 0x31C + MaxPermTex * 4, true); // CarLoader::ServiceLoading (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B300, 0x31C + MaxPermTex * 4, true); // CarLoader::ServiceLoading (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63A071, 0x31C + MaxPermTex * 4, true); // CarLoader::UnloadRideInfo (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63A093, 0x31C + MaxPermTex * 4, true); // CarLoader::UnloadRideInfo (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63A0B1, 0x31C + MaxPermTex * 4, true); // CarLoader::UnloadRideInfo (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B023, 0x31C + MaxPermTex * 4, true); // CarLoader::AllocateRideInfo (LoadedSkin->NumLoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B2C8, 0x31C + MaxPermTex * 4 + 4, true); // CarLoader::ServiceLoading (LoadedSkin->LoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B2E9, 0x31C + MaxPermTex * 4 + 4, true); // CarLoader::ServiceLoading (LoadedSkin->LoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63A07B, 0x31C + MaxPermTex * 4 + 4, true); // CarLoader::UnloadRideInfo (LoadedSkin->LoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63A09A, 0x31C + MaxPermTex * 4 + 4, true); // CarLoader::UnloadRideInfo (LoadedSkin->LoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B01C, 0x31C + MaxPermTex * 4 + 4, true); // CarLoader::AllocateRideInfo (LoadedSkin->LoadedSkinLayersTemp)
		injector::WriteMemory<int>(0x63B02A, 8 + MaxPermTex * 4, true); // CarLoader::AllocateRideInfo

		// Neon texture
		hb_GetTextureInfo.fun = injector::MakeCALL(0x638858, GetNeonTextureInfo, true).get(); // CarRenderInfo::ctor
		injector::MakeRangedNOP(0x638868, 0x63886E, true); // Prevent the game from changing it back to original

		// Material-based texture replacements (used for tires)
		if (!DisableMaterialBasedReplacement)
		{
			// Setup code cave to replace textures by material
			injector::MakeJMP(0x5C5A94, eViewPlatInterface_Render_MatBasedReplacementCodeCave, true); // eViewPlatInterface::Render

			// Get CarRenderInfo
			injector::MakeRangedNOP(0x6162FD, 0x616303, true);
			injector::MakeJMP(0x6162FD, CarRenderInfo_RenderFast_GetCurrCRICodeCave, true);
			injector::MakeRangedNOP(0x620AF8, 0x620AFD, true);
			injector::MakeJMP(0x620AF8, CarRenderInfo_Render_GetCurrCRICodeCave, true);

			// RenderFast wheels
			injector::MakeCALL(0x61878C, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::RenderFast
			injector::MakeCALL(0x61918C, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::RenderFast
			injector::MakeCALL(0x619C79, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::RenderFast
			injector::MakeCALL(0x61AB20, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::RenderFast

			// Render wheels
			injector::MakeCALL(0x62871D, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::Render - FL
			injector::MakeCALL(0x62A084, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::Render - FR
			injector::MakeCALL(0x62B68D, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::Render - RR
			injector::MakeCALL(0x62D049, eViewPlatInterface_RenderWheel, true); // CarRenderInfo::Render - RL
		}
	}

	// Body kit RIDE_HEIGHT, EXTRA_PITCH, REFLECTION_OFFSET, EXTRA_REAR_TIRE_OFFSET and tire radius in the game's own Render
	injector::MakeJMP(0x62132C, CarRenderInfo_Render_BodyKitStanceCodeCave, true); // CarRenderInfo::Render
	injector::MakeJMP(0x62700E, CarRenderInfo_Render_WheelMatrixCodeCave, true); // CarRenderInfo::Render, tires and brakes
	injector::MakeRangedNOP(0x620ED2, 0x620ED9, true);
	injector::MakeJMP(0x620ED2, CarRenderInfo_Render_ReflectionOffsetCodeCave, true); // CarRenderInfo::Render
	CarRenderInfo_Render_InstallWheelDrawHooks(); // CarRenderInfo::Render, tires, spinners and brakes
	if (!DisableCamHeightAdjust) injector::MakeJMP(0x453B2D, CubicCameraMover_Update_RideHeightCodeCave, true); // CubicCameraMover::Update, the driving camera follows the body's height

	// NFSU2CustomShaders replaces the headlight shaders, so there are no projections with it. Its own headlight glow (TextureHeadlights) stays without SingularLightGlow
	bool KeepTexturedHeadlights = false;
	if (CustomShadersCompatibility)
	{
		if (SingularLightGlow > 1) SingularLightGlow = 1;
		DirectLightGlow = true;
		KeepTexturedHeadlights = injector::GetBranchDestination(0x615616, true).as_int() != 0x60D5D0;
	}

	if (!DisableLightFlareColors)
	{
		injector::MakeCALL(0x6389D6, CarRenderInfo_CreateCarLightFlares, true); // CarRenderInfo::CarRenderInfo
		if (!SingularLightGlow && !KeepTexturedHeadlights) injector::MakeCALL(0x615616, CarRenderInfo_RenderTextureHeadlights, true); // RenderCarsTexturedHeadlights
		injector::MakeCALL(0x6317DF, CarRenderInfo_UpdateCarDynamicLights, true); // RenderCars
		injector::MakeCALL(0x631979, CarRenderInfo_UpdateCarDynamicLights, true); // RenderCars
		injector::MakeCALL(0x63A5F8, CarRenderInfo_InitCarDynamicLights, true); // Car::InitRenderInfo
		injector::MakeCALL(0x63A61B, CarRenderInfo_CloseCarDynamicLights, true); // Car::CloseRenderInfo
		injector::MakeCALL(0x5BDC20, GetHeadLightColour, true); // projected headlight (road shader)
		injector::MakeCALL(0x5C2E58, eUpdateHeadlightCamera_CreateLookAtMatrix, true); // eUpdateHeadlightCamera, projected headlight moves to the working side

		injector::MakeCALL(0x61AD6C, CarRenderInfo_RenderFlaresOnCar, true); // RenderFEFlares
		injector::MakeCALL(0x61AFE1, CarRenderInfo_RenderFlaresOnCar, true); // RenderFlares
		injector::MakeCALL(0x61B1A2, CarRenderInfo_RenderFlaresOnCar, true); // RenderFlares

		hb_eRenderLightFlare.fun = injector::MakeJMP(0x6159DE, CarRenderInfo_RenderFlaresOnCar_RenderLightFlareCodeCave, true).get(); // CarRenderInfo::RenderFlaresOnCar
	}

	// Road reflections of light flares go up the road, past the cars
	if (LightFlareReflectionFix)
	{
		injector::MakeCALL(0x491824, eRenderLightFlare_RenderPolyCodeCave, true); // eRenderLightFlare
		if (DisableLightFlareColors) injector::MakeCALL(0x6159DE, CarRenderInfo_RenderFlaresOnCar_RenderLightFlareReflectionCodeCave, true); // CarRenderInfo::RenderFlaresOnCar
	}

	// A glow on the road for each headlight and brakelight
	if (SingularLightGlow)
	{
		injector::MakeNOP(0x615606, 2, true); // RenderCarsTexturedHeadlights, also for cars without their headlights on
		injector::MakeCALL(0x615616, CarRenderInfo_RenderSingularLightGlow, true); // RenderCarsTexturedHeadlights
		if (DirectLightGlow)
		{
			void* RenderCars_Previous = injector::MakeCALL(0x5CB32A, RenderCars_LightBeams, true).get(); // eDisplayFrame
			if (RenderCars_Previous) RenderCars_Game = (void(__cdecl*)(DWORD*))RenderCars_Previous;
		}

		if (SingularLightGlow >= 2)
		{
			// A projection for each headlight on the road and the world
			injector::MakeCALL(0x5C2E58, eUpdateHeadlightCamera_CreateLookAtMatrix_SingularLightGlow, true); // eUpdateHeadlightCamera
			injector::MakeNOP(0x5CF7C3, 6, true);
			injector::MakeCALL(0x5CF7C3, eFlushTextureBucketList_DrawIndexedPrimitiveCodeCave, true); // eFlushTextureBucketList
			injector::MakeNOP(0x5CF866, 6, true);
			injector::MakeCALL(0x5CF866, eFlushTextureBucketList_DrawPrimitiveUPCodeCave, true); // eFlushTextureBucketList

			// Player 1's brakelights and reverse lights in the same shader
			if (SingularLightGlow >= 3) injector::MakeJMP(0x5D6B81, GrandSceneryCullInfo_StuffScenery_RearLightsCodeCave, true); // GrandSceneryCullInfo::StuffScenery
		}
	}

	if (!DisableExhaustFlameAndTireSmoke)
	{
		// Read tire smoke emitters from CarRenderInfo instead of TerrainEffectEmitters
		injector::MakeJMP(0x615D0E, CarRenderInfo_TriggerEffect_TireSmokeCodeCave, true); // CarRenderInfo::TriggerEffect
		injector::MakeCALL(0x61FB92, CarRenderInfo_TriggerEffect, true); // Car::TriggerEffect
		injector::MakeCALL(0x61FC09, CarRenderInfo_TriggerEffect, true); // GarageMainScreen::TriggerEffect

		// FE Preview stuff
		injector::MakeCALL(0x4C1956, GarageMainScreen_TriggerCarEffect, true); // FETriggerCarEffect
	}

	// Fix Cabin Neon
	if (CabinNeonFix)
	{
		injector::MakeJMP(0x6227C8, CarRenderInfo_Render_CabinNeonFixCodeCave1, true); // CarRenderInfo::Render
		injector::MakeJMP(0x622BD9, CarRenderInfo_Render_CabinNeonFixCodeCave2, true); // CarRenderInfo::Render
	}

	// Fix Carbon Fiber Doors
	if (CFDoorsFix)
	{
		injector::MakeJMP(0x634BDB, CarRenderInfo_UpdateCarParts_CFDoorsFixCodeCave, true); // CarRenderInfo::UpdateCarParts
		injector::WriteMemory(0x6231FD, 0x3C0, true); // CarRenderInfo::Render, read CarbonFiberDoor instead of CarbonFiberWidebody
	}

	// Carbon fibre links: fender/quarter follow the carbon body kit, CARBONFIBRE_<SOURCE> part attributes
	injector::MakeJMP(0x634E63, CarRenderInfo_UpdateCarParts_CarbonCodeCave, true); // CarRenderInfo::UpdateCarParts

	// Player and AI racer cars of a traffic car type
	if (PlayerTrafficCarFix)
	{
		injector::MakeJMP(0x57F6A2, TrackLoader_LoadHandler_PlayerTrafficCarFixCodeCave, true); // TrackLoader::LoadHandler
		injector::MakeJMP(0x412C7C, StreamingTrafficCarManager_SetInitialDesiredCarTypes_PlayerTrafficCarFixCodeCave, true); // StreamingTrafficCarManager::SetInitialDesiredCarTypes
		injector::MakeJMP(0x4201A2, StreamingTrafficCarManager_UnloadEverything_PlayerTrafficCarFixCodeCave, true); // StreamingTrafficCarManager::UnloadEverything
	}

	// Fix WorldChallenges Crash
	if (WorldCrashFixes)
	{
		injector::WriteMemory<BYTE>(0x500E2F, 0x7F, true); // AddUnlockedZone (ShopDataDesc)
		injector::WriteMemory<BYTE>(0x500E6F, 0x7F, true); // AddUnlockedZone (CareerEventData)
		injector::WriteMemory<BYTE>(0x500EB0, 0x7F, true); // AddUnlockedZone
		injector::WriteMemory<BYTE>(0x500F0B, 0x7F, true); // GetNextUnlockedTriggerZone
		injector::WriteMemory<BYTE>(0x500F1F, 0x7F, true); // GetNextUnlockedTriggerZone
		injector::WriteMemory<int>(0x500F38, 0x7F, true); // Reset
		injector::WriteMemory<BYTE>(0x53345B, 0x7F, true); // PlayerCareerState::RecalcUnlockedZones
		injector::WriteMemory<BYTE>(0x5334BB, 0x7F, true); // PlayerCareerState::RecalcUnlockedZones
		injector::WriteMemory<BYTE>(0x53352A, 0x7F, true); // PlayerCareerState::RecalcUnlockedZones
		injector::WriteMemory<BYTE>(0x53355B, 0x7F, true); // PlayerCareerState::RecalcUnlockedZones
		injector::WriteMemory<BYTE>(0x53362B, 0x7F, true); // PlayerCareerState::RecalcUnlockedZones
	}

	// CarRenderInfo::Render game
	injector::MakeJMP(0x6253ED, CarRenderInfo_Render_LinkLicensePlateToTrunkCodeCave, true); // LinkLicensePlateToTrunk
	injector::MakeCALL(0x635021, CarRenderInfo_UpdateCarParts_GetBaseMarkerCodeCave, true); // LinkSpoiler, CarRenderInfo::UpdateCarParts
	injector::MakeCALL(0x635033, CarRenderInfo_UpdateCarParts_GetBaseMarkerCodeCave, true); // LinkRoofScoopToRoof, CarRenderInfo::UpdateCarParts
	injector::MakeRangedNOP(0x6359AC, 0x6359B2, true);
	injector::MakeJMP(0x6359AC, CarRenderInfo_UpdateCarParts_GetCabinNeonModelCodeCave, true); // LinkCabinNeonToRoof, CarRenderInfo::UpdateCarParts
	injector::MakeCALL(0x62331B, ShowTrunkUnderInFE, true); // ShowTrunkUnderInFE
	injector::MakeCALL(0x623479, LinkRearWindowDecalToTrunk, true); // LinkRearWindowDecalToTrunk
	//injector::MakeCALL(0x615817, RemoveCentreBrakeWithCustomSpoiler, true); // RemoveCentreBrakeWithCustomSpoiler
	injector::MakeJMP(0x615817, CarRenderInfo_RenderFlaresOnCar_RemoveCentreBrakeWithCustomSpoilerCodeCave, true); // RemoveCentreBrakeWithCustomSpoiler
	injector::MakeJMP(0x6211EC, CarRenderInfo_Render_ForceLODACodeCave, true); // ForceLODA (CarRenderInfo::Render)
	injector::MakeJMP(0x616795, CarRenderInfo_RenderFast_ForceLODACodeCave, true); // ForceLODA (CarRenderInfo::RenderFast)
	injector::MakeJMP(0x617511, CarRenderInfo_RenderFast_MarkerPartsCodeCave, true); // exhaust tips and license plates on markers (CarRenderInfo::RenderFast)
	//injector::MakeCALL(0x623155, HasSunroof, true);
	injector::MakeJMP(0x60C854, HasSunroofCodeCave, true); // HasSunroof
	injector::MakeJMP(0x623458, CarRenderInfo_Render_AnimLocationForExtraAttachmentCodeCave, true);
	injector::MakeJMP(0x6234AE, CarRenderInfo_Render_PartAnimLocationCodeCave, true); // the part's ANIM_LOCATION after every slot rule
	injector::MakeJMP(0x62355A, CarRenderInfo_Render_PartAnimPieceCodeCave, true); // and its own animation piece
	injector::MakeJMP(0x623197, CarRenderInfo_Render_CarbonMaterialCodeCave, true); // carbon material for CARBONFIBRE_<SOURCE> / fender / quarter

	// CarRenderInfo::Render rewrite
	if (CarRenderInfoRenderRewrite)
	{
		injector::MakeCALL(0x631229, CarRenderInfo_Render, true);     // RenderFrontEndCars
		injector::MakeCALL(0x63169E, CarRenderInfo_Render, true);     // RenderCarReflections
		injector::MakeCALL(0x631881, CarRenderInfo_Render, true);     // RenderCars
		injector::MakeCALL(0x6318E5, CarRenderInfo_RenderFast, true); // RenderCars

		// Rotating brake discs: hides rotor or caliper strips while a brake pass is drawn (the same cave as the material-based replacement)
		injector::MakeJMP(0x5C5A94, eViewPlatInterface_Render_MatBasedReplacementCodeCave, true); // eViewPlatInterface::Render

		if (DisableTrafficCarReflections)
		{
			// eFlushTextureBucketList. Goes on to what was there before, as shader mods also hook it, with a call or a jump
			void* SetLightMaterial_Previous = injector::ReadMemory<BYTE>(0x5CF54E, true) == 0xE9
				? injector::MakeJMP(0x5CF54E, eFlushTextureBucketList_TrafficCarReflectionJumpCodeCave, true).get()
				: injector::MakeCALL(0x5CF54E, eFlushTextureBucketList_TrafficCarReflectionCodeCave, true).get();
			if (SetLightMaterial_Previous) eFlushTextureBucketList_SetLightMaterial = (DWORD)SetLightMaterial_Previous;
		}
	}
	
	// Fix the crash when the loaded cars don't fit in the car memory pool
	if (CarMemoryPoolFix)
	{
		injector::MakeJMP(0x63A1EF, CarLoader_RemoveSomethingFromCarMemoryPool_FrontEndCodeCave, true); // CarLoader::RemoveSomethingFromCarMemoryPool
		injector::MakeCALL(0x63A23B, CarLoader_BreakIfRideInfoPoolIsFull, true); // CarLoader::RemoveSomethingFromCarMemoryPool
	}

	// Fix the freeze in replays after going back to a snapshot
	if (ReplayFreezeFix)
	{
		injector::MakeCALL(0x5E84D2, TrackStreamer_DoSnapshot_ReloadSections, true); // TrackStreamer::DoSnapshot
	}

	// Expand Memory Pools (ty Berkay and Aero_)
	if (ExpandMemoryPools)
	{
		// FEngMemoryPoolSize (InitFEngMemoryPool)
		injector::WriteMemory<int>(0x7F917C, 800000, true);

		// CarLoaderPoolSizesD
		injector::WriteMemory<int>(0x7FA9C8, 22000, true);
		injector::WriteMemory<int>(0x7FA9CC, 18000, true);
		injector::WriteMemory<int>(0x7FA9D0, 32000, true);

		// CarLoaderPoolSizesR
		injector::WriteMemory<int>(0x7FA9D4, 22000, true);
		injector::WriteMemory<int>(0x7FA9D8, 18000, true);
		injector::WriteMemory<int>(0x7FA9DC, 32000, true);

		// TrackStreamingPoolSizes
		injector::WriteMemory<int>(0x79DC54, 120000, true);
		injector::WriteMemory<int>(0x79DC58, 86000, true);
		injector::WriteMemory<int>(0x79DC5C, 72000, true);

		// Fixes disappearing objects (ePolySlotPool)
		injector::WriteMemory<uint32_t>(0x48CD62, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x48CD6C, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x48CD91, 0xFA000, true);
		injector::WriteMemory<uint32_t>(0x48CDA2, 0xFA000, true);
	}

	// Force Stock Parts for Add-On Cars to fix Missing Parts on Opponents' Cars
	if (AddOnOpponentsPartsFix)
	{
		injector::MakeRangedNOP(0x63764E, 0x637654, true); // RideInfo::BuildRandomRide
		injector::MakeJMP(0x63764E, RideInfo_BuildRandomRideCodeCave, true);
	}

	// Clone objects in FNG where required
	if (EnableFNGFixes)
	{
		injector::MakeCALL(0x5557D4, CloneObjectstoShowMoreItemsInMenu, true); // FEPackageReader::Load
	}

	// Use specific engage message regardless from the stage, if exists
	// Example: "ENGAGE_STAGE_0_SPRINT_0"
	if (RaceEngageDialogFix)
	{
		injector::MakeCALL(0x4B551B, CareerEventData_GetEngageDialogBody, true); // RaceEngageDialog::Setup
	}

	// Unhardcode Random Names
	if (RandomNameHook)
	{
		injector::MakeCALL(0x499170, GetRandomCharacterNames, true); // EventEngageDialog::FillFromWithRandomName
		injector::MakeCALL(0x53EED8, GetRandomCharacterNames, true); // RaceStarter::AddAIOpponentCars
		injector::MakeCALL(0x53F043, GetRandomCharacterNames, true); // RaceStarter::AddRandomEncounterCars
		injector::MakeCALL(0x56DA3B, GetRandomCharacterNames, true); // DriftManager::BuildLeaderBoard
	}

	if (ExtendFeCarLimits)
	{
		InitFeCarLimits();
	}

	InitPresetCars();

	// Per-part unlock conditions (UNLOCK_TYPE, UNLOCK_EVENT, UNLOCK_AT attributes)
	injector::MakeJMP(0x52A010, UnlockSystem_IsCarPartUnlocked_Hook, true); // UnlockSystem::IsCarPartUnlocked
	injector::MakeCALL(0x530869, ChoosePaintScreen_IsPaintAvailable_Hook, true); // ChoosePaintScreen::IsPaintMenuLocked
	injector::MakeCALL(0x5493A7, HUD_Customizer_IsColorAvailable_Hook, true); // HUD_Customizer::BuildColorLists

	InitEngineSFXGuard();
	InitAIEngineBank();
	InitNetCarData();
	InitPartAnimations();
	
	if (BigFileVFSHandlePoolSize > 127) BigFileVFSHandlePoolSize = 64;
	injector::WriteMemory<BYTE>(0x486531, BigFileVFSHandlePoolSize, true);
	injector::WriteMemory<BYTE>(0x486541, BigFileVFSHandlePoolSize, true);
	InitBigFileVFS();
	InitSoundHeap();

	if (CarSoundTunerEnabled)
	{
		injector::MakeCALL(0x57EDA3, InitCarSoundTuner, true); // InitializeEverything
		CheckAndConvertLegacyData();

		if (ExportCarSoundData)
		{
			Settings["Sound"]["ExportCarSoundData"] = std::to_string(0); // Disable after export
			NFSU2UnlimiterSettingsINIFile.write(Settings, true);
		}

		if (ForceUpgradeFromLegacyCST)
		{
			Settings["Sound"]["UpgradeFromLegacyCST"] = std::to_string(0); // Disable after upgrade
			NFSU2UnlimiterSettingsINIFile.write(Settings, true);
		}

		if (UseLegacyCSTData)
		{
			Settings["Sound"]["UseLegacyCSTData"] = std::to_string(1); // Enable legacy CST data from ini
			Settings["Sound"]["SkipLegacyCSTCheck"] = std::to_string(1); // Enable skip legacy CST check
			NFSU2UnlimiterSettingsINIFile.write(Settings, true);

			DisableLegacyCarSoundTuner(); // Also disable Legacy CST to avoid collisions
		}
	}

	if (ExportCameraInfoIni)
	{
		Settings["Debug"]["ExportCameraInfo"] = std::to_string(0); // Disable after export
		NFSU2UnlimiterSettingsINIFile.write(Settings, true);
		ExportCameraInfo();
	}

	if (!DisableExtraPositionMarkers) ExtraPositionMarkers_Init();
	return 0;
}
