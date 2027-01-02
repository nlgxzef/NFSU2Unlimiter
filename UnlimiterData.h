#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"
#include "Helpers.h"
#include "includes\ini.h"

void LoadCarConfigs()
{
	CarConfig ACarConfig;
	std::vector<CarConfig> CarConfigs_temp;

	auto GeneralINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_General.ini";
	mINI::INIFile GeneralINIFile(GeneralINIPath.string());
	mINI::INIStructure GeneralINI;
	GeneralINIFile.read(GeneralINI);

	char CarININame[MAX_PATH];

	// Read default car config first
	DefaultCarConfig.CarTypeInfo = (DWORD*)((*(DWORD*)_CarTypeInfoArray) + ReplacementCar * SingleCarTypeInfoBlockSize);

	// Main
	DefaultCarConfig.Main.ForceLODA = mINI_ReadInteger(GeneralINI, "Main", "ForceLODA", 0) != 0;
	DefaultCarConfig.Main.InitiallyUnlocked = mINI_ReadInteger(GeneralINI, "Main", "InitiallyUnlocked", -1);
	DefaultCarConfig.Main.GameType = mINI_ReadInteger(GeneralINI, "Main", "GameType", GetDefaultGameType(ReplacementCar));
	DefaultCarConfig.Main.InductionType = mINI_ReadInteger(GeneralINI, "Main", "InductionType", 0);
	DefaultCarConfig.Main.ScaleBrakesWithRims = mINI_ReadInteger(GeneralINI, "Main", "ScaleBrakesWithRims", 1);
	DefaultCarConfig.Main.SyncVisualPartsWithPhysics = mINI_ReadInteger(GeneralINI, "Main", "SyncVisualPartsWithPhysics", 1);
	DefaultCarConfig.Main.SyncBrakesWithPhysics = mINI_ReadInteger(GeneralINI, "Main", "SyncBrakesWithPhysics", DefaultCarConfig.Main.SyncVisualPartsWithPhysics) != 0;
	DefaultCarConfig.Main.MirrorBrakes = mINI_ReadInteger(GeneralINI, "Main", "MirrorBrakes", 1) != 0;
	DefaultCarConfig.Main.AlwaysShowHoodUnder = mINI_ReadInteger(GeneralINI, "Main", "AlwaysShowHoodUnder", 0) != 0;
	DefaultCarConfig.Main.AlwaysShowTrunkUnder = mINI_ReadInteger(GeneralINI, "Main", "AlwaysShowTrunkUnder", 0) != 0;
	DefaultCarConfig.Main.AlwaysShowDoorPanels = mINI_ReadInteger(GeneralINI, "Main", "AlwaysShowDoorPanels", 0) != 0;
	DefaultCarConfig.Main.AlwaysShowDoorSills = mINI_ReadInteger(GeneralINI, "Main", "AlwaysShowDoorSills", 0) != 0;
	DefaultCarConfig.Main.CanBeDrivenByAI = mINI_ReadInteger(GeneralINI, "Main", "CanBeDrivenByAI", 1) != 0;

	// CarRenderInfo
	DefaultCarConfig.RenderInfo.LinkLicensePlateToTrunk = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "LinkLicensePlateToTrunk", GetDefaultLinkLicensePlateToTrunk(ReplacementCar)) != 0;
	DefaultCarConfig.RenderInfo.ShowTrunkUnderInFE = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "ShowTrunkUnderInFE", GetDefaultShowTrunkUnderInFE(ReplacementCar)) != 0;
	DefaultCarConfig.RenderInfo.LinkRearWindowDecalToTrunk = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "LinkRearWindowDecalToTrunk", DefaultCarConfig.RenderInfo.ShowTrunkUnderInFE) != 0;
	DefaultCarConfig.RenderInfo.RemoveCentreBrakeWithCustomSpoiler = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "RemoveCentreBrakeWithCustomSpoiler", GetDefaultRemoveCentreBrakeWithCustomSpoiler(ReplacementCar)) != 0;
	DefaultCarConfig.RenderInfo.HasSunroof = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "HasSunroof", GetDefaultHasSunroof(ReplacementCar)) != 0;
	DefaultCarConfig.RenderInfo.LinkSpoiler = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "LinkSpoiler", 0);
	DefaultCarConfig.RenderInfo.RotatingBrakeDiscs = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "RotatingBrakeDiscs", 1) != 0;
	DefaultCarConfig.RenderInfo.DamageZoneTextures = mINI_ReadInteger(GeneralINI, "CarRenderInfo", "DamageZoneTextures", 0) != 0;

	// PartLink
	DefaultCarConfig.PartLinking.Enabled = mINI_ReadInteger(GeneralINI, "PartLink", "Enabled", 0) != 0;

	// Physics
	DefaultCarConfig.Physics.CamberStock = mINI_ReadFloat(GeneralINI, "Physics", "CamberStock", 0.0f);
	DefaultCarConfig.Physics.CamberKit = mINI_ReadFloat(GeneralINI, "Physics", "CamberKit", 0.5f);
	DefaultCarConfig.Physics.CamberCoilOver = mINI_ReadFloat(GeneralINI, "Physics", "CamberCoilOver", 0.5f);

	// Stats
	DefaultCarConfig.Stats.TimingKludgeFactor060 = mINI_ReadFloat(GeneralINI, "Stats", "TimingKludgeFactor060");
	DefaultCarConfig.Stats.TimingKludgeFactor0100 = mINI_ReadFloat(GeneralINI, "Stats", "TimingKludgeFactor0100");

	// StarGazer
	DefaultCarConfig.StarGazer.Enabled = mINI_ReadInteger(GeneralINI, "StarGazer", "Enabled", 1);
	DefaultCarConfig.StarGazer.StartingRep = mINI_ReadInteger(GeneralINI, "StarGazer", "StartingRep", 0);

	// Textures
	DefaultCarConfig.Textures.HeadlightOn = mINI_ReadInteger(GeneralINI, "Textures", "HeadlightOn", 0) != 0;
	DefaultCarConfig.Textures.BrakelightOn = mINI_ReadInteger(GeneralINI, "Textures", "BrakelightOn", 0) != 0;
	DefaultCarConfig.Textures.CentreBrakelightOn = mINI_ReadInteger(GeneralINI, "Textures", "CentreBrakelightOn", 0) != 0;
	DefaultCarConfig.Textures.ReverseOn = mINI_ReadInteger(GeneralINI, "Textures", "ReverseOn", 0) != 0;
	DefaultCarConfig.Textures.DamageLights = mINI_ReadInteger(GeneralINI, "Textures", "DamageLights", 0) != 0;
	DefaultCarConfig.Textures.CentreBrake = mINI_ReadInteger(GeneralINI, "Textures", "CentreBrake", 0) != 0;
	DefaultCarConfig.Textures.Reverse = mINI_ReadInteger(GeneralINI, "Textures", "Reverse", 0) != 0;
	DefaultCarConfig.Textures.BrakelightOnfInGame = mINI_ReadInteger(GeneralINI, "Textures", "BrakelightOnfInGame", 0) != 0;
	DefaultCarConfig.Textures.TireInnerMask = mINI_ReadInteger(GeneralINI, "Textures", "TireInnerMask", 0) != 0;

	// Category
	DefaultCarConfig.Category.BodyShop = mINI_ReadInteger(GeneralINI, "Category", "BodyShop", 1) != 0;
	DefaultCarConfig.Category.Performance = mINI_ReadInteger(GeneralINI, "Category", "Performance", 1) != 0;
	DefaultCarConfig.Category.Paint = mINI_ReadInteger(GeneralINI, "Category", "Paint", 1) != 0;
	DefaultCarConfig.Category.Specialties = mINI_ReadInteger(GeneralINI, "Category", "Specialties", 1) != 0;

	// BodyShop
	DefaultCarConfig.BodyShop.FrontBumper = mINI_ReadInteger(GeneralINI, "BodyShop", "FrontBumper", 1) != 0;
	DefaultCarConfig.BodyShop.RearBumper = mINI_ReadInteger(GeneralINI, "BodyShop", "RearBumper", 1) != 0;
	DefaultCarConfig.BodyShop.Skirt = mINI_ReadInteger(GeneralINI, "BodyShop", "Skirt", 1) != 0;
	DefaultCarConfig.BodyShop.Fender = mINI_ReadInteger(GeneralINI, "BodyShop", "Fender", 0) != 0;
	DefaultCarConfig.BodyShop.Quarter = mINI_ReadInteger(GeneralINI, "BodyShop", "Quarter", 0) != 0;
	DefaultCarConfig.BodyShop.Spoiler = mINI_ReadInteger(GeneralINI, "BodyShop", "Spoiler", 1) != 0;
	DefaultCarConfig.BodyShop.Hood = mINI_ReadInteger(GeneralINI, "BodyShop", "Hood", 1) != 0;
	DefaultCarConfig.BodyShop.Engine = mINI_ReadInteger(GeneralINI, "BodyShop", "Engine", 1) != 0;
	DefaultCarConfig.BodyShop.Trunk = mINI_ReadInteger(GeneralINI, "BodyShop", "Trunk", 0) != 0;
	DefaultCarConfig.BodyShop.RoofScoops = mINI_ReadInteger(GeneralINI, "BodyShop", "RoofScoops", 1) != 0;
	DefaultCarConfig.BodyShop.Interior = mINI_ReadInteger(GeneralINI, "BodyShop", "Interior", 0) != 0;
	DefaultCarConfig.BodyShop.Roof = mINI_ReadInteger(GeneralINI, "BodyShop", "Roof", 0) != 0;
	DefaultCarConfig.BodyShop.Tires = mINI_ReadInteger(GeneralINI, "BodyShop", "Tires", 0) != 0;
	DefaultCarConfig.BodyShop.Brakes = mINI_ReadInteger(GeneralINI, "BodyShop", "Brakes", 1) != 0;
	DefaultCarConfig.BodyShop.Headlights = mINI_ReadInteger(GeneralINI, "BodyShop", "Headlights", 1) != 0;
	DefaultCarConfig.BodyShop.Taillights = mINI_ReadInteger(GeneralINI, "BodyShop", "Taillights", 1) != 0;
	DefaultCarConfig.BodyShop.Mirrors = mINI_ReadInteger(GeneralINI, "BodyShop", "Mirrors", 1) != 0;
	DefaultCarConfig.BodyShop.Exhaust = mINI_ReadInteger(GeneralINI, "BodyShop", "Exhaust", 1) != 0;
	DefaultCarConfig.BodyShop.Rims = mINI_ReadInteger(GeneralINI, "BodyShop", "Rims", 1) != 0;
	DefaultCarConfig.BodyShop.RimsCustom = mINI_ReadInteger(GeneralINI, "BodyShop", "RimsCustom", 0) != 0;
	DefaultCarConfig.BodyShop.CarbonFiber = mINI_ReadInteger(GeneralINI, "BodyShop", "CarbonFiber", 1) != 0;
	DefaultCarConfig.BodyShop.WideBodyKits = mINI_ReadInteger(GeneralINI, "BodyShop", "WideBodyKits", 1) != 0;
	DefaultCarConfig.BodyShop.Attachments = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachments", 0) % 12;
	DefaultCarConfig.BodyShop.Attachment0 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment0", DefaultCarConfig.BodyShop.Attachments > 0) != 0;
	DefaultCarConfig.BodyShop.Attachment1 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment1", DefaultCarConfig.BodyShop.Attachments > 1) != 0;
	DefaultCarConfig.BodyShop.Attachment2 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment2", DefaultCarConfig.BodyShop.Attachments > 2) != 0;
	DefaultCarConfig.BodyShop.Attachment3 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment3", DefaultCarConfig.BodyShop.Attachments > 3) != 0;
	DefaultCarConfig.BodyShop.Attachment4 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment4", DefaultCarConfig.BodyShop.Attachments > 4) != 0;
	DefaultCarConfig.BodyShop.Attachment5 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment5", DefaultCarConfig.BodyShop.Attachments > 5) != 0;
	DefaultCarConfig.BodyShop.Attachment6 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment6", DefaultCarConfig.BodyShop.Attachments > 6) != 0;
	DefaultCarConfig.BodyShop.Attachment7 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment7", DefaultCarConfig.BodyShop.Attachments > 7) != 0;
	DefaultCarConfig.BodyShop.Attachment8 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment8", DefaultCarConfig.BodyShop.Attachments > 8) != 0;
	DefaultCarConfig.BodyShop.Attachment9 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment9", DefaultCarConfig.BodyShop.Attachments > 9) != 0;
	DefaultCarConfig.BodyShop.Attachment10 = mINI_ReadInteger(GeneralINI, "BodyShop", "Attachment10", DefaultCarConfig.BodyShop.Attachments > 10) != 0;

	// Performance
	DefaultCarConfig.Performance.Engine = mINI_ReadInteger(GeneralINI, "Performance", "Engine", 1) != 0;
	DefaultCarConfig.Performance.ECU = mINI_ReadInteger(GeneralINI, "Performance", "ECU", 1) != 0;
	DefaultCarConfig.Performance.Transmission = mINI_ReadInteger(GeneralINI, "Performance", "Transmission", 1) != 0;
	DefaultCarConfig.Performance.Chassis = mINI_ReadInteger(GeneralINI, "Performance", "Chassis", 1) != 0;
	DefaultCarConfig.Performance.Nitrous = mINI_ReadInteger(GeneralINI, "Performance", "Nitrous", 1) != 0;
	DefaultCarConfig.Performance.Tires = mINI_ReadInteger(GeneralINI, "Performance", "Tires", 1) != 0;
	DefaultCarConfig.Performance.Brakes = mINI_ReadInteger(GeneralINI, "Performance", "Brakes", 1) != 0;
	DefaultCarConfig.Performance.WeightReduction = mINI_ReadInteger(GeneralINI, "Performance", "WeightReduction", 1) != 0;
	DefaultCarConfig.Performance.Induction = mINI_ReadInteger(GeneralINI, "Performance", "Induction", 1) != 0;
	DefaultCarConfig.Performance.Aerodynamics = mINI_ReadInteger(GeneralINI, "Performance", "Aerodynamics", 0) != 0;
	DefaultCarConfig.Performance.TestDyno = mINI_ReadInteger(GeneralINI, "Performance", "TestDyno", 1) != 0;

	// Paint
	DefaultCarConfig.Paint.Paint = mINI_ReadInteger(GeneralINI, "Paint", "Paint", 1) != 0;
	DefaultCarConfig.Paint.PaintCustom = mINI_ReadInteger(GeneralINI, "Paint", "PaintCustom", 0) != 0;
	DefaultCarConfig.Paint.BasePaint = mINI_ReadInteger(GeneralINI, "Paint", "BasePaint", 1) != 0;
	DefaultCarConfig.Paint.SpoilerPaint = mINI_ReadInteger(GeneralINI, "Paint", "SpoilerPaint", 1) != 0;
	DefaultCarConfig.Paint.RoofScoopPaint = mINI_ReadInteger(GeneralINI, "Paint", "RoofScoopPaint", 1) != 0;
	DefaultCarConfig.Paint.MirrorPaint = mINI_ReadInteger(GeneralINI, "Paint", "MirrorPaint", 1) != 0;
	DefaultCarConfig.Paint.RimPaint = mINI_ReadInteger(GeneralINI, "Paint", "RimPaint", 1) != 0;
	DefaultCarConfig.Paint.SpinnerPaint = mINI_ReadInteger(GeneralINI, "Paint", "SpinnerPaint", 1) != 0;
	DefaultCarConfig.Paint.BrakePaint = mINI_ReadInteger(GeneralINI, "Paint", "BrakePaint", 1) != 0;
	DefaultCarConfig.Paint.EnginePaint = mINI_ReadInteger(GeneralINI, "Paint", "EnginePaint", 1) != 0;
	DefaultCarConfig.Paint.TrunkPaint = mINI_ReadInteger(GeneralINI, "Paint", "TrunkPaint", 1) != 0;
	DefaultCarConfig.Paint.ExhaustPaint = mINI_ReadInteger(GeneralINI, "Paint", "ExhaustPaint", 1) != 0;
	DefaultCarConfig.Paint.Vinyls = mINI_ReadInteger(GeneralINI, "Paint", "Vinyls", 1) != 0;
	DefaultCarConfig.Paint.VinylsCustom = mINI_ReadInteger(GeneralINI, "Paint", "VinylsCustom", 0) != 0;
	DefaultCarConfig.Paint.VinylLayers = mINI_ReadInteger(GeneralINI, "Paint", "VinylLayers", 4) % 5;
	DefaultCarConfig.Paint.Decals = mINI_ReadInteger(GeneralINI, "Paint", "Decals", 1) != 0;
	DefaultCarConfig.Paint.DecalsWindshield = mINI_ReadInteger(GeneralINI, "Paint", "DecalsWindshield", 1) != 0;
	DefaultCarConfig.Paint.DecalsRearWindow = mINI_ReadInteger(GeneralINI, "Paint", "DecalsRearWindow", 1) != 0;
	DefaultCarConfig.Paint.DecalsHood = mINI_ReadInteger(GeneralINI, "Paint", "DecalsHood", 1) != 0;
	DefaultCarConfig.Paint.DecalsLeftDoor = mINI_ReadInteger(GeneralINI, "Paint", "DecalsLeftDoor", 1) != 0;
	DefaultCarConfig.Paint.DecalsRightDoor = mINI_ReadInteger(GeneralINI, "Paint", "DecalsRightDoor", 1) != 0;
	DefaultCarConfig.Paint.DecalsLeftQuarter = mINI_ReadInteger(GeneralINI, "Paint", "DecalsLeftQuarter", 1) != 0;
	DefaultCarConfig.Paint.DecalsRightQuarter = mINI_ReadInteger(GeneralINI, "Paint", "DecalsRightQuarter", 1) != 0;

	// Specialties
	DefaultCarConfig.Specialties.CustomGauges = mINI_ReadInteger(GeneralINI, "Specialties", "CustomGauges", 1) != 0;
	DefaultCarConfig.Specialties.Neon = mINI_ReadInteger(GeneralINI, "Specialties", "Neon", 1) != 0;
	DefaultCarConfig.Specialties.UnderglowNeon = mINI_ReadInteger(GeneralINI, "Specialties", "UnderglowNeon", 1) != 0;
	DefaultCarConfig.Specialties.EngineNeon = mINI_ReadInteger(GeneralINI, "Specialties", "EngineNeon", 1) != 0;
	DefaultCarConfig.Specialties.CabinNeon = mINI_ReadInteger(GeneralINI, "Specialties", "CabinNeon", 1) != 0;
	DefaultCarConfig.Specialties.TrunkNeon = mINI_ReadInteger(GeneralINI, "Specialties", "TrunkNeon", 1) != 0;
	DefaultCarConfig.Specialties.WindowTint = mINI_ReadInteger(GeneralINI, "Specialties", "WindowTint", 1) != 0;
	DefaultCarConfig.Specialties.HeadlightColor = mINI_ReadInteger(GeneralINI, "Specialties", "HeadlightColor", 1) != 0;
	DefaultCarConfig.Specialties.NosPurge = mINI_ReadInteger(GeneralINI, "Specialties", "NosPurge", 1) != 0;
	DefaultCarConfig.Specialties.ExhaustFlame = mINI_ReadInteger(GeneralINI, "Specialties", "ExhaustFlame", 1) != 0;
	DefaultCarConfig.Specialties.TireSmoke = mINI_ReadInteger(GeneralINI, "Specialties", "TireSmoke", 1) != 0;
	DefaultCarConfig.Specialties.Hydrualics = mINI_ReadInteger(GeneralINI, "Specialties", "Hydraulics", mINI_ReadInteger(GeneralINI, "Specialties", "Hydrualics", 1)) != 0;
	DefaultCarConfig.Specialties.TrunkAudio = mINI_ReadInteger(GeneralINI, "Specialties", "TrunkAudio", 1) != 0;
	DefaultCarConfig.Specialties.Spinners = mINI_ReadInteger(GeneralINI, "Specialties", "Spinners", 1) != 0;
	DefaultCarConfig.Specialties.SplitHoods = mINI_ReadInteger(GeneralINI, "Specialties", "SplitHoods", 1) != 0;
	DefaultCarConfig.Specialties.Doors = mINI_ReadInteger(GeneralINI, "Specialties", "Doors", 1) != 0;
	DefaultCarConfig.Specialties.LicensePlate = mINI_ReadInteger(GeneralINI, "Specialties", "LicensePlate", 0) != 0;

	// Icons
	DefaultCarConfig.Icons.CategoryBodyShop = mINI_ReadHash(GeneralINI, "Icons", "CategoryBodyShop", CT_bStringHash("SHOP_ICON_BODY"));
	DefaultCarConfig.Icons.CategoryPerformance = mINI_ReadHash(GeneralINI, "Icons", "CategoryPerformance", CT_bStringHash("SHOP_ICON_PERFORMANCE"));
	DefaultCarConfig.Icons.CategoryPaint = mINI_ReadHash(GeneralINI, "Icons", "CategoryPaint", CT_bStringHash("SHOP_ICON_GRAPHIC"));
	DefaultCarConfig.Icons.CategorySpecialties = mINI_ReadHash(GeneralINI, "Icons", "CategorySpecialties", CT_bStringHash("SHOP_ICON_INTERIORS"));
	DefaultCarConfig.Icons.BodyShop = mINI_ReadHash(GeneralINI, "Icons", "BodyShop", CT_bStringHash("SHOP_ICON_BODY"));
	DefaultCarConfig.Icons.Performance = mINI_ReadHash(GeneralINI, "Icons", "Performance", CT_bStringHash("SHOP_ICON_PERFORMANCE"));
	DefaultCarConfig.Icons.Paint = mINI_ReadHash(GeneralINI, "Icons", "Paint", CT_bStringHash("SHOP_ICON_GRAPHIC"));
	DefaultCarConfig.Icons.Specialties = mINI_ReadHash(GeneralINI, "Icons", "Specialties", CT_bStringHash("SHOP_ICON_INTERIORS"));
	DefaultCarConfig.Icons.BodyShopFrontBumper = mINI_ReadHash(GeneralINI, "Icons", "BodyShopFrontBumper", CT_bStringHash("VISUAL_PART_FRONT_BUMPER"));
	DefaultCarConfig.Icons.BodyShopRearBumper = mINI_ReadHash(GeneralINI, "Icons", "BodyShopRearBumper", CT_bStringHash("VISUAL_PART_REAR_BUMPER"));
	DefaultCarConfig.Icons.BodyShopSkirt = mINI_ReadHash(GeneralINI, "Icons", "BodyShopSkirt", CT_bStringHash("VISUAL_PART_SIDE_SKIRT"));
	DefaultCarConfig.Icons.BodyShopFender = mINI_ReadHash(GeneralINI, "Icons", "BodyShopFender", CT_bStringHash("VISUAL_PART_FRONT_FENDER"));
	DefaultCarConfig.Icons.BodyShopQuarter = mINI_ReadHash(GeneralINI, "Icons", "BodyShopQuarter", CT_bStringHash("VISUAL_PART_REAR_QUARTER_INTAKES"));
	DefaultCarConfig.Icons.BodyShopSpoiler = mINI_ReadHash(GeneralINI, "Icons", "BodyShopSpoiler", CT_bStringHash("VISUAL_PART_SPOILER"));
	DefaultCarConfig.Icons.BodyShopHood = mINI_ReadHash(GeneralINI, "Icons", "BodyShopHood", CT_bStringHash("VISUAL_PART_HOOD"));
	DefaultCarConfig.Icons.BodyShopEngine = mINI_ReadHash(GeneralINI, "Icons", "BodyShopEngine", CT_bStringHash("VISUAL_PART_ENGINE"));
	DefaultCarConfig.Icons.BodyShopTrunk = mINI_ReadHash(GeneralINI, "Icons", "BodyShopTrunk", CT_bStringHash("VISUAL_PART_TRUNK"));
	DefaultCarConfig.Icons.BodyShopRoofScoops = mINI_ReadHash(GeneralINI, "Icons", "BodyShopRoofScoops", CT_bStringHash("VISUAL_PART_ROOF_SCOOP"));
	DefaultCarConfig.Icons.BodyShopInterior = mINI_ReadHash(GeneralINI, "Icons", "BodyShopInterior", CT_bStringHash("VISUAL_PART_CABIN"));
	DefaultCarConfig.Icons.BodyShopRoof = mINI_ReadHash(GeneralINI, "Icons", "BodyShopRoof", CT_bStringHash("VISUAL_PART_ROOF"));
	DefaultCarConfig.Icons.BodyShopHeadlights = mINI_ReadHash(GeneralINI, "Icons", "BodyShopHeadlights", CT_bStringHash("VISUAL_PART_HEAD_LIGHTS"));
	DefaultCarConfig.Icons.BodyShopTaillights = mINI_ReadHash(GeneralINI, "Icons", "BodyShopTaillights", CT_bStringHash("VISUAL_PART_TAIL_LIGHTS"));
	DefaultCarConfig.Icons.BodyShopMirrors = mINI_ReadHash(GeneralINI, "Icons", "BodyShopMirrors", CT_bStringHash("VISUAL_PART_SIDE_MIRRORS"));
	DefaultCarConfig.Icons.BodyShopExhaust = mINI_ReadHash(GeneralINI, "Icons", "BodyShopExhaust", CT_bStringHash("VISUAL_PART_MUFFLERTIP"));
	DefaultCarConfig.Icons.BodyShopRims = mINI_ReadHash(GeneralINI, "Icons", "BodyShopRims", CT_bStringHash("VISUAL_PART_RIMS"));
	DefaultCarConfig.Icons.BodyShopRimsCustom = mINI_ReadHash(GeneralINI, "Icons", "BodyShopRimsCustom", CT_bStringHash("VISUAL_RIMS_BRAND_CUSTOM"));
	DefaultCarConfig.Icons.BodyShopBrakes = mINI_ReadHash(GeneralINI, "Icons", "BodyShopBrakes", CT_bStringHash("VISUAL_PART_BRAKES"));
	DefaultCarConfig.Icons.BodyShopTires = mINI_ReadHash(GeneralINI, "Icons", "BodyShopTires", CT_bStringHash("VISUAL_PART_TIRES"));
	DefaultCarConfig.Icons.BodyShopCarbonFiber = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiber", CT_bStringHash("VISUAL_PART_CARBON_FIBRE"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberHood = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberHood", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_HOODS"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberSpoiler = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberSpoiler", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_SPOILERS"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberRoofScoop = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberRoofScoop", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_ROOF_SCOOP"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberMirrors = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberMirrors", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_MIRRORS"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberDoor = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberDoor", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_DOOR"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberRevertDoor = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberRevertDoor", CT_bStringHash("VISUAL_PART_DE_CARBON_FIBRE_DOOR"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberTrunk = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberTrunk", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_TRUNK"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberRevertTrunk = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberRevertTrunk", CT_bStringHash("VISUAL_PART_DE_CARBON_FIBRE_TRUNK"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberWidebody = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberWidebody", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_KIT"));
	DefaultCarConfig.Icons.BodyShopCarbonFiberRevertWidebody = mINI_ReadHash(GeneralINI, "Icons", "BodyShopCarbonFiberRevertWidebody", CT_bStringHash("VISUAL_PART_DE_CARBON_FIBRE_KIT"));
	DefaultCarConfig.Icons.BodyShopWideBodyKits = mINI_ReadHash(GeneralINI, "Icons", "BodyShopWideBodyKits", CT_bStringHash("VISUAL_PART_WIDE_BODY_KIT"));
	DefaultCarConfig.Icons.BodyShopAttachment0 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment0", CT_bStringHash("VISUAL_PART_ATTACHMENT1"));
	DefaultCarConfig.Icons.BodyShopAttachment1 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment1", CT_bStringHash("VISUAL_PART_ATTACHMENT2"));
	DefaultCarConfig.Icons.BodyShopAttachment2 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment2", CT_bStringHash("VISUAL_PART_ATTACHMENT3"));
	DefaultCarConfig.Icons.BodyShopAttachment3 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment3", CT_bStringHash("VISUAL_PART_ATTACHMENT4"));
	DefaultCarConfig.Icons.BodyShopAttachment4 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment4", CT_bStringHash("VISUAL_PART_ATTACHMENT5"));
	DefaultCarConfig.Icons.BodyShopAttachment5 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment5", CT_bStringHash("VISUAL_PART_ATTACHMENT6"));
	DefaultCarConfig.Icons.BodyShopAttachment6 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment6", CT_bStringHash("VISUAL_PART_ATTACHMENT7"));
	DefaultCarConfig.Icons.BodyShopAttachment7 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment7", CT_bStringHash("VISUAL_PART_ATTACHMENT8"));
	DefaultCarConfig.Icons.BodyShopAttachment8 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment8", CT_bStringHash("VISUAL_PART_ATTACHMENT9"));
	DefaultCarConfig.Icons.BodyShopAttachment9 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment9", CT_bStringHash("VISUAL_PART_ATTACHMENT10"));
	DefaultCarConfig.Icons.BodyShopAttachment10 = mINI_ReadHash(GeneralINI, "Icons", "BodyShopAttachment10", CT_bStringHash("VISUAL_PART_ATTACHMENT11"));
	DefaultCarConfig.Icons.PerformanceEngine = mINI_ReadHash(GeneralINI, "Icons", "PerformanceEngine", CT_bStringHash("PERFORMANCE_ENGINE"));
	DefaultCarConfig.Icons.PerformanceECU = mINI_ReadHash(GeneralINI, "Icons", "PerformanceECU", CT_bStringHash("PERFORMANCE_ECU"));
	DefaultCarConfig.Icons.PerformanceTransmission = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTransmission", CT_bStringHash("PERFORMANCE_TRANSMISSION"));
	DefaultCarConfig.Icons.PerformanceChassis = mINI_ReadHash(GeneralINI, "Icons", "PerformanceChassis", CT_bStringHash("PERFORMANCE_SUSPENSION"));
	DefaultCarConfig.Icons.PerformanceNitrous = mINI_ReadHash(GeneralINI, "Icons", "PerformanceNitrous", CT_bStringHash("PERFORMANCE_NITROUS"));
	DefaultCarConfig.Icons.PerformanceTires = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTires", CT_bStringHash("PERFORMANCE_TIRES"));
	DefaultCarConfig.Icons.PerformanceBrakes = mINI_ReadHash(GeneralINI, "Icons", "PerformanceBrakes", CT_bStringHash("PERFORMANCE_BRAKES"));
	DefaultCarConfig.Icons.PerformanceWeightReduction = mINI_ReadHash(GeneralINI, "Icons", "PerformanceWeightReduction", CT_bStringHash("PERFORMANCE_WEIGHT_REDUCTION"));
	DefaultCarConfig.Icons.PerformanceTurbo = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTurbo", CT_bStringHash("PERFORMANCE_TURBO"));
	DefaultCarConfig.Icons.PerformanceSupercharger = mINI_ReadHash(GeneralINI, "Icons", "PerformanceSupercharger", CT_bStringHash("PERFORMANCE_SUPERCHARGER"));
	DefaultCarConfig.Icons.PerformanceAerodynamics = mINI_ReadHash(GeneralINI, "Icons", "PerformanceAerodynamics", CT_bStringHash("PERFORMANCE_AERODYNAMICS"));
	DefaultCarConfig.Icons.PerformanceTestDyno = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTestDyno", CT_bStringHash("CRIB_ICON_TEST_TRACK"));
	DefaultCarConfig.Icons.PaintPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintPaint", CT_bStringHash("VISUAL_PART_PAINT"));
	DefaultCarConfig.Icons.PaintBasePaint = mINI_ReadHash(GeneralINI, "Icons", "PaintBasePaint", CT_bStringHash("PAINT_MOD_BASE"));
	DefaultCarConfig.Icons.PaintSpoilerPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintSpoilerPaint", CT_bStringHash("PAINT_MOD_PART_SPOILER"));
	DefaultCarConfig.Icons.PaintRoofScoopPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintRoofScoopPaint", CT_bStringHash("PAINT_MOD_PART_ROOF"));
	DefaultCarConfig.Icons.PaintMirrorPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintMirrorPaint", CT_bStringHash("PAINT_MOD_PART_MIRROR"));
	DefaultCarConfig.Icons.PaintRimPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintRimPaint", CT_bStringHash("PAINT_MOD_PART_RIMS"));
	DefaultCarConfig.Icons.PaintSpinnerPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintSpinnerPaint", CT_bStringHash("PAINT_MOD_PART_INNER_RIM"));
	DefaultCarConfig.Icons.PaintBrakePaint = mINI_ReadHash(GeneralINI, "Icons", "PaintBrakePaint", CT_bStringHash("PAINT_MOD_PART_BRAKE_CALIPERS"));
	DefaultCarConfig.Icons.PaintEnginePaint = mINI_ReadHash(GeneralINI, "Icons", "PaintEnginePaint", CT_bStringHash("PAINT_MOD_PART_ENGINE_ACCENT"));
	DefaultCarConfig.Icons.PaintTrunkPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintTrunkPaint", CT_bStringHash("PAINT_MOD_PART_TRUNK_AUDIO"));
	DefaultCarConfig.Icons.PaintExhaustPaint = mINI_ReadHash(GeneralINI, "Icons", "PaintExhaustPaint", CT_bStringHash("PAINT_MOD_PART_MUFFLER_TIP"));
	DefaultCarConfig.Icons.PaintVinyls = mINI_ReadHash(GeneralINI, "Icons", "PaintVinyls", CT_bStringHash("VISUAL_PART_VINYL"));
	DefaultCarConfig.Icons.PaintVinylsCustom = mINI_ReadHash(GeneralINI, "Icons", "PaintVinylsCustom", CT_bStringHash("VINYL_GROUP_CUSTOM"));
	DefaultCarConfig.Icons.PaintDecals = mINI_ReadHash(GeneralINI, "Icons", "PaintDecals", CT_bStringHash("VISUAL_PART_DECALS"));
	DefaultCarConfig.Icons.PaintDecalsWindshield = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield1", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield2", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield3", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield4", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield5", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield6", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield7", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsWindshield8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsWindshield8", CT_bStringHash("DECAL_ZONE_WINDSHIELD"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow1", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow2", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow3", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow4", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow5", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow6", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow7", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsRearWindow8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRearWindow8", CT_bStringHash("DECAL_ZONE_REARWINDOW"));
	DefaultCarConfig.Icons.PaintDecalsHood = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHood", CT_bStringHash("DECAL_ZONE_HOOD"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1", CT_bStringHash("DECAL_HOOD_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2", CT_bStringHash("DECAL_HOOD_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot1", CT_bStringHash("DECAL_HOOD_L1_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot2", CT_bStringHash("DECAL_HOOD_L1_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot3", CT_bStringHash("DECAL_HOOD_L1_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot4", CT_bStringHash("DECAL_HOOD_L1_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot5", CT_bStringHash("DECAL_HOOD_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot6", CT_bStringHash("DECAL_HOOD_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot7", CT_bStringHash("DECAL_HOOD_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout1Slot8", CT_bStringHash("DECAL_HOOD_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot1", CT_bStringHash("DECAL_HOOD_L2_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot2", CT_bStringHash("DECAL_HOOD_L2_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot3", CT_bStringHash("DECAL_HOOD_L2_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot4", CT_bStringHash("DECAL_HOOD_L2_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot5", CT_bStringHash("DECAL_HOOD_L2_SLOT5"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot6", CT_bStringHash("DECAL_HOOD_L2_SLOT6"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot7", CT_bStringHash("DECAL_HOOD_L2_SLOT7"));
	DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsHoodLayout2Slot8", CT_bStringHash("DECAL_HOOD_L2_SLOT8"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor", CT_bStringHash("DECAL_ZONE_LEFTDOOR"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor1", CT_bStringHash("DECAL_LEFTDOOR_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor2", CT_bStringHash("DECAL_LEFTDOOR_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor3", CT_bStringHash("DECAL_LEFTDOOR_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor4", CT_bStringHash("DECAL_LEFTDOOR_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor5", CT_bStringHash("DECAL_LEFTDOOR_SLOT5"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor6", CT_bStringHash("DECAL_LEFTDOOR_SLOT6"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor7", CT_bStringHash("DECAL_LEFT_DOOR_LAYOUT"));
	DefaultCarConfig.Icons.PaintDecalsLeftDoor8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftDoor8", CT_bStringHash("DECAL_LEFT_DOOR_LAYOUT"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor", CT_bStringHash("DECAL_ZONE_RIGHTDOOR"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor1", CT_bStringHash("DECAL_RIGHTDOOR_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor2", CT_bStringHash("DECAL_RIGHTDOOR_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor3", CT_bStringHash("DECAL_RIGHTDOOR_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor4", CT_bStringHash("DECAL_RIGHTDOOR_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor5", CT_bStringHash("DECAL_RIGHTDOOR_SLOT5"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor6", CT_bStringHash("DECAL_RIGHTDOOR_SLOT6"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor7", CT_bStringHash("DECAL_RIGHT_DOOR_LAYOUT"));
	DefaultCarConfig.Icons.PaintDecalsRightDoor8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightDoor8", CT_bStringHash("DECAL_RIGHT_DOOR_LAYOUT"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarter = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarter", CT_bStringHash("DECAL_ZONE_LEFTPANEL"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2", CT_bStringHash("DECAL_LREAR_QP_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot1", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot2", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot3", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot4", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot5", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot6", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot7", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot8", CT_bStringHash("DECAL_LREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot1", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot2", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot3", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot4", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot5", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT5"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot6", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT6"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot7", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT7"));
	DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot8", CT_bStringHash("DECAL_LREAR_QP_L1_SLOT8"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarter = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarter", CT_bStringHash("DECAL_ZONE_RIGHTPANEL"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2", CT_bStringHash("DECAL_RREAR_QP_LAYOUT1"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot1", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot2", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot3", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot4", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot5", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot6", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot7", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout1Slot8", CT_bStringHash("DECAL_RREAR_QP_LAYOUT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot1 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot1", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT1"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot2 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot2", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT2"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot3 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot3", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT3"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot4 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot4", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT4"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot5 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot5", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT5"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot6 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot6", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT6"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot7 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot7", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT7"));
	DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot8 = mINI_ReadHash(GeneralINI, "Icons", "PaintDecalsRightQuarterLayout2Slot8", CT_bStringHash("DECAL_RREAR_QP_L1_SLOT8"));
	DefaultCarConfig.Icons.PaintInstallSetup = mINI_ReadHash(GeneralINI, "Icons", "PaintInstallSetup", CT_bStringHash("GENERIC_ICON_PURCHASE"));
	DefaultCarConfig.Icons.PaintPurchaseSetup = mINI_ReadHash(GeneralINI, "Icons", "PaintPurchaseSetup", CT_bStringHash("GENERIC_ICON_PURCHASE"));
	DefaultCarConfig.Icons.SpecialtiesCustomGauges = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesCustomGauges", CT_bStringHash("VISUAL_PART_CUSTOM_HUDS"));
	DefaultCarConfig.Icons.SpecialtiesNeon = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesNeon", CT_bStringHash("VISUAL_PART_NEON"));
	DefaultCarConfig.Icons.SpecialtiesUnderglowNeon = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesUnderglowNeon", CT_bStringHash("NEON_ICON_BASE"));
	DefaultCarConfig.Icons.SpecialtiesEngineNeon = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesEngineNeon", CT_bStringHash("NEON_ICON_ENGINE"));
	DefaultCarConfig.Icons.SpecialtiesCabinNeon = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesCabinNeon", CT_bStringHash("NEON_ICON_CABIN"));
	DefaultCarConfig.Icons.SpecialtiesCabinNeonLayout = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesCabinNeonLayout", CT_bStringHash("NEON_ICON_CABIN_CONFIGURE"));
	DefaultCarConfig.Icons.SpecialtiesTrunkNeon = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkNeon", CT_bStringHash("NEON_ICON_TRUNK"));
	DefaultCarConfig.Icons.SpecialtiesWindowTint = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesWindowTint", CT_bStringHash("VISUAL_PART_WINDOW_TINTING"));
	DefaultCarConfig.Icons.SpecialtiesHeadlightColor = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesHeadlightColor", CT_bStringHash("VISUAL_PART_HEAD_LIGHT_COLOR"));
	DefaultCarConfig.Icons.SpecialtiesNosPurge = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesNosPurge", CT_bStringHash("VISUAL_PART_NOS_PURGE"));
	DefaultCarConfig.Icons.SpecialtiesExhaustFlame = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesExhaustFlame", CT_bStringHash("VISUAL_PART_EXHAUST_FLAME"));
	DefaultCarConfig.Icons.SpecialtiesTireSmoke = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTireSmoke", CT_bStringHash("VISUAL_PART_TIRE_SMOKE"));
	DefaultCarConfig.Icons.SpecialtiesHydraulics = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesHydraulics", CT_bStringHash("VISUAL_PART_HYDRAULICS"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudio = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudio", CT_bStringHash("VISUAL_PART_TRUNK_AUDIO"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioLayout = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioLayout", CT_bStringHash("AUDIO_ICON_CONFIGURE_TRUNK_LAYOUT"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioComponents = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioComponents", CT_bStringHash("AUDIO_ICON_COMPONENTS"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot1 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot1", CT_bStringHash("AUDIO_ICON_SLOT1"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot2 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot2", CT_bStringHash("AUDIO_ICON_SLOT2"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot3 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot3", CT_bStringHash("AUDIO_ICON_SLOT3"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot4 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot4", CT_bStringHash("AUDIO_ICON_SLOT4"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot5 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot5", CT_bStringHash("AUDIO_ICON_SLOT5"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot6 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot6", CT_bStringHash("AUDIO_ICON_SLOT6"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot7 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot7", CT_bStringHash("AUDIO_ICON_SLOT7"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot8 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot8", CT_bStringHash("AUDIO_ICON_SLOT8"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot9 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot9", CT_bStringHash("AUDIO_ICON_SLOT9"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot10 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot10", CT_bStringHash("AUDIO_ICON_SLOT10"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot11 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot11", CT_bStringHash("AUDIO_ICON_SLOT11"));
	DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot12 = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesTrunkAudioSlot12", CT_bStringHash("AUDIO_ICON_SLOT12"));
	DefaultCarConfig.Icons.SpecialtiesSpinners = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesSpinners", CT_bStringHash("VISUAL_PART_SPINNERS"));
	DefaultCarConfig.Icons.SpecialtiesSplitHoods = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesSplitHoods", CT_bStringHash("VISUAL_PART_SPLIT_HOODS"));
	DefaultCarConfig.Icons.SpecialtiesDoors = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesDoors", CT_bStringHash("VISUAL_PART_SCISSOR_DOORS"));
	DefaultCarConfig.Icons.SpecialtiesLicensePlate = mINI_ReadHash(GeneralINI, "Icons", "SpecialtiesLicensePlate", CT_bStringHash("VISUAL_PART_LICENSE_PLATES"));
	DefaultCarConfig.Icons.PerformanceEngineLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceEngineLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceEngineLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceEngineLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceEngineLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceEngineLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceECULevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceECULevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceECULevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceECULevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceECULevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceECULevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceTransmissionLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTransmissionLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceTransmissionLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTransmissionLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceTransmissionLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTransmissionLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceChassisLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceChassisLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceChassisLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceChassisLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceChassisLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceChassisLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceNitrousLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceNitrousLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceNitrousLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceNitrousLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceNitrousLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceNitrousLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceTiresLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTiresLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceTiresLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTiresLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceTiresLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTiresLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceBrakesLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceBrakesLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceBrakesLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceBrakesLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceBrakesLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceBrakesLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceWeightReductionLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceWeightReductionLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceWeightReductionLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceWeightReductionLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceWeightReductionLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceWeightReductionLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceTurboLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTurboLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceTurboLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTurboLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceTurboLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceTurboLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceSuperchargerLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceSuperchargerLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceSuperchargerLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceSuperchargerLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceSuperchargerLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceSuperchargerLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));
	DefaultCarConfig.Icons.PerformanceAerodynamicsLevel1 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceAerodynamicsLevel1", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_1"));
	DefaultCarConfig.Icons.PerformanceAerodynamicsLevel2 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceAerodynamicsLevel2", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_2"));
	DefaultCarConfig.Icons.PerformanceAerodynamicsLevel3 = mINI_ReadHash(GeneralINI, "Icons", "PerformanceAerodynamicsLevel3", CT_bStringHash("PERFORMANCE_ICON_PACKAGE_3"));

	// Names
	DefaultCarConfig.Names.CategoryBodyShop = mINI_ReadHash(GeneralINI, "Names", "CategoryBodyShop", CT_bStringHash("CUST_CATEGORY_BODY"));
	DefaultCarConfig.Names.CategoryPerformance = mINI_ReadHash(GeneralINI, "Names", "CategoryPerformance", CT_bStringHash("CUST_CATEGORY_PERFORMANCE"));
	DefaultCarConfig.Names.CategoryPaint = mINI_ReadHash(GeneralINI, "Names", "CategoryPaint", CT_bStringHash("CUST_CATEGORY_PAINT_VINYL"));
	DefaultCarConfig.Names.CategorySpecialties = mINI_ReadHash(GeneralINI, "Names", "CategorySpecialties", CT_bStringHash("CUST_CATEGORY_INTERIORS"));
	DefaultCarConfig.Names.BodyShop = mINI_ReadHash(GeneralINI, "Names", "BodyShop", CT_bStringHash("CUSTOMIZE_TITLE_BODY_SHOP"));
	DefaultCarConfig.Names.Performance = mINI_ReadHash(GeneralINI, "Names", "Performance", CT_bStringHash("PERFORMANCE_SHOP_TITLE"));
	DefaultCarConfig.Names.Paint = mINI_ReadHash(GeneralINI, "Names", "Paint", CT_bStringHash("CUSTOMIZE_TITLE_PAINT_SHOP"));
	DefaultCarConfig.Names.Specialties = mINI_ReadHash(GeneralINI, "Names", "Specialties", CT_bStringHash("CUSTOMIZE_TITLE_INTERIORS_SHOP"));
	DefaultCarConfig.Names.BodyShopFrontBumper = mINI_ReadHash(GeneralINI, "Names", "BodyShopFrontBumper", CT_bStringHash("VISUAL_PART_FRONT_BUMPER"));
	DefaultCarConfig.Names.BodyShopRearBumper = mINI_ReadHash(GeneralINI, "Names", "BodyShopRearBumper", CT_bStringHash("VISUAL_PART_REAR_BUMPER"));
	DefaultCarConfig.Names.BodyShopSkirt = mINI_ReadHash(GeneralINI, "Names", "BodyShopSkirt", CT_bStringHash("VISUAL_PART_SIDE_SKIRT"));
	DefaultCarConfig.Names.BodyShopFender = mINI_ReadHash(GeneralINI, "Names", "BodyShopFender", CT_bStringHash("VISUAL_PART_FRONT_FENDER"));
	DefaultCarConfig.Names.BodyShopQuarter = mINI_ReadHash(GeneralINI, "Names", "BodyShopQuarter", CT_bStringHash("VISUAL_PART_REAR_QUARTER"));
	DefaultCarConfig.Names.BodyShopSpoiler = mINI_ReadHash(GeneralINI, "Names", "BodyShopSpoiler", CT_bStringHash("VISUAL_PART_SPOILER"));
	DefaultCarConfig.Names.BodyShopHood = mINI_ReadHash(GeneralINI, "Names", "BodyShopHood", CT_bStringHash("VISUAL_PART_HOOD"));
	DefaultCarConfig.Names.BodyShopEngine = mINI_ReadHash(GeneralINI, "Names", "BodyShopEngine", CT_bStringHash("VISUAL_PART_ENGINE"));
	DefaultCarConfig.Names.BodyShopTrunk = mINI_ReadHash(GeneralINI, "Names", "BodyShopTrunk", CT_bStringHash("VISUAL_PART_TRUNK"));
	DefaultCarConfig.Names.BodyShopRoofScoops = mINI_ReadHash(GeneralINI, "Names", "BodyShopRoofScoops", CT_bStringHash("VISUAL_PART_ROOF_SCOOP"));
	DefaultCarConfig.Names.BodyShopInterior = mINI_ReadHash(GeneralINI, "Names", "BodyShopInterior", CT_bStringHash("VISUAL_PART_CABIN"));
	DefaultCarConfig.Names.BodyShopRoof = mINI_ReadHash(GeneralINI, "Names", "BodyShopRoof", CT_bStringHash("VISUAL_PART_ROOF"));
	DefaultCarConfig.Names.BodyShopHeadlights = mINI_ReadHash(GeneralINI, "Names", "BodyShopHeadlights", CT_bStringHash("VISUAL_PART_HEAD_LIGHT"));
	DefaultCarConfig.Names.BodyShopTaillights = mINI_ReadHash(GeneralINI, "Names", "BodyShopTaillights", CT_bStringHash("VISUAL_PART_TAIL_LIGHT"));
	DefaultCarConfig.Names.BodyShopMirrors = mINI_ReadHash(GeneralINI, "Names", "BodyShopMirrors", CT_bStringHash("VISUAL_PART_SIDE_MIRROR"));
	DefaultCarConfig.Names.BodyShopExhaust = mINI_ReadHash(GeneralINI, "Names", "BodyShopExhaust", CT_bStringHash("VISUAL_PART_MUFFLER_TIP"));
	DefaultCarConfig.Names.BodyShopRims = mINI_ReadHash(GeneralINI, "Names", "BodyShopRims", CT_bStringHash("VISUAL_PART_RIMS"));
	DefaultCarConfig.Names.BodyShopRimsCustom = mINI_ReadHash(GeneralINI, "Names", "BodyShopRimsCustom", CT_bStringHash("RIMS_BRAND_CUSTOM"));
	DefaultCarConfig.Names.BodyShopBrakes = mINI_ReadHash(GeneralINI, "Names", "BodyShopBrakes", CT_bStringHash("VISUAL_PART_BRAKES"));
	DefaultCarConfig.Names.BodyShopTires = mINI_ReadHash(GeneralINI, "Names", "BodyShopTires", CT_bStringHash("VISUAL_PART_TIRES"));
	DefaultCarConfig.Names.BodyShopCarbonFiber = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiber", CT_bStringHash("VISUAL_PART_CARBON_FIBRE"));
	DefaultCarConfig.Names.BodyShopCarbonFiberHood = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberHood", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_HOODS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberSpoiler = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberSpoiler", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_SPOILERS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberRoofScoop = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberRoofScoop", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_ROOF_SCOOP"));
	DefaultCarConfig.Names.BodyShopCarbonFiberMirrors = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberMirrors", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_MIRRORS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberDoor = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberDoor", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_DOORS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberRevertDoor = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberRevertDoor", CT_bStringHash("VISUAL_PART_REVERT_CARBON_FIBRE_DOORS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberTrunk = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberTrunk", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_TRUNK"));
	DefaultCarConfig.Names.BodyShopCarbonFiberRevertTrunk = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberRevertTrunk", CT_bStringHash("VISUAL_PART_REVERT_CARBON_FIBRE_TRUNK"));
	DefaultCarConfig.Names.BodyShopCarbonFiberWidebody = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberWidebody", CT_bStringHash("VISUAL_PART_CARBON_FIBRE_KITS"));
	DefaultCarConfig.Names.BodyShopCarbonFiberRevertWidebody = mINI_ReadHash(GeneralINI, "Names", "BodyShopCarbonFiberRevertWidebody", CT_bStringHash("VISUAL_PART_REVERT_CARBON_FIBRE_KITS"));
	DefaultCarConfig.Names.BodyShopWideBodyKits = mINI_ReadHash(GeneralINI, "Names", "BodyShopWideBodyKits", CT_bStringHash("VISUAL_PART_WIDE_BODY_KIT"));
	DefaultCarConfig.Names.BodyShopAttachment0 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment0", CT_bStringHash("VISUAL_PART_ATTACHMENT1"));
	DefaultCarConfig.Names.BodyShopAttachment1 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment1", CT_bStringHash("VISUAL_PART_ATTACHMENT2"));
	DefaultCarConfig.Names.BodyShopAttachment2 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment2", CT_bStringHash("VISUAL_PART_ATTACHMENT3"));
	DefaultCarConfig.Names.BodyShopAttachment3 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment3", CT_bStringHash("VISUAL_PART_ATTACHMENT4"));
	DefaultCarConfig.Names.BodyShopAttachment4 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment4", CT_bStringHash("VISUAL_PART_ATTACHMENT5"));
	DefaultCarConfig.Names.BodyShopAttachment5 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment5", CT_bStringHash("VISUAL_PART_ATTACHMENT6"));
	DefaultCarConfig.Names.BodyShopAttachment6 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment6", CT_bStringHash("VISUAL_PART_ATTACHMENT7"));
	DefaultCarConfig.Names.BodyShopAttachment7 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment7", CT_bStringHash("VISUAL_PART_ATTACHMENT8"));
	DefaultCarConfig.Names.BodyShopAttachment8 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment8", CT_bStringHash("VISUAL_PART_ATTACHMENT9"));
	DefaultCarConfig.Names.BodyShopAttachment9 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment9", CT_bStringHash("VISUAL_PART_ATTACHMENT10"));
	DefaultCarConfig.Names.BodyShopAttachment10 = mINI_ReadHash(GeneralINI, "Names", "BodyShopAttachment10", CT_bStringHash("VISUAL_PART_ATTACHMENT11"));
	DefaultCarConfig.Names.PerformanceEngine = mINI_ReadHash(GeneralINI, "Names", "PerformanceEngine", CT_bStringHash("PERF_CATEGORY_ENGINE"));
	DefaultCarConfig.Names.PerformanceECU = mINI_ReadHash(GeneralINI, "Names", "PerformanceECU", CT_bStringHash("PERF_CATEGORY_ECU"));
	DefaultCarConfig.Names.PerformanceTransmission = mINI_ReadHash(GeneralINI, "Names", "PerformanceTransmission", CT_bStringHash("PERF_CATEGORY_TRANSMISSION"));
	DefaultCarConfig.Names.PerformanceChassis = mINI_ReadHash(GeneralINI, "Names", "PerformanceChassis", CT_bStringHash("PERF_CATEGORY_SUSPENSION"));
	DefaultCarConfig.Names.PerformanceNitrous = mINI_ReadHash(GeneralINI, "Names", "PerformanceNitrous", CT_bStringHash("PERF_CATEGORY_NOS"));
	DefaultCarConfig.Names.PerformanceTires = mINI_ReadHash(GeneralINI, "Names", "PerformanceTires", CT_bStringHash("PERF_CATEGORY_TIRES"));
	DefaultCarConfig.Names.PerformanceBrakes = mINI_ReadHash(GeneralINI, "Names", "PerformanceBrakes", CT_bStringHash("PERF_CATEGORY_BRAKE"));
	DefaultCarConfig.Names.PerformanceWeightReduction = mINI_ReadHash(GeneralINI, "Names", "PerformanceWeightReduction", CT_bStringHash("PERF_CATEGORY_WEIGHT_REDUCTION"));
	DefaultCarConfig.Names.PerformanceTurbo = mINI_ReadHash(GeneralINI, "Names", "PerformanceTurbo", CT_bStringHash("PERF_CATEGORY_TURBO"));
	DefaultCarConfig.Names.PerformanceSupercharger = mINI_ReadHash(GeneralINI, "Names", "PerformanceSupercharger", CT_bStringHash("PERF_CATEGORY_SUPERCHARGER"));
	DefaultCarConfig.Names.PerformanceAerodynamics = mINI_ReadHash(GeneralINI, "Names", "PerformanceAerodynamics", CT_bStringHash("PERF_CATEGORY_AERODYNAMICS"));
	DefaultCarConfig.Names.PerformanceTestDyno = mINI_ReadHash(GeneralINI, "Names", "PerformanceTestDyno", CT_bStringHash("UI_CAREER_LOAD_TEST_TRACK"));
	DefaultCarConfig.Names.PaintPaint = mINI_ReadHash(GeneralINI, "Names", "PaintPaint", CT_bStringHash("PAINT_CATEGORY_PAINTS"));
	DefaultCarConfig.Names.PaintPaintCustom = mINI_ReadHash(GeneralINI, "Names", "PaintPaintCustom", CT_bStringHash("CUSTOM_PAINT"));
	DefaultCarConfig.Names.PaintBasePaint = mINI_ReadHash(GeneralINI, "Names", "PaintBasePaint", CT_bStringHash("PAINT_BASE"));
	DefaultCarConfig.Names.PaintSpoilerPaint = mINI_ReadHash(GeneralINI, "Names", "PaintSpoilerPaint", CT_bStringHash("PAINT_SPOILER"));
	DefaultCarConfig.Names.PaintRoofScoopPaint = mINI_ReadHash(GeneralINI, "Names", "PaintRoofScoopPaint", CT_bStringHash("PAINT_ROOF"));
	DefaultCarConfig.Names.PaintMirrorPaint = mINI_ReadHash(GeneralINI, "Names", "PaintMirrorPaint", CT_bStringHash("PAINT_MIRROR"));
	DefaultCarConfig.Names.PaintRimPaint = mINI_ReadHash(GeneralINI, "Names", "PaintRimPaint", CT_bStringHash("PAINT_RIM"));
	DefaultCarConfig.Names.PaintSpinnerPaint = mINI_ReadHash(GeneralINI, "Names", "PaintSpinnerPaint", CT_bStringHash("PAINT_SPINNER"));
	DefaultCarConfig.Names.PaintBrakePaint = mINI_ReadHash(GeneralINI, "Names", "PaintBrakePaint", CT_bStringHash("PAINT_BRAKE"));
	DefaultCarConfig.Names.PaintEnginePaint = mINI_ReadHash(GeneralINI, "Names", "PaintEnginePaint", CT_bStringHash("PAINT_ENGINE"));
	DefaultCarConfig.Names.PaintTrunkPaint = mINI_ReadHash(GeneralINI, "Names", "PaintTrunkPaint", CT_bStringHash("PAINT_AUDIO"));
	DefaultCarConfig.Names.PaintExhaustPaint = mINI_ReadHash(GeneralINI, "Names", "PaintExhaustPaint", CT_bStringHash("PAINT_EXHAUST"));
	DefaultCarConfig.Names.PaintVinyls = mINI_ReadHash(GeneralINI, "Names", "PaintVinyls", CT_bStringHash("PAINT_CATEGORY_VINYLS"));
	DefaultCarConfig.Names.PaintVinylsCustom = mINI_ReadHash(GeneralINI, "Names", "PaintVinylsCustom", CT_bStringHash("VINYL_GROUP_CUSTOM"));
	DefaultCarConfig.Names.PaintDecals = mINI_ReadHash(GeneralINI, "Names", "PaintDecals", CT_bStringHash("PAINT_CATEGORY_DECALS"));
	DefaultCarConfig.Names.PaintInstallSetup = mINI_ReadHash(GeneralINI, "Names", "PaintInstallSetup", CT_bStringHash("PAINT_CATEGORY_INSTALL_SETUP"));
	DefaultCarConfig.Names.PaintPurchaseSetup = mINI_ReadHash(GeneralINI, "Names", "PaintPurchaseSetup", CT_bStringHash("PAINT_CATEGORY_PURCHASE_SETUP"));
	DefaultCarConfig.Names.SpecialtiesCustomGauges = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesCustomGauges", CT_bStringHash("UI_ICE_GAUGES"));
	DefaultCarConfig.Names.SpecialtiesNeon = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesNeon", CT_bStringHash("UI_ICE_NEON"));
	DefaultCarConfig.Names.SpecialtiesUnderglowNeon = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesUnderglowNeon", CT_bStringHash("UI_ICE_NEON_UNDERCAR"));
	DefaultCarConfig.Names.SpecialtiesEngineNeon = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesEngineNeon", CT_bStringHash("UI_ICE_NEON_ENGINE"));
	DefaultCarConfig.Names.SpecialtiesCabinNeon = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesCabinNeon", CT_bStringHash("UI_ICE_NEON_CABIN"));
	DefaultCarConfig.Names.SpecialtiesCabinNeonLayout = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesCabinNeonLayout", CT_bStringHash("UI_ICE_NEON_CABIN_LAYOUT"));
	DefaultCarConfig.Names.SpecialtiesTrunkNeon = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkNeon", CT_bStringHash("UI_ICE_NEON_TRUNK"));
	DefaultCarConfig.Names.SpecialtiesWindowTint = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesWindowTint", CT_bStringHash("UI_ICE_TINT"));
	DefaultCarConfig.Names.SpecialtiesHeadlightColor = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesHeadlightColor", CT_bStringHash("UI_ICE_HEADLIGHTS"));
	DefaultCarConfig.Names.SpecialtiesNosPurge = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesNosPurge", CT_bStringHash("UI_ICE_NOS_PURGE"));
	DefaultCarConfig.Names.SpecialtiesExhaustFlame = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesExhaustFlame", CT_bStringHash("UI_ICE_EXHAUST_FLAME"));
	DefaultCarConfig.Names.SpecialtiesTireSmoke = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTireSmoke", CT_bStringHash("UI_ICE_TIRE_SMOKE"));
	DefaultCarConfig.Names.SpecialtiesHydraulics = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesHydraulics", CT_bStringHash("UI_ICE_HYDRAULICS"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudio = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudio", CT_bStringHash("UI_ICE_TRUNK_AUDIO"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioLayout = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioLayout", CT_bStringHash("UI_ICE_TRUNK_AUDIO_LAYOUT_SELECTION"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioComponents = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioComponents", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENTS"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot1 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot1", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot2 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot2", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot3 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot3", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot4 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot4", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot5 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot5", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot6 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot6", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot7 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot7", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot8 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot8", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot9 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot9", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot10 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot10", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot11 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot11", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot12 = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesTrunkAudioSlot12", CT_bStringHash("UI_ICE_TRUNK_AUDIO_COMPONENT"));
	DefaultCarConfig.Names.SpecialtiesSpinners = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesSpinners", CT_bStringHash("UI_ICE_SPINNERS"));
	DefaultCarConfig.Names.SpecialtiesSplitHoods = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesSplitHoods", CT_bStringHash("UI_ICE_HOOD"));
	DefaultCarConfig.Names.SpecialtiesDoors = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesDoors", CT_bStringHash("UI_ICE_DOORS"));
	DefaultCarConfig.Names.SpecialtiesLicensePlate = mINI_ReadHash(GeneralINI, "Names", "SpecialtiesLicensePlate", CT_bStringHash("UI_ICE_LICENSE_PLATES"));
	DefaultCarConfig.Names.PerformanceEngineLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceEngineLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceEngineLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceEngineLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceEngineLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceEngineLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceECULevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceECULevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceECULevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceECULevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceECULevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceECULevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceTransmissionLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTransmissionLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceTransmissionLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTransmissionLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceTransmissionLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTransmissionLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceChassisLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceChassisLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceChassisLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceChassisLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceChassisLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceChassisLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceNitrousLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceNitrousLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceNitrousLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceNitrousLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceNitrousLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceNitrousLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceTiresLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTiresLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceTiresLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTiresLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceTiresLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTiresLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceBrakesLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceBrakesLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceBrakesLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceBrakesLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceBrakesLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceBrakesLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceWeightReductionLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceWeightReductionLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceWeightReductionLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceWeightReductionLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceWeightReductionLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceWeightReductionLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceTurboLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTurboLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceTurboLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTurboLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceTurboLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceTurboLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceSuperchargerLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceSuperchargerLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceSuperchargerLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceSuperchargerLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceSuperchargerLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceSuperchargerLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));
	DefaultCarConfig.Names.PerformanceAerodynamicsLevel1 = mINI_ReadHash(GeneralINI, "Names", "PerformanceAerodynamicsLevel1", CT_bStringHash("PERFORMANCE_PACKAGE_1"));
	DefaultCarConfig.Names.PerformanceAerodynamicsLevel2 = mINI_ReadHash(GeneralINI, "Names", "PerformanceAerodynamicsLevel2", CT_bStringHash("PERFORMANCE_PACKAGE_2"));
	DefaultCarConfig.Names.PerformanceAerodynamicsLevel3 = mINI_ReadHash(GeneralINI, "Names", "PerformanceAerodynamicsLevel3", CT_bStringHash("PERFORMANCE_PACKAGE_3"));

	// Animation Types
	// Init with -1s to avoid unintended animations
	for (int s = 0; s < CARSLOTID_NUM; s++)
	{
		DefaultCarConfig.Animations.AnimationType[s] = -1;
	}


	DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_BUMPER] = mINI_ReadInteger(GeneralINI, "Animations", "FrontBumper", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_REAR_BUMPER] = mINI_ReadInteger(GeneralINI, "Animations", "RearBumper", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_SKIRT] = mINI_ReadInteger(GeneralINI, "Animations", "Skirt", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_FENDER] = mINI_ReadInteger(GeneralINI, "Animations", "Fender", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_QUARTER] = mINI_ReadInteger(GeneralINI, "Animations", "Quarter", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_SPOILER] = mINI_ReadInteger(GeneralINI, "Animations", "Spoiler", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_HOOD] = mINI_ReadInteger(GeneralINI, "Animations", "Hood", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_ENGINE] = mINI_ReadInteger(GeneralINI, "Animations", "Engine", 0);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_TRUNK] = mINI_ReadInteger(GeneralINI, "Animations", "Trunk", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_ROOF] = mINI_ReadInteger(GeneralINI, "Animations", "RoofScoops", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_BASE] = mINI_ReadInteger(GeneralINI, "Animations", "Interior", 5);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_TOP] = mINI_ReadInteger(GeneralINI, "Animations", "Roof", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT] = mINI_ReadInteger(GeneralINI, "Animations", "Headlights", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_BRAKELIGHT] = mINI_ReadInteger(GeneralINI, "Animations", "Taillights", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_WING_MIRROR] = mINI_ReadInteger(GeneralINI, "Animations", "Mirrors", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_EXHAUST] = mINI_ReadInteger(GeneralINI, "Animations", "Exhaust", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_WHEEL] = mINI_ReadInteger(GeneralINI, "Animations", "Rims", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_BRAKE] = mINI_ReadInteger(GeneralINI, "Animations", "Brakes", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_WIDE_BODY] = mINI_ReadInteger(GeneralINI, "Animations", "WideBodyKits", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_FRONT] = mINI_ReadInteger(GeneralINI, "Animations", "Attachment0", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_REAR] = mINI_ReadInteger(GeneralINI, "Animations", "Attachment1", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_LEFT] = mINI_ReadInteger(GeneralINI, "Animations", "Attachment2", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadInteger(GeneralINI, "Animations", "Attachment3", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_TOP] = mINI_ReadInteger(GeneralINI, "Animations", "Attachment4", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_BASE_PAINT] = mINI_ReadInteger(GeneralINI, "Animations", "BasePaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPOILER] = mINI_ReadInteger(GeneralINI, "Animations", "SpoilerPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_ROOF] = mINI_ReadInteger(GeneralINI, "Animations", "RoofScoopPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_MIRROR] = mINI_ReadInteger(GeneralINI, "Animations", "MirrorPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_RIM] = mINI_ReadInteger(GeneralINI, "Animations", "RimPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPINNER] = mINI_ReadInteger(GeneralINI, "Animations", "SpinnerPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_BRAKE] = mINI_ReadInteger(GeneralINI, "Animations", "BrakePaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_ENGINE] = mINI_ReadInteger(GeneralINI, "Animations", "EnginePaint", 0);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_AUDIO] = mINI_ReadInteger(GeneralINI, "Animations", "TrunkPaint", 1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_EXHAUST] = mINI_ReadInteger(GeneralINI, "Animations", "ExhaustPaint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON] = mINI_ReadInteger(GeneralINI, "Animations", "UnderglowNeon", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_ENGINE] = mINI_ReadInteger(GeneralINI, "Animations", "EngineNeon", 0);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_CABIN] = mINI_ReadInteger(GeneralINI, "Animations", "CabinNeon", 5);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadInteger(GeneralINI, "Animations", "CabinNeonLayout", 5);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_TRUNK] = mINI_ReadInteger(GeneralINI, "Animations", "TrunkNeon", 1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_WINDOW_TINT] = mINI_ReadInteger(GeneralINI, "Animations", "WindowTint", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadInteger(GeneralINI, "Animations", "HeadlightColor", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_NOS_PURGE] = mINI_ReadInteger(GeneralINI, "Animations", "NosPurge", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_UL_EXHAUST_FLAME] = mINI_ReadInteger(GeneralINI, "Animations", "ExhaustFlame", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_UL_TIRE_SMOKE] = mINI_ReadInteger(GeneralINI, "Animations", "TireSmoke", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_HYDRAULICS] = mINI_ReadInteger(GeneralINI, "Animations", "Hydraulics", -1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_TRUNK_AUDIO] = mINI_ReadInteger(GeneralINI, "Animations", "TrunkAudio", 1);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_DOOR_STYLE] = mINI_ReadInteger(GeneralINI, "Animations", "Doors", 5);
	DefaultCarConfig.Animations.AnimationType[CARSLOTID_LICENSE_PLATE] = mINI_ReadInteger(GeneralINI, "Animations", "LicensePlate", -1);

	// PerformanceParts
	for (int p = 0; p < DefaultPerformancePartCount; p++)
	{
		DefaultCarConfig.PerformanceParts.ReplacementHashes[p] = mINI_ReadHash(GeneralINI, "PerformanceParts", DefaultPerformancePartNames[p], DefaultPerformancePartHashes[p]);
	}

	// StockParts
	DefaultCarConfig.StockParts.CustomStockParts = mINI_ReadInteger(GeneralINI, "StockParts", "CustomStockParts", 0) != 0;
	for (int p = 0; p < CARSLOTID_NUM; p++) DefaultCarConfig.StockParts.Parts[p] = -1;

	DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_BUMPER] = mINI_ReadHash(GeneralINI, "StockParts", "FrontBumper");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_BUMPER] = mINI_ReadHash(GeneralINI, "StockParts", "RearBumper");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_SKIRT] = mINI_ReadHash(GeneralINI, "StockParts", "Skirt");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_FENDER] = mINI_ReadHash(GeneralINI, "StockParts", "Fender");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_QUARTER] = mINI_ReadHash(GeneralINI, "StockParts", "Quarter");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_SPOILER] = mINI_ReadHash(GeneralINI, "StockParts", "Spoiler");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HOOD] = mINI_ReadHash(GeneralINI, "StockParts", "Hood");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_ENGINE] = mINI_ReadHash(GeneralINI, "StockParts", "Engine");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK] = mINI_ReadHash(GeneralINI, "StockParts", "Trunk");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_ROOF] = mINI_ReadHash(GeneralINI, "StockParts", "RoofScoops");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_BASE] = mINI_ReadHash(GeneralINI, "StockParts", "Interior");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TOP] = mINI_ReadHash(GeneralINI, "StockParts", "Roof");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT] = mINI_ReadHash(GeneralINI, "StockParts", "Headlights");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_BRAKELIGHT] = mINI_ReadHash(GeneralINI, "StockParts", "Taillights");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_WING_MIRROR] = mINI_ReadHash(GeneralINI, "StockParts", "Mirrors");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_EXHAUST] = mINI_ReadHash(GeneralINI, "StockParts", "Exhaust");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_WHEEL] = mINI_ReadHash(GeneralINI, "StockParts", "Rims", mINI_ReadHash(GeneralINI, "StockParts", "RimsFront"));
	DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_WHEEL] = mINI_ReadHash(GeneralINI, "StockParts", "Rims", mINI_ReadHash(GeneralINI, "StockParts", "RimsRear"));
	DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_BRAKE] = mINI_ReadHash(GeneralINI, "StockParts", "Brakes");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_BRAKE] = mINI_ReadHash(GeneralINI, "StockParts", "Brakes");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_WIDE_BODY] = mINI_ReadHash(GeneralINI, "StockParts", "WideBodyKits");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_FRONT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment0");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_REAR] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_LEFT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_TOP] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_LEFT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_LEFT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_RIGHT] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HOOD_UNDER] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment9");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_UNDER] = mINI_ReadHash(GeneralINI, "StockParts", "Attachment10");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_BASE_PAINT] = mINI_ReadHash(GeneralINI, "StockParts", "BasePaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_SPOILER] = mINI_ReadHash(GeneralINI, "StockParts", "SpoilerPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_ROOF] = mINI_ReadHash(GeneralINI, "StockParts", "RoofScoopPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_MIRROR] = mINI_ReadHash(GeneralINI, "StockParts", "MirrorPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_RIM] = mINI_ReadHash(GeneralINI, "StockParts", "RimPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_SPINNER] = mINI_ReadHash(GeneralINI, "StockParts", "SpinnerPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_BRAKE] = mINI_ReadHash(GeneralINI, "StockParts", "BrakePaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_ENGINE] = mINI_ReadHash(GeneralINI, "StockParts", "EnginePaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_AUDIO] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_EXHAUST] = mINI_ReadHash(GeneralINI, "StockParts", "ExhaustPaint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER0] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_0] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl1Color1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_1] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl1Color2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_2] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl1Color3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_3] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl1Color4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER1] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_0] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl2Color1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_1] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl2Color2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_2] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl2Color3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_3] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl2Color4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER2] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_0] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl3Color1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_1] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl3Color2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_2] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl3Color3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_3] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl3Color4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER3] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_0] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl4Color1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_1] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl4Color2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_2] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl4Color3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_3] = mINI_ReadHash(GeneralINI, "StockParts", "Vinyl4Color4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsWindshield8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRearWindow8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsHood8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftDoor8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightDoor8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsLeftQuarter8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7] = mINI_ReadHash(GeneralINI, "StockParts", "DecalsRightQuarter8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_CUSTOM_HUD] = mINI_ReadHash(GeneralINI, "StockParts", "CustomGauges");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_BACKING_COLOUR] = mINI_ReadHash(GeneralINI, "StockParts", "CustomGaugesBackingColor");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR] = mINI_ReadHash(GeneralINI, "StockParts", "CustomGaugesNeedleColor");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR] = mINI_ReadHash(GeneralINI, "StockParts", "CustomGaugesCharacterColor");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON] = mINI_ReadHash(GeneralINI, "StockParts", "UnderglowNeon");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_ENGINE] = mINI_ReadHash(GeneralINI, "StockParts", "EngineNeon");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_CABIN] = mINI_ReadHash(GeneralINI, "StockParts", "CabinNeon");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadHash(GeneralINI, "StockParts", "CabinNeonLayout");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_TRUNK] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkNeon");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_WINDOW_TINT] = mINI_ReadHash(GeneralINI, "StockParts", "WindowTint");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadHash(GeneralINI, "StockParts", "HeadlightColor");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_NOS_PURGE] = mINI_ReadHash(GeneralINI, "StockParts", "NosPurge");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_UL_EXHAUST_FLAME] = mINI_ReadHash(GeneralINI, "StockParts", "ExhaustFlame");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_UL_TIRE_SMOKE] = mINI_ReadHash(GeneralINI, "StockParts", "TireSmoke");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_HYDRAULICS] = mINI_ReadHash(GeneralINI, "StockParts", "Hydraulics");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudio");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot1");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot2");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot3");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot4");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot5");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot6");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot7");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot8");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot9");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot10");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot11");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11] = mINI_ReadHash(GeneralINI, "StockParts", "TrunkAudioSlot12");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_STYLE] = mINI_ReadHash(GeneralINI, "StockParts", "Doors");
	DefaultCarConfig.StockParts.Parts[CARSLOTID_LICENSE_PLATE] = mINI_ReadHash(GeneralINI, "StockParts", "LicensePlate");


	// RandomParts
	//DefaultCarConfig.RandomParts.ForceCustomizationLevel = mINI_ReadInteger(GeneralINI, "RandomParts", "ForceCustomizationLevel", -2);
	DefaultCarConfig.RandomParts.CustomRandomParts = mINI_ReadInteger(GeneralINI, "RandomParts", "CustomRandomParts", 0);
	DefaultCarConfig.RandomParts.RandomRearRimProbability = Clamp(mINI_ReadInteger(GeneralINI, "RandomParts", "RandomRearRimProbability", 25), 0, 100);
	DefaultCarConfig.RandomParts.MatchSideDecals = mINI_ReadInteger(GeneralINI, "RandomParts", "MatchSideDecals", 0) != 0;
	DefaultCarConfig.RandomParts.RandomizeInTraffic = mINI_ReadInteger(GeneralINI, "RandomParts", "RandomizeInTraffic", 0) != 0;
	for (int p = 0; p < CARSLOTID_NUM; p++) DefaultCarConfig.RandomParts.Parts[p] = 0;

	DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_BUMPER] = mINI_ReadInteger(GeneralINI, "RandomParts", "FrontBumper", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_BUMPER] = mINI_ReadInteger(GeneralINI, "RandomParts", "RearBumper", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_SKIRT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Skirt", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_FENDER] = mINI_ReadInteger(GeneralINI, "RandomParts", "Fender", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_QUARTER] = mINI_ReadInteger(GeneralINI, "RandomParts", "Quarter", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_SPOILER] = mINI_ReadInteger(GeneralINI, "RandomParts", "Spoiler", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HOOD] = mINI_ReadInteger(GeneralINI, "RandomParts", "Hood", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_ENGINE] = mINI_ReadInteger(GeneralINI, "RandomParts", "Engine", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK] = mINI_ReadInteger(GeneralINI, "RandomParts", "Trunk", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_ROOF] = mINI_ReadInteger(GeneralINI, "RandomParts", "RoofScoops", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_BASE] = mINI_ReadInteger(GeneralINI, "RandomParts", "Interior", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TOP] = mINI_ReadInteger(GeneralINI, "RandomParts", "Roof", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Headlights", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_BRAKELIGHT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Taillights", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_WING_MIRROR] = mINI_ReadInteger(GeneralINI, "RandomParts", "Mirrors", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_EXHAUST] = mINI_ReadInteger(GeneralINI, "RandomParts", "Exhaust", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_WHEEL] = mINI_ReadInteger(GeneralINI, "RandomParts", "Rims", mINI_ReadInteger(GeneralINI, "RandomParts", "RimsFront", 0)) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_WHEEL] = mINI_ReadInteger(GeneralINI, "RandomParts", "Rims", mINI_ReadInteger(GeneralINI, "RandomParts", "RimsRear", 0)) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_BRAKE] = mINI_ReadInteger(GeneralINI, "RandomParts", "Brakes", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_BRAKE] = mINI_ReadInteger(GeneralINI, "RandomParts", "Brakes", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_WIDE_BODY] = mINI_ReadInteger(GeneralINI, "RandomParts", "WideBodyKits", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_FRONT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment0", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_REAR] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_LEFT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_TOP] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_LEFT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_LEFT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_RIGHT] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HOOD_UNDER] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment9", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_UNDER] = mINI_ReadInteger(GeneralINI, "RandomParts", "Attachment10", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_BASE_PAINT] = mINI_ReadInteger(GeneralINI, "RandomParts", "BasePaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPOILER] = mINI_ReadInteger(GeneralINI, "RandomParts", "SpoilerPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_ROOF] = mINI_ReadInteger(GeneralINI, "RandomParts", "RoofScoopPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_MIRROR] = mINI_ReadInteger(GeneralINI, "RandomParts", "MirrorPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_RIM] = mINI_ReadInteger(GeneralINI, "RandomParts", "RimPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPINNER] = mINI_ReadInteger(GeneralINI, "RandomParts", "SpinnerPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_BRAKE] = mINI_ReadInteger(GeneralINI, "RandomParts", "BrakePaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_ENGINE] = mINI_ReadInteger(GeneralINI, "RandomParts", "EnginePaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_AUDIO] = mINI_ReadInteger(GeneralINI, "RandomParts", "TrunkPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_EXHAUST] = mINI_ReadInteger(GeneralINI, "RandomParts", "ExhaustPaint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER0] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_0] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl1Color1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_1] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl1Color2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_2] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl1Color3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_3] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl1Color4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER1] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_0] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl2Color1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_1] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl2Color2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_2] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl2Color3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_3] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl2Color4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER2] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_0] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl3Color1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_1] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl3Color2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_2] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl3Color3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_3] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl3Color4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER3] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_0] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl4Color1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_1] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl4Color2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_2] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl4Color3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_3] = mINI_ReadInteger(GeneralINI, "RandomParts", "Vinyl4Color4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsWindshield8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRearWindow8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsHood8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftDoor8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightDoor8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsLeftQuarter8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7] = mINI_ReadInteger(GeneralINI, "RandomParts", "DecalsRightQuarter8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_CUSTOM_HUD] = mINI_ReadInteger(GeneralINI, "RandomParts", "CustomGauges", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_BACKING_COLOUR] = mINI_ReadInteger(GeneralINI, "RandomParts", "CustomGaugesBackingColor", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR] = mINI_ReadInteger(GeneralINI, "RandomParts", "CustomGaugesNeedleColor", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR] = mINI_ReadInteger(GeneralINI, "RandomParts", "CustomGaugesCharacterColor", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON] = mINI_ReadInteger(GeneralINI, "RandomParts", "UnderglowNeon", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_ENGINE] = mINI_ReadInteger(GeneralINI, "RandomParts", "EngineNeon", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_CABIN] = mINI_ReadInteger(GeneralINI, "RandomParts", "CabinNeon", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadInteger(GeneralINI, "RandomParts", "CabinNeonLayout", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_TRUNK] = mINI_ReadInteger(GeneralINI, "RandomParts", "TrunkNeon", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_WINDOW_TINT] = mINI_ReadInteger(GeneralINI, "RandomParts", "WindowTint", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadInteger(GeneralINI, "RandomParts", "HeadlightColor", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_NOS_PURGE] = mINI_ReadInteger(GeneralINI, "RandomParts", "NosPurge", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_UL_EXHAUST_FLAME] = mINI_ReadInteger(GeneralINI, "RandomParts", "ExhaustFlame", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_UL_TIRE_SMOKE] = mINI_ReadInteger(GeneralINI, "RandomParts", "TireSmoke", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_HYDRAULICS] = mINI_ReadInteger(GeneralINI, "RandomParts", "Hydraulics", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO] = mINI_ReadInteger(GeneralINI, "RandomParts", "TrunkAudio", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot1", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot2", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot3", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot4", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot5", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot6", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot7", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot8", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot9", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot10", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot11", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11] = mINI_ReadHash(GeneralINI, "RandomParts", "TrunkAudioSlot12", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_STYLE] = mINI_ReadInteger(GeneralINI, "RandomParts", "Doors", 0) != 0;
	DefaultCarConfig.RandomParts.Parts[CARSLOTID_LICENSE_PLATE] = mINI_ReadInteger(GeneralINI, "RandomParts", "LicensePlate", 0) != 0;


	// Read other cars' configs
	for (int i = 0; i < CarCount; i++)
	{
		ACarConfig.CarTypeInfo = (DWORD*)((*(DWORD*)_CarTypeInfoArray) + i * SingleCarTypeInfoBlockSize);
		sprintf(CarININame, "%s.ini", (char*)ACarConfig.CarTypeInfo);
		auto CarINIPath = CurrentWorkingDirectory / "UnlimiterData" / CarININame;
		mINI::INIFile CarINIFile(CarINIPath.string());
		mINI::INIStructure CarINI;
		CarINIFile.read(CarINI);

		// Main
		ACarConfig.Main.ForceLODA = mINI_ReadInteger(CarINI, "Main", "ForceLODA", DefaultCarConfig.Main.ForceLODA) != 0;
		ACarConfig.Main.InitiallyUnlocked = mINI_ReadInteger(CarINI, "Main", "InitiallyUnlocked", DefaultCarConfig.Main.InitiallyUnlocked);
		ACarConfig.Main.GameType = mINI_ReadInteger(CarINI, "Main", "GameType", GetDefaultGameType(i));
		ACarConfig.Main.InductionType = mINI_ReadInteger(CarINI, "Main", "InductionType", DefaultCarConfig.Main.InductionType);
		ACarConfig.Main.ScaleBrakesWithRims = mINI_ReadInteger(CarINI, "Main", "ScaleBrakesWithRims", DefaultCarConfig.Main.ScaleBrakesWithRims);
		ACarConfig.Main.SyncVisualPartsWithPhysics = mINI_ReadInteger(CarINI, "Main", "SyncVisualPartsWithPhysics", DefaultCarConfig.Main.SyncVisualPartsWithPhysics);
		ACarConfig.Main.SyncBrakesWithPhysics = mINI_ReadInteger(CarINI, "Main", "SyncBrakesWithPhysics",
			mINI_ReadInteger(CarINI, "Main", "SyncVisualPartsWithPhysics", DefaultCarConfig.Main.SyncBrakesWithPhysics)) != 0;
		ACarConfig.Main.MirrorBrakes = mINI_ReadInteger(CarINI, "Main", "MirrorBrakes", DefaultCarConfig.Main.MirrorBrakes) != 0;
		ACarConfig.Main.AlwaysShowHoodUnder = mINI_ReadInteger(CarINI, "Main", "AlwaysShowHoodUnder", DefaultCarConfig.Main.AlwaysShowHoodUnder) != 0;
		ACarConfig.Main.AlwaysShowTrunkUnder = mINI_ReadInteger(CarINI, "Main", "AlwaysShowTrunkUnder", DefaultCarConfig.Main.AlwaysShowTrunkUnder) != 0;
		ACarConfig.Main.AlwaysShowDoorPanels = mINI_ReadInteger(CarINI, "Main", "AlwaysShowDoorPanels", DefaultCarConfig.Main.AlwaysShowDoorPanels) != 0;
		ACarConfig.Main.AlwaysShowDoorSills = mINI_ReadInteger(CarINI, "Main", "AlwaysShowDoorSills", DefaultCarConfig.Main.AlwaysShowDoorSills) != 0;
		ACarConfig.Main.CanBeDrivenByAI = mINI_ReadInteger(CarINI, "Main", "CanBeDrivenByAI", DefaultCarConfig.Main.CanBeDrivenByAI) != 0;

		// CarRenderInfo
		ACarConfig.RenderInfo.LinkLicensePlateToTrunk = mINI_ReadInteger(CarINI, "CarRenderInfo", "LinkLicensePlateToTrunk", GetDefaultLinkLicensePlateToTrunk(i)) != 0;
		ACarConfig.RenderInfo.ShowTrunkUnderInFE = mINI_ReadInteger(CarINI, "CarRenderInfo", "ShowTrunkUnderInFE", GetDefaultShowTrunkUnderInFE(i)) != 0;
		ACarConfig.RenderInfo.LinkRearWindowDecalToTrunk = mINI_ReadInteger(CarINI, "CarRenderInfo", "LinkRearWindowDecalToTrunk", ACarConfig.RenderInfo.ShowTrunkUnderInFE) != 0;
		ACarConfig.RenderInfo.RemoveCentreBrakeWithCustomSpoiler = mINI_ReadInteger(CarINI, "CarRenderInfo", "RemoveCentreBrakeWithCustomSpoiler", GetDefaultRemoveCentreBrakeWithCustomSpoiler(i)) != 0;
		ACarConfig.RenderInfo.HasSunroof = mINI_ReadInteger(CarINI, "CarRenderInfo", "HasSunroof", GetDefaultHasSunroof(i)) != 0;
		ACarConfig.RenderInfo.LinkSpoiler = mINI_ReadInteger(CarINI, "CarRenderInfo", "LinkSpoiler", DefaultCarConfig.RenderInfo.LinkSpoiler);
		ACarConfig.RenderInfo.RotatingBrakeDiscs = mINI_ReadInteger(CarINI, "CarRenderInfo", "RotatingBrakeDiscs", DefaultCarConfig.RenderInfo.RotatingBrakeDiscs) != 0;
		ACarConfig.RenderInfo.DamageZoneTextures = mINI_ReadInteger(CarINI, "CarRenderInfo", "DamageZoneTextures", DefaultCarConfig.RenderInfo.DamageZoneTextures) != 0;

		// PartLink
		ACarConfig.PartLinking.Enabled = mINI_ReadInteger(CarINI, "PartLink", "Enabled", DefaultCarConfig.PartLinking.Enabled) != 0;

		// Physics
		ACarConfig.Physics.CamberStock = mINI_ReadFloat(CarINI, "Physics", "CamberStock", DefaultCarConfig.Physics.CamberStock);
		ACarConfig.Physics.CamberKit = mINI_ReadFloat(CarINI, "Physics", "CamberKit", DefaultCarConfig.Physics.CamberKit);
		ACarConfig.Physics.CamberCoilOver = mINI_ReadFloat(CarINI, "Physics", "CamberCoilOver", DefaultCarConfig.Physics.CamberCoilOver);

		// Stats
		ACarConfig.Stats.TimingKludgeFactor060 = mINI_ReadFloat(CarINI, "Stats", "TimingKludgeFactor060", DefaultCarConfig.Stats.TimingKludgeFactor060);
		ACarConfig.Stats.TimingKludgeFactor0100 = mINI_ReadFloat(CarINI, "Stats", "TimingKludgeFactor0100", DefaultCarConfig.Stats.TimingKludgeFactor0100);

		// StarGazer
		ACarConfig.StarGazer.Enabled = mINI_ReadInteger(CarINI, "StarGazer", "Enabled", DefaultCarConfig.StarGazer.Enabled);
		ACarConfig.StarGazer.StartingRep = mINI_ReadInteger(CarINI, "StarGazer", "StartingRep", DefaultCarConfig.StarGazer.StartingRep);

		// Textures
		ACarConfig.Textures.HeadlightOn = mINI_ReadInteger(CarINI, "Textures", "HeadlightOn", DefaultCarConfig.Textures.HeadlightOn) != 0;
		ACarConfig.Textures.BrakelightOn = mINI_ReadInteger(CarINI, "Textures", "BrakelightOn", DefaultCarConfig.Textures.BrakelightOn) != 0;
		ACarConfig.Textures.CentreBrakelightOn = mINI_ReadInteger(CarINI, "Textures", "CentreBrakelightOn", DefaultCarConfig.Textures.CentreBrakelightOn) != 0;
		ACarConfig.Textures.ReverseOn = mINI_ReadInteger(CarINI, "Textures", "ReverseOn", DefaultCarConfig.Textures.ReverseOn) != 0;
		ACarConfig.Textures.DamageLights = mINI_ReadInteger(CarINI, "Textures", "DamageLights", DefaultCarConfig.Textures.DamageLights) != 0;
		ACarConfig.Textures.CentreBrake = mINI_ReadInteger(CarINI, "Textures", "CentreBrake", DefaultCarConfig.Textures.CentreBrake) != 0;
		ACarConfig.Textures.Reverse = mINI_ReadInteger(CarINI, "Textures", "Reverse", DefaultCarConfig.Textures.Reverse) != 0;
		ACarConfig.Textures.BrakelightOnfInGame = mINI_ReadInteger(CarINI, "Textures", "BrakelightOnfInGame", DefaultCarConfig.Textures.BrakelightOnfInGame) != 0;
		ACarConfig.Textures.TireInnerMask = mINI_ReadInteger(CarINI, "Textures", "TireInnerMask", DefaultCarConfig.Textures.TireInnerMask) != 0;

		// Category
		ACarConfig.Category.BodyShop = mINI_ReadInteger(CarINI, "Category", "BodyShop", DefaultCarConfig.Category.BodyShop) != 0;
		ACarConfig.Category.Performance = mINI_ReadInteger(CarINI, "Category", "Performance", DefaultCarConfig.Category.Performance) != 0;
		ACarConfig.Category.Paint = mINI_ReadInteger(CarINI, "Category", "Paint", DefaultCarConfig.Category.Paint) != 0;
		ACarConfig.Category.Specialties = mINI_ReadInteger(CarINI, "Category", "Specialties", DefaultCarConfig.Category.Specialties) != 0;

		// BodyShop
		ACarConfig.BodyShop.FrontBumper = mINI_ReadInteger(CarINI, "BodyShop", "FrontBumper", DefaultCarConfig.BodyShop.FrontBumper) != 0;
		ACarConfig.BodyShop.RearBumper = mINI_ReadInteger(CarINI, "BodyShop", "RearBumper", DefaultCarConfig.BodyShop.RearBumper) != 0;
		ACarConfig.BodyShop.Skirt = mINI_ReadInteger(CarINI, "BodyShop", "Skirt", DefaultCarConfig.BodyShop.Skirt) != 0;
		ACarConfig.BodyShop.Fender = mINI_ReadInteger(CarINI, "BodyShop", "Fender", DefaultCarConfig.BodyShop.Fender) != 0;
		ACarConfig.BodyShop.Quarter = mINI_ReadInteger(CarINI, "BodyShop", "Quarter", DefaultCarConfig.BodyShop.Quarter) != 0;
		ACarConfig.BodyShop.Spoiler = mINI_ReadInteger(CarINI, "BodyShop", "Spoiler", DefaultCarConfig.BodyShop.Spoiler) != 0;
		ACarConfig.BodyShop.Hood = mINI_ReadInteger(CarINI, "BodyShop", "Hood", DefaultCarConfig.BodyShop.Hood) != 0;
		ACarConfig.BodyShop.Engine = mINI_ReadInteger(CarINI, "BodyShop", "Engine", DefaultCarConfig.BodyShop.Engine) != 0;
		ACarConfig.BodyShop.Trunk = mINI_ReadInteger(CarINI, "BodyShop", "Trunk", DefaultCarConfig.BodyShop.Trunk) != 0;
		ACarConfig.BodyShop.RoofScoops = mINI_ReadInteger(CarINI, "BodyShop", "RoofScoops", DefaultCarConfig.BodyShop.RoofScoops) != 0;
		ACarConfig.BodyShop.Interior = mINI_ReadInteger(CarINI, "BodyShop", "Interior", DefaultCarConfig.BodyShop.Interior) != 0;
		ACarConfig.BodyShop.Roof = mINI_ReadInteger(CarINI, "BodyShop", "Roof", DefaultCarConfig.BodyShop.Roof) != 0;
		ACarConfig.BodyShop.Tires = mINI_ReadInteger(CarINI, "BodyShop", "Tires", DefaultCarConfig.BodyShop.Tires) != 0;
		ACarConfig.BodyShop.Brakes = mINI_ReadInteger(CarINI, "BodyShop", "Brakes", DefaultCarConfig.BodyShop.Brakes) != 0;
		ACarConfig.BodyShop.Headlights = mINI_ReadInteger(CarINI, "BodyShop", "Headlights", DefaultCarConfig.BodyShop.Headlights) != 0;
		ACarConfig.BodyShop.Taillights = mINI_ReadInteger(CarINI, "BodyShop", "Taillights", DefaultCarConfig.BodyShop.Taillights) != 0;
		ACarConfig.BodyShop.Mirrors = mINI_ReadInteger(CarINI, "BodyShop", "Mirrors", DefaultCarConfig.BodyShop.Mirrors) != 0;
		ACarConfig.BodyShop.Exhaust = mINI_ReadInteger(CarINI, "BodyShop", "Exhaust", DefaultCarConfig.BodyShop.Exhaust) != 0;
		ACarConfig.BodyShop.Rims = mINI_ReadInteger(CarINI, "BodyShop", "Rims", DefaultCarConfig.BodyShop.Rims) != 0;
		ACarConfig.BodyShop.RimsCustom = mINI_ReadInteger(CarINI, "BodyShop", "RimsCustom", DefaultCarConfig.BodyShop.RimsCustom) != 0;
		ACarConfig.BodyShop.CarbonFiber = mINI_ReadInteger(CarINI, "BodyShop", "CarbonFiber", DefaultCarConfig.BodyShop.CarbonFiber) != 0;
		ACarConfig.BodyShop.WideBodyKits = mINI_ReadInteger(CarINI, "BodyShop", "WideBodyKits", DefaultCarConfig.BodyShop.WideBodyKits) != 0;
		ACarConfig.BodyShop.Attachments = mINI_ReadInteger(CarINI, "BodyShop", "Attachments", DefaultCarConfig.BodyShop.Attachments) % 12;
		ACarConfig.BodyShop.Attachment0 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment0", ACarConfig.BodyShop.Attachments > 0) != 0;
		ACarConfig.BodyShop.Attachment1 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment1", ACarConfig.BodyShop.Attachments > 1) != 0;
		ACarConfig.BodyShop.Attachment2 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment2", ACarConfig.BodyShop.Attachments > 2) != 0;
		ACarConfig.BodyShop.Attachment3 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment3", ACarConfig.BodyShop.Attachments > 3) != 0;
		ACarConfig.BodyShop.Attachment4 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment4", ACarConfig.BodyShop.Attachments > 4) != 0;
		ACarConfig.BodyShop.Attachment5 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment5", ACarConfig.BodyShop.Attachments > 5) != 0;
		ACarConfig.BodyShop.Attachment6 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment6", ACarConfig.BodyShop.Attachments > 6) != 0;
		ACarConfig.BodyShop.Attachment7 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment7", ACarConfig.BodyShop.Attachments > 7) != 0;
		ACarConfig.BodyShop.Attachment8 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment8", ACarConfig.BodyShop.Attachments > 8) != 0;
		ACarConfig.BodyShop.Attachment9 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment9", ACarConfig.BodyShop.Attachments > 9) != 0;
		ACarConfig.BodyShop.Attachment10 = mINI_ReadInteger(CarINI, "BodyShop", "Attachment10", ACarConfig.BodyShop.Attachments > 10) != 0;

		// Performance
		ACarConfig.Performance.Engine = mINI_ReadInteger(CarINI, "Performance", "Engine", DefaultCarConfig.Performance.Engine) != 0;
		ACarConfig.Performance.ECU = mINI_ReadInteger(CarINI, "Performance", "ECU", DefaultCarConfig.Performance.ECU) != 0;
		ACarConfig.Performance.Transmission = mINI_ReadInteger(CarINI, "Performance", "Transmission", DefaultCarConfig.Performance.Transmission) != 0;
		ACarConfig.Performance.Chassis = mINI_ReadInteger(CarINI, "Performance", "Chassis", DefaultCarConfig.Performance.Chassis) != 0;
		ACarConfig.Performance.Nitrous = mINI_ReadInteger(CarINI, "Performance", "Nitrous", DefaultCarConfig.Performance.Nitrous) != 0;
		ACarConfig.Performance.Tires = mINI_ReadInteger(CarINI, "Performance", "Tires", DefaultCarConfig.Performance.Tires) != 0;
		ACarConfig.Performance.Brakes = mINI_ReadInteger(CarINI, "Performance", "Brakes", DefaultCarConfig.Performance.Brakes) != 0;
		ACarConfig.Performance.WeightReduction = mINI_ReadInteger(CarINI, "Performance", "WeightReduction", DefaultCarConfig.Performance.WeightReduction) != 0;
		ACarConfig.Performance.Induction = mINI_ReadInteger(CarINI, "Performance", "Induction", DefaultCarConfig.Performance.Induction) != 0;
		ACarConfig.Performance.Aerodynamics = mINI_ReadInteger(CarINI, "Performance", "Aerodynamics", DefaultCarConfig.Performance.Aerodynamics) != 0;
		ACarConfig.Performance.TestDyno = mINI_ReadInteger(CarINI, "Performance", "TestDyno", DefaultCarConfig.Performance.TestDyno) != 0;

		// Paint
		ACarConfig.Paint.Paint = mINI_ReadInteger(CarINI, "Paint", "Paint", DefaultCarConfig.Paint.Paint) != 0;
		ACarConfig.Paint.PaintCustom = mINI_ReadInteger(CarINI, "Paint", "PaintCustom", DefaultCarConfig.Paint.PaintCustom) != 0;
		ACarConfig.Paint.BasePaint = mINI_ReadInteger(CarINI, "Paint", "BasePaint", DefaultCarConfig.Paint.BasePaint) != 0;
		ACarConfig.Paint.SpoilerPaint = mINI_ReadInteger(CarINI, "Paint", "SpoilerPaint", DefaultCarConfig.Paint.SpoilerPaint) != 0;
		ACarConfig.Paint.RoofScoopPaint = mINI_ReadInteger(CarINI, "Paint", "RoofScoopPaint", DefaultCarConfig.Paint.RoofScoopPaint) != 0;
		ACarConfig.Paint.MirrorPaint = mINI_ReadInteger(CarINI, "Paint", "MirrorPaint", DefaultCarConfig.Paint.MirrorPaint) != 0;
		ACarConfig.Paint.RimPaint = mINI_ReadInteger(CarINI, "Paint", "RimPaint", DefaultCarConfig.Paint.RimPaint) != 0;
		ACarConfig.Paint.SpinnerPaint = mINI_ReadInteger(CarINI, "Paint", "SpinnerPaint", DefaultCarConfig.Paint.SpinnerPaint) != 0;
		ACarConfig.Paint.BrakePaint = mINI_ReadInteger(CarINI, "Paint", "BrakePaint", DefaultCarConfig.Paint.BrakePaint) != 0;
		ACarConfig.Paint.EnginePaint = mINI_ReadInteger(CarINI, "Paint", "EnginePaint", DefaultCarConfig.Paint.EnginePaint) != 0;
		ACarConfig.Paint.TrunkPaint = mINI_ReadInteger(CarINI, "Paint", "TrunkPaint", DefaultCarConfig.Paint.TrunkPaint) != 0;
		ACarConfig.Paint.ExhaustPaint = mINI_ReadInteger(CarINI, "Paint", "ExhaustPaint", DefaultCarConfig.Paint.ExhaustPaint) != 0;
		ACarConfig.Paint.Vinyls = mINI_ReadInteger(CarINI, "Paint", "Vinyls", DefaultCarConfig.Paint.Vinyls) != 0;
		ACarConfig.Paint.VinylsCustom = mINI_ReadInteger(CarINI, "Paint", "VinylsCustom", DefaultCarConfig.Paint.VinylsCustom) != 0;
		ACarConfig.Paint.VinylLayers = mINI_ReadInteger(CarINI, "Paint", "VinylLayers", DefaultCarConfig.Paint.VinylLayers) % 5;
		ACarConfig.Paint.Decals = mINI_ReadInteger(CarINI, "Paint", "Decals", DefaultCarConfig.Paint.Decals) != 0;
		ACarConfig.Paint.DecalsWindshield = mINI_ReadInteger(CarINI, "Paint", "DecalsWindshield", DefaultCarConfig.Paint.DecalsWindshield) != 0;
		ACarConfig.Paint.DecalsRearWindow = mINI_ReadInteger(CarINI, "Paint", "DecalsRearWindow", DefaultCarConfig.Paint.DecalsRearWindow) != 0;
		ACarConfig.Paint.DecalsHood = mINI_ReadInteger(CarINI, "Paint", "DecalsHood", DefaultCarConfig.Paint.DecalsHood) != 0;
		ACarConfig.Paint.DecalsLeftDoor = mINI_ReadInteger(CarINI, "Paint", "DecalsLeftDoor", DefaultCarConfig.Paint.DecalsLeftDoor) != 0;
		ACarConfig.Paint.DecalsRightDoor = mINI_ReadInteger(CarINI, "Paint", "DecalsRightDoor", DefaultCarConfig.Paint.DecalsRightDoor) != 0;
		ACarConfig.Paint.DecalsLeftQuarter = mINI_ReadInteger(CarINI, "Paint", "DecalsLeftQuarter", DefaultCarConfig.Paint.DecalsLeftQuarter) != 0;
		ACarConfig.Paint.DecalsRightQuarter = mINI_ReadInteger(CarINI, "Paint", "DecalsRightQuarter", DefaultCarConfig.Paint.DecalsRightQuarter) != 0;

		// Specialties
		ACarConfig.Specialties.CustomGauges = mINI_ReadInteger(CarINI, "Specialties", "CustomGauges", DefaultCarConfig.Specialties.CustomGauges) != 0;
		ACarConfig.Specialties.Neon = mINI_ReadInteger(CarINI, "Specialties", "Neon", DefaultCarConfig.Specialties.Neon) != 0;
		ACarConfig.Specialties.UnderglowNeon = mINI_ReadInteger(CarINI, "Specialties", "UnderglowNeon", DefaultCarConfig.Specialties.UnderglowNeon) != 0;
		ACarConfig.Specialties.EngineNeon = mINI_ReadInteger(CarINI, "Specialties", "EngineNeon", DefaultCarConfig.Specialties.EngineNeon) != 0;
		ACarConfig.Specialties.CabinNeon = mINI_ReadInteger(CarINI, "Specialties", "CabinNeon", DefaultCarConfig.Specialties.CabinNeon) != 0;
		ACarConfig.Specialties.TrunkNeon = mINI_ReadInteger(CarINI, "Specialties", "TrunkNeon", DefaultCarConfig.Specialties.TrunkNeon) != 0;
		ACarConfig.Specialties.WindowTint = mINI_ReadInteger(CarINI, "Specialties", "WindowTint", DefaultCarConfig.Specialties.WindowTint) != 0;
		ACarConfig.Specialties.HeadlightColor = mINI_ReadInteger(CarINI, "Specialties", "HeadlightColor", DefaultCarConfig.Specialties.HeadlightColor) != 0;
		ACarConfig.Specialties.NosPurge = mINI_ReadInteger(CarINI, "Specialties", "NosPurge", DefaultCarConfig.Specialties.NosPurge) != 0;
		ACarConfig.Specialties.ExhaustFlame = mINI_ReadInteger(CarINI, "Specialties", "ExhaustFlame", DefaultCarConfig.Specialties.ExhaustFlame) != 0;
		ACarConfig.Specialties.TireSmoke = mINI_ReadInteger(CarINI, "Specialties", "TireSmoke", DefaultCarConfig.Specialties.TireSmoke) != 0;
		ACarConfig.Specialties.Hydrualics = mINI_ReadInteger(CarINI, "Specialties", "Hydraulics", mINI_ReadInteger(CarINI, "Specialties", "Hydrualics", DefaultCarConfig.Specialties.Hydrualics)) != 0;
		ACarConfig.Specialties.TrunkAudio = mINI_ReadInteger(CarINI, "Specialties", "TrunkAudio", DefaultCarConfig.Specialties.TrunkAudio) != 0;
		ACarConfig.Specialties.Spinners = mINI_ReadInteger(CarINI, "Specialties", "Spinners", DefaultCarConfig.Specialties.Spinners) != 0;
		ACarConfig.Specialties.SplitHoods = mINI_ReadInteger(CarINI, "Specialties", "SplitHoods", DefaultCarConfig.Specialties.SplitHoods) != 0;
		ACarConfig.Specialties.Doors = mINI_ReadInteger(CarINI, "Specialties", "Doors", DefaultCarConfig.Specialties.Doors) != 0;
		ACarConfig.Specialties.LicensePlate = mINI_ReadInteger(CarINI, "Specialties", "LicensePlate", DefaultCarConfig.Specialties.LicensePlate) != 0;
		
		// Icons
		ACarConfig.Icons.CategoryBodyShop = mINI_ReadHash(CarINI, "Icons", "CategoryBodyShop", DefaultCarConfig.Icons.CategoryBodyShop);
		ACarConfig.Icons.CategoryPerformance = mINI_ReadHash(CarINI, "Icons", "CategoryPerformance", DefaultCarConfig.Icons.CategoryPerformance);
		ACarConfig.Icons.CategoryPaint = mINI_ReadHash(CarINI, "Icons", "CategoryPaint", DefaultCarConfig.Icons.CategoryPaint);
		ACarConfig.Icons.CategorySpecialties = mINI_ReadHash(CarINI, "Icons", "CategorySpecialties", DefaultCarConfig.Icons.CategorySpecialties);
		ACarConfig.Icons.BodyShop = mINI_ReadHash(CarINI, "Icons", "BodyShop", DefaultCarConfig.Icons.BodyShop);
		ACarConfig.Icons.Performance = mINI_ReadHash(CarINI, "Icons", "Performance", DefaultCarConfig.Icons.Performance);
		ACarConfig.Icons.Paint = mINI_ReadHash(CarINI, "Icons", "Paint", DefaultCarConfig.Icons.Paint);
		ACarConfig.Icons.Specialties = mINI_ReadHash(CarINI, "Icons", "Specialties", DefaultCarConfig.Icons.Specialties);
		ACarConfig.Icons.BodyShopFrontBumper = mINI_ReadHash(CarINI, "Icons", "BodyShopFrontBumper", DefaultCarConfig.Icons.BodyShopFrontBumper);
		ACarConfig.Icons.BodyShopRearBumper = mINI_ReadHash(CarINI, "Icons", "BodyShopRearBumper", DefaultCarConfig.Icons.BodyShopRearBumper);
		ACarConfig.Icons.BodyShopSkirt = mINI_ReadHash(CarINI, "Icons", "BodyShopSkirt", DefaultCarConfig.Icons.BodyShopSkirt);
		ACarConfig.Icons.BodyShopFender = mINI_ReadHash(CarINI, "Icons", "BodyShopFender", DefaultCarConfig.Icons.BodyShopFender);
		ACarConfig.Icons.BodyShopQuarter = mINI_ReadHash(CarINI, "Icons", "BodyShopQuarter", DefaultCarConfig.Icons.BodyShopQuarter);
		ACarConfig.Icons.BodyShopSpoiler = mINI_ReadHash(CarINI, "Icons", "BodyShopSpoiler", DefaultCarConfig.Icons.BodyShopSpoiler);
		ACarConfig.Icons.BodyShopHood = mINI_ReadHash(CarINI, "Icons", "BodyShopHood", DefaultCarConfig.Icons.BodyShopHood);
		ACarConfig.Icons.BodyShopEngine = mINI_ReadHash(CarINI, "Icons", "BodyShopEngine", DefaultCarConfig.Icons.BodyShopEngine);
		ACarConfig.Icons.BodyShopTrunk = mINI_ReadHash(CarINI, "Icons", "BodyShopTrunk", DefaultCarConfig.Icons.BodyShopTrunk);
		ACarConfig.Icons.BodyShopRoofScoops = mINI_ReadHash(CarINI, "Icons", "BodyShopRoofScoops", DefaultCarConfig.Icons.BodyShopRoofScoops);
		ACarConfig.Icons.BodyShopInterior = mINI_ReadHash(CarINI, "Icons", "BodyShopInterior", DefaultCarConfig.Icons.BodyShopInterior);
		ACarConfig.Icons.BodyShopRoof = mINI_ReadHash(CarINI, "Icons", "BodyShopRoof", DefaultCarConfig.Icons.BodyShopRoof);
		ACarConfig.Icons.BodyShopHeadlights = mINI_ReadHash(CarINI, "Icons", "BodyShopHeadlights", DefaultCarConfig.Icons.BodyShopHeadlights);
		ACarConfig.Icons.BodyShopTaillights = mINI_ReadHash(CarINI, "Icons", "BodyShopTaillights", DefaultCarConfig.Icons.BodyShopTaillights);
		ACarConfig.Icons.BodyShopMirrors = mINI_ReadHash(CarINI, "Icons", "BodyShopMirrors", DefaultCarConfig.Icons.BodyShopMirrors);
		ACarConfig.Icons.BodyShopExhaust = mINI_ReadHash(CarINI, "Icons", "BodyShopExhaust", DefaultCarConfig.Icons.BodyShopExhaust);
		ACarConfig.Icons.BodyShopRims = mINI_ReadHash(CarINI, "Icons", "BodyShopRims", DefaultCarConfig.Icons.BodyShopRims);
		ACarConfig.Icons.BodyShopRimsCustom = mINI_ReadHash(CarINI, "Icons", "BodyShopRimsCustom", DefaultCarConfig.Icons.BodyShopRimsCustom);
		ACarConfig.Icons.BodyShopTires = mINI_ReadHash(CarINI, "Icons", "BodyShopTires", DefaultCarConfig.Icons.BodyShopTires);
		ACarConfig.Icons.BodyShopBrakes = mINI_ReadHash(CarINI, "Icons", "BodyShopBrakes", DefaultCarConfig.Icons.BodyShopBrakes);
		ACarConfig.Icons.BodyShopCarbonFiber = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiber", DefaultCarConfig.Icons.BodyShopCarbonFiber);
		ACarConfig.Icons.BodyShopCarbonFiberHood = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberHood", DefaultCarConfig.Icons.BodyShopCarbonFiberHood);
		ACarConfig.Icons.BodyShopCarbonFiberSpoiler = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberSpoiler", DefaultCarConfig.Icons.BodyShopCarbonFiberSpoiler);
		ACarConfig.Icons.BodyShopCarbonFiberRoofScoop = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberRoofScoop", DefaultCarConfig.Icons.BodyShopCarbonFiberRoofScoop);
		ACarConfig.Icons.BodyShopCarbonFiberMirrors = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberMirrors", DefaultCarConfig.Icons.BodyShopCarbonFiberMirrors);
		ACarConfig.Icons.BodyShopCarbonFiberDoor = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberDoor", DefaultCarConfig.Icons.BodyShopCarbonFiberDoor);
		ACarConfig.Icons.BodyShopCarbonFiberRevertDoor = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberRevertDoor", DefaultCarConfig.Icons.BodyShopCarbonFiberRevertDoor);
		ACarConfig.Icons.BodyShopCarbonFiberTrunk = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberTrunk", DefaultCarConfig.Icons.BodyShopCarbonFiberTrunk);
		ACarConfig.Icons.BodyShopCarbonFiberRevertTrunk = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberRevertTrunk", DefaultCarConfig.Icons.BodyShopCarbonFiberRevertTrunk);
		ACarConfig.Icons.BodyShopCarbonFiberWidebody = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberWidebody", DefaultCarConfig.Icons.BodyShopCarbonFiberWidebody);
		ACarConfig.Icons.BodyShopCarbonFiberRevertWidebody = mINI_ReadHash(CarINI, "Icons", "BodyShopCarbonFiberRevertWidebody", DefaultCarConfig.Icons.BodyShopCarbonFiberRevertWidebody);
		ACarConfig.Icons.BodyShopWideBodyKits = mINI_ReadHash(CarINI, "Icons", "BodyShopWideBodyKits", DefaultCarConfig.Icons.BodyShopWideBodyKits);
		ACarConfig.Icons.BodyShopAttachment0 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment0", DefaultCarConfig.Icons.BodyShopAttachment0);
		ACarConfig.Icons.BodyShopAttachment1 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment1", DefaultCarConfig.Icons.BodyShopAttachment1);
		ACarConfig.Icons.BodyShopAttachment2 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment2", DefaultCarConfig.Icons.BodyShopAttachment2);
		ACarConfig.Icons.BodyShopAttachment3 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment3", DefaultCarConfig.Icons.BodyShopAttachment3);
		ACarConfig.Icons.BodyShopAttachment4 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment4", DefaultCarConfig.Icons.BodyShopAttachment4);
		ACarConfig.Icons.BodyShopAttachment5 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment5", DefaultCarConfig.Icons.BodyShopAttachment5);
		ACarConfig.Icons.BodyShopAttachment6 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment6", DefaultCarConfig.Icons.BodyShopAttachment6);
		ACarConfig.Icons.BodyShopAttachment7 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment7", DefaultCarConfig.Icons.BodyShopAttachment7);
		ACarConfig.Icons.BodyShopAttachment8 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment8", DefaultCarConfig.Icons.BodyShopAttachment8);
		ACarConfig.Icons.BodyShopAttachment9 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment9", DefaultCarConfig.Icons.BodyShopAttachment9);
		ACarConfig.Icons.BodyShopAttachment10 = mINI_ReadHash(CarINI, "Icons", "BodyShopAttachment10", DefaultCarConfig.Icons.BodyShopAttachment10);
		ACarConfig.Icons.PerformanceEngine = mINI_ReadHash(CarINI, "Icons", "PerformanceEngine", DefaultCarConfig.Icons.PerformanceEngine);
		ACarConfig.Icons.PerformanceECU = mINI_ReadHash(CarINI, "Icons", "PerformanceECU", DefaultCarConfig.Icons.PerformanceECU);
		ACarConfig.Icons.PerformanceTransmission = mINI_ReadHash(CarINI, "Icons", "PerformanceTransmission", DefaultCarConfig.Icons.PerformanceTransmission);
		ACarConfig.Icons.PerformanceChassis = mINI_ReadHash(CarINI, "Icons", "PerformanceChassis", DefaultCarConfig.Icons.PerformanceChassis);
		ACarConfig.Icons.PerformanceNitrous = mINI_ReadHash(CarINI, "Icons", "PerformanceNitrous", DefaultCarConfig.Icons.PerformanceNitrous);
		ACarConfig.Icons.PerformanceTires = mINI_ReadHash(CarINI, "Icons", "PerformanceTires", DefaultCarConfig.Icons.PerformanceTires);
		ACarConfig.Icons.PerformanceBrakes = mINI_ReadHash(CarINI, "Icons", "PerformanceBrakes", DefaultCarConfig.Icons.PerformanceBrakes);
		ACarConfig.Icons.PerformanceWeightReduction = mINI_ReadHash(CarINI, "Icons", "PerformanceWeightReduction", DefaultCarConfig.Icons.PerformanceWeightReduction);
		ACarConfig.Icons.PerformanceTurbo = mINI_ReadHash(CarINI, "Icons", "PerformanceTurbo", DefaultCarConfig.Icons.PerformanceTurbo);
		ACarConfig.Icons.PerformanceSupercharger = mINI_ReadHash(CarINI, "Icons", "PerformanceSupercharger", DefaultCarConfig.Icons.PerformanceSupercharger);
		ACarConfig.Icons.PerformanceAerodynamics = mINI_ReadHash(CarINI, "Icons", "PerformanceAerodynamics", DefaultCarConfig.Icons.PerformanceAerodynamics);
		ACarConfig.Icons.PerformanceTestDyno = mINI_ReadHash(CarINI, "Icons", "PerformanceTestDyno", DefaultCarConfig.Icons.PerformanceTestDyno);
		ACarConfig.Icons.PaintPaint = mINI_ReadHash(CarINI, "Icons", "PaintPaint", DefaultCarConfig.Icons.PaintPaint);
		ACarConfig.Icons.PaintBasePaint = mINI_ReadHash(CarINI, "Icons", "PaintBasePaint", DefaultCarConfig.Icons.PaintBasePaint);
		ACarConfig.Icons.PaintSpoilerPaint = mINI_ReadHash(CarINI, "Icons", "PaintSpoilerPaint", DefaultCarConfig.Icons.PaintSpoilerPaint);
		ACarConfig.Icons.PaintRoofScoopPaint = mINI_ReadHash(CarINI, "Icons", "PaintRoofScoopPaint", DefaultCarConfig.Icons.PaintRoofScoopPaint);
		ACarConfig.Icons.PaintMirrorPaint = mINI_ReadHash(CarINI, "Icons", "PaintMirrorPaint", DefaultCarConfig.Icons.PaintMirrorPaint);
		ACarConfig.Icons.PaintRimPaint = mINI_ReadHash(CarINI, "Icons", "PaintRimPaint", DefaultCarConfig.Icons.PaintRimPaint);
		ACarConfig.Icons.PaintSpinnerPaint = mINI_ReadHash(CarINI, "Icons", "PaintSpinnerPaint", DefaultCarConfig.Icons.PaintSpinnerPaint);
		ACarConfig.Icons.PaintBrakePaint = mINI_ReadHash(CarINI, "Icons", "PaintBrakePaint", DefaultCarConfig.Icons.PaintBrakePaint);
		ACarConfig.Icons.PaintEnginePaint = mINI_ReadHash(CarINI, "Icons", "PaintEnginePaint", DefaultCarConfig.Icons.PaintEnginePaint);
		ACarConfig.Icons.PaintTrunkPaint = mINI_ReadHash(CarINI, "Icons", "PaintTrunkPaint", DefaultCarConfig.Icons.PaintTrunkPaint);
		ACarConfig.Icons.PaintExhaustPaint = mINI_ReadHash(CarINI, "Icons", "PaintExhaustPaint", DefaultCarConfig.Icons.PaintExhaustPaint);
		ACarConfig.Icons.PaintVinyls = mINI_ReadHash(CarINI, "Icons", "PaintVinyls", DefaultCarConfig.Icons.PaintVinyls);
		ACarConfig.Icons.PaintVinylsCustom = mINI_ReadHash(CarINI, "Icons", "PaintVinylsCustom", DefaultCarConfig.Icons.PaintVinylsCustom);
		ACarConfig.Icons.PaintDecals = mINI_ReadHash(CarINI, "Icons", "PaintDecals", DefaultCarConfig.Icons.PaintDecals);
		ACarConfig.Icons.PaintDecalsWindshield = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield", DefaultCarConfig.Icons.PaintDecalsWindshield);
		ACarConfig.Icons.PaintDecalsWindshield1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield1", DefaultCarConfig.Icons.PaintDecalsWindshield1);
		ACarConfig.Icons.PaintDecalsWindshield2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield2", DefaultCarConfig.Icons.PaintDecalsWindshield2);
		ACarConfig.Icons.PaintDecalsWindshield3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield3", DefaultCarConfig.Icons.PaintDecalsWindshield3);
		ACarConfig.Icons.PaintDecalsWindshield4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield4", DefaultCarConfig.Icons.PaintDecalsWindshield4);
		ACarConfig.Icons.PaintDecalsWindshield5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield5", DefaultCarConfig.Icons.PaintDecalsWindshield5);
		ACarConfig.Icons.PaintDecalsWindshield6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield6", DefaultCarConfig.Icons.PaintDecalsWindshield6);
		ACarConfig.Icons.PaintDecalsWindshield7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield7", DefaultCarConfig.Icons.PaintDecalsWindshield7);
		ACarConfig.Icons.PaintDecalsWindshield8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsWindshield8", DefaultCarConfig.Icons.PaintDecalsWindshield8);
		ACarConfig.Icons.PaintDecalsRearWindow = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow", DefaultCarConfig.Icons.PaintDecalsRearWindow);
		ACarConfig.Icons.PaintDecalsRearWindow1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow1", DefaultCarConfig.Icons.PaintDecalsRearWindow1);
		ACarConfig.Icons.PaintDecalsRearWindow2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow2", DefaultCarConfig.Icons.PaintDecalsRearWindow2);
		ACarConfig.Icons.PaintDecalsRearWindow3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow3", DefaultCarConfig.Icons.PaintDecalsRearWindow3);
		ACarConfig.Icons.PaintDecalsRearWindow4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow4", DefaultCarConfig.Icons.PaintDecalsRearWindow4);
		ACarConfig.Icons.PaintDecalsRearWindow5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow5", DefaultCarConfig.Icons.PaintDecalsRearWindow5);
		ACarConfig.Icons.PaintDecalsRearWindow6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow6", DefaultCarConfig.Icons.PaintDecalsRearWindow6);
		ACarConfig.Icons.PaintDecalsRearWindow7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow7", DefaultCarConfig.Icons.PaintDecalsRearWindow7);
		ACarConfig.Icons.PaintDecalsRearWindow8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRearWindow8", DefaultCarConfig.Icons.PaintDecalsRearWindow8);
		ACarConfig.Icons.PaintDecalsHood = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHood", DefaultCarConfig.Icons.PaintDecalsHood);
		ACarConfig.Icons.PaintDecalsHoodLayout1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1", DefaultCarConfig.Icons.PaintDecalsHoodLayout1);
		ACarConfig.Icons.PaintDecalsHoodLayout2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2", DefaultCarConfig.Icons.PaintDecalsHoodLayout2);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot1", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot1);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot2", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot2);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot3", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot3);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot4", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot4);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot5", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot5);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot6", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot6);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot7", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot7);
		ACarConfig.Icons.PaintDecalsHoodLayout1Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout1Slot8", DefaultCarConfig.Icons.PaintDecalsHoodLayout1Slot8);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot1", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot1);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot2", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot2);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot3", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot3);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot4", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot4);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot5", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot5);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot6", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot6);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot7", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot7);
		ACarConfig.Icons.PaintDecalsHoodLayout2Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsHoodLayout2Slot8", DefaultCarConfig.Icons.PaintDecalsHoodLayout2Slot8);
		ACarConfig.Icons.PaintDecalsLeftDoor = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor", DefaultCarConfig.Icons.PaintDecalsLeftDoor);
		ACarConfig.Icons.PaintDecalsLeftDoor1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor1", DefaultCarConfig.Icons.PaintDecalsLeftDoor1);
		ACarConfig.Icons.PaintDecalsLeftDoor2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor2", DefaultCarConfig.Icons.PaintDecalsLeftDoor2);
		ACarConfig.Icons.PaintDecalsLeftDoor3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor3", DefaultCarConfig.Icons.PaintDecalsLeftDoor3);
		ACarConfig.Icons.PaintDecalsLeftDoor4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor4", DefaultCarConfig.Icons.PaintDecalsLeftDoor4);
		ACarConfig.Icons.PaintDecalsLeftDoor5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor5", DefaultCarConfig.Icons.PaintDecalsLeftDoor5);
		ACarConfig.Icons.PaintDecalsLeftDoor6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor6", DefaultCarConfig.Icons.PaintDecalsLeftDoor6);
		ACarConfig.Icons.PaintDecalsLeftDoor7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor7", DefaultCarConfig.Icons.PaintDecalsLeftDoor7);
		ACarConfig.Icons.PaintDecalsLeftDoor8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftDoor8", DefaultCarConfig.Icons.PaintDecalsLeftDoor8);
		ACarConfig.Icons.PaintDecalsRightDoor = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor", DefaultCarConfig.Icons.PaintDecalsRightDoor);
		ACarConfig.Icons.PaintDecalsRightDoor1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor1", DefaultCarConfig.Icons.PaintDecalsRightDoor1);
		ACarConfig.Icons.PaintDecalsRightDoor2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor2", DefaultCarConfig.Icons.PaintDecalsRightDoor2);
		ACarConfig.Icons.PaintDecalsRightDoor3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor3", DefaultCarConfig.Icons.PaintDecalsRightDoor3);
		ACarConfig.Icons.PaintDecalsRightDoor4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor4", DefaultCarConfig.Icons.PaintDecalsRightDoor4);
		ACarConfig.Icons.PaintDecalsRightDoor5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor5", DefaultCarConfig.Icons.PaintDecalsRightDoor5);
		ACarConfig.Icons.PaintDecalsRightDoor6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor6", DefaultCarConfig.Icons.PaintDecalsRightDoor6);
		ACarConfig.Icons.PaintDecalsRightDoor7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor7", DefaultCarConfig.Icons.PaintDecalsRightDoor7);
		ACarConfig.Icons.PaintDecalsRightDoor8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightDoor8", DefaultCarConfig.Icons.PaintDecalsRightDoor8);
		ACarConfig.Icons.PaintDecalsLeftQuarter = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarter", DefaultCarConfig.Icons.PaintDecalsLeftQuarter);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot1", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot1);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot2", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot2);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot3", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot3);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot4", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot4);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot5", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot5);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot6", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot6);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot7", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot7);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout1Slot8", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout1Slot8);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot1", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot1);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot2", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot2);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot3", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot3);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot4", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot4);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot5", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot5);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot6", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot6);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot7", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot7);
		ACarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsLeftQuarterLayout2Slot8", DefaultCarConfig.Icons.PaintDecalsLeftQuarterLayout2Slot8);
		ACarConfig.Icons.PaintDecalsRightQuarter = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarter", DefaultCarConfig.Icons.PaintDecalsRightQuarter);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot1", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot1);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot2", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot2);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot3", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot3);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot4", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot4);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot5", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot5);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot6", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot6);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot7", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot7);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout1Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout1Slot8", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout1Slot8);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot1 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot1", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot1);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot2 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot2", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot2);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot3 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot3", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot3);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot4 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot4", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot4);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot5 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot5", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot5);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot6 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot6", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot6);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot7 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot7", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot7);
		ACarConfig.Icons.PaintDecalsRightQuarterLayout2Slot8 = mINI_ReadHash(CarINI, "Icons", "PaintDecalsRightQuarterLayout2Slot8", DefaultCarConfig.Icons.PaintDecalsRightQuarterLayout2Slot8);
		ACarConfig.Icons.PaintInstallSetup = mINI_ReadHash(CarINI, "Icons", "PaintInstallSetup", DefaultCarConfig.Icons.PaintInstallSetup);
		ACarConfig.Icons.PaintPurchaseSetup = mINI_ReadHash(CarINI, "Icons", "PaintPurchaseSetup", DefaultCarConfig.Icons.PaintPurchaseSetup);
		ACarConfig.Icons.SpecialtiesCustomGauges = mINI_ReadHash(CarINI, "Icons", "SpecialtiesCustomGauges", DefaultCarConfig.Icons.SpecialtiesCustomGauges);
		ACarConfig.Icons.SpecialtiesNeon = mINI_ReadHash(CarINI, "Icons", "SpecialtiesNeon", DefaultCarConfig.Icons.SpecialtiesNeon);
		ACarConfig.Icons.SpecialtiesUnderglowNeon = mINI_ReadHash(CarINI, "Icons", "SpecialtiesUnderglowNeon", DefaultCarConfig.Icons.SpecialtiesUnderglowNeon);
		ACarConfig.Icons.SpecialtiesEngineNeon = mINI_ReadHash(CarINI, "Icons", "SpecialtiesEngineNeon", DefaultCarConfig.Icons.SpecialtiesEngineNeon);
		ACarConfig.Icons.SpecialtiesCabinNeon = mINI_ReadHash(CarINI, "Icons", "SpecialtiesCabinNeon", DefaultCarConfig.Icons.SpecialtiesCabinNeon);
		ACarConfig.Icons.SpecialtiesCabinNeonLayout = mINI_ReadHash(CarINI, "Icons", "SpecialtiesCabinNeonLayout", DefaultCarConfig.Icons.SpecialtiesCabinNeonLayout);
		ACarConfig.Icons.SpecialtiesTrunkNeon = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkNeon", DefaultCarConfig.Icons.SpecialtiesTrunkNeon);
		ACarConfig.Icons.SpecialtiesWindowTint = mINI_ReadHash(CarINI, "Icons", "SpecialtiesWindowTint", DefaultCarConfig.Icons.SpecialtiesWindowTint);
		ACarConfig.Icons.SpecialtiesHeadlightColor = mINI_ReadHash(CarINI, "Icons", "SpecialtiesHeadlightColor", DefaultCarConfig.Icons.SpecialtiesHeadlightColor);
		ACarConfig.Icons.SpecialtiesNosPurge = mINI_ReadHash(CarINI, "Icons", "SpecialtiesNosPurge", DefaultCarConfig.Icons.SpecialtiesNosPurge);
		ACarConfig.Icons.SpecialtiesExhaustFlame = mINI_ReadHash(CarINI, "Icons", "SpecialtiesExhaustFlame", DefaultCarConfig.Icons.SpecialtiesExhaustFlame);
		ACarConfig.Icons.SpecialtiesTireSmoke = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTireSmoke", DefaultCarConfig.Icons.SpecialtiesTireSmoke);
		ACarConfig.Icons.SpecialtiesHydraulics = mINI_ReadHash(CarINI, "Icons", "SpecialtiesHydraulics", DefaultCarConfig.Icons.SpecialtiesHydraulics);
		ACarConfig.Icons.SpecialtiesTrunkAudio = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudio", DefaultCarConfig.Icons.SpecialtiesTrunkAudio);
		ACarConfig.Icons.SpecialtiesTrunkAudioLayout = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioLayout", DefaultCarConfig.Icons.SpecialtiesTrunkAudioLayout);
		ACarConfig.Icons.SpecialtiesTrunkAudioComponents = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioComponents", DefaultCarConfig.Icons.SpecialtiesTrunkAudioComponents);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot1 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot1", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot1);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot2 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot2", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot2);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot3 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot3", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot3);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot4 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot4", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot4);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot5 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot5", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot5);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot6 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot6", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot6);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot7 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot7", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot7);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot8 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot8", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot8);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot9 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot9", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot9);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot10 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot10", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot10);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot11 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot11", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot11);
		ACarConfig.Icons.SpecialtiesTrunkAudioSlot12 = mINI_ReadHash(CarINI, "Icons", "SpecialtiesTrunkAudioSlot12", DefaultCarConfig.Icons.SpecialtiesTrunkAudioSlot12);
		ACarConfig.Icons.SpecialtiesSpinners = mINI_ReadHash(CarINI, "Icons", "SpecialtiesSpinners", DefaultCarConfig.Icons.SpecialtiesSpinners);
		ACarConfig.Icons.SpecialtiesSplitHoods = mINI_ReadHash(CarINI, "Icons", "SpecialtiesSplitHoods", DefaultCarConfig.Icons.SpecialtiesSplitHoods);
		ACarConfig.Icons.SpecialtiesDoors = mINI_ReadHash(CarINI, "Icons", "SpecialtiesDoors", DefaultCarConfig.Icons.SpecialtiesDoors);
		ACarConfig.Icons.SpecialtiesLicensePlate = mINI_ReadHash(CarINI, "Icons", "SpecialtiesLicensePlate", DefaultCarConfig.Icons.SpecialtiesLicensePlate);
		ACarConfig.Icons.PerformanceEngineLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceEngineLevel1", DefaultCarConfig.Icons.PerformanceEngineLevel1);
		ACarConfig.Icons.PerformanceEngineLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceEngineLevel2", DefaultCarConfig.Icons.PerformanceEngineLevel2);
		ACarConfig.Icons.PerformanceEngineLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceEngineLevel3", DefaultCarConfig.Icons.PerformanceEngineLevel3);
		ACarConfig.Icons.PerformanceECULevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceECULevel1", DefaultCarConfig.Icons.PerformanceECULevel1);
		ACarConfig.Icons.PerformanceECULevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceECULevel2", DefaultCarConfig.Icons.PerformanceECULevel2);
		ACarConfig.Icons.PerformanceECULevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceECULevel3", DefaultCarConfig.Icons.PerformanceECULevel3);
		ACarConfig.Icons.PerformanceTransmissionLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceTransmissionLevel1", DefaultCarConfig.Icons.PerformanceTransmissionLevel1);
		ACarConfig.Icons.PerformanceTransmissionLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceTransmissionLevel2", DefaultCarConfig.Icons.PerformanceTransmissionLevel2);
		ACarConfig.Icons.PerformanceTransmissionLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceTransmissionLevel3", DefaultCarConfig.Icons.PerformanceTransmissionLevel3);
		ACarConfig.Icons.PerformanceChassisLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceChassisLevel1", DefaultCarConfig.Icons.PerformanceChassisLevel1);
		ACarConfig.Icons.PerformanceChassisLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceChassisLevel2", DefaultCarConfig.Icons.PerformanceChassisLevel2);
		ACarConfig.Icons.PerformanceChassisLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceChassisLevel3", DefaultCarConfig.Icons.PerformanceChassisLevel3);
		ACarConfig.Icons.PerformanceNitrousLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceNitrousLevel1", DefaultCarConfig.Icons.PerformanceNitrousLevel1);
		ACarConfig.Icons.PerformanceNitrousLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceNitrousLevel2", DefaultCarConfig.Icons.PerformanceNitrousLevel2);
		ACarConfig.Icons.PerformanceNitrousLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceNitrousLevel3", DefaultCarConfig.Icons.PerformanceNitrousLevel3);
		ACarConfig.Icons.PerformanceTiresLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceTiresLevel1", DefaultCarConfig.Icons.PerformanceTiresLevel1);
		ACarConfig.Icons.PerformanceTiresLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceTiresLevel2", DefaultCarConfig.Icons.PerformanceTiresLevel2);
		ACarConfig.Icons.PerformanceTiresLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceTiresLevel3", DefaultCarConfig.Icons.PerformanceTiresLevel3);
		ACarConfig.Icons.PerformanceBrakesLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceBrakesLevel1", DefaultCarConfig.Icons.PerformanceBrakesLevel1);
		ACarConfig.Icons.PerformanceBrakesLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceBrakesLevel2", DefaultCarConfig.Icons.PerformanceBrakesLevel2);
		ACarConfig.Icons.PerformanceBrakesLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceBrakesLevel3", DefaultCarConfig.Icons.PerformanceBrakesLevel3);
		ACarConfig.Icons.PerformanceWeightReductionLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceWeightReductionLevel1", DefaultCarConfig.Icons.PerformanceWeightReductionLevel1);
		ACarConfig.Icons.PerformanceWeightReductionLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceWeightReductionLevel2", DefaultCarConfig.Icons.PerformanceWeightReductionLevel2);
		ACarConfig.Icons.PerformanceWeightReductionLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceWeightReductionLevel3", DefaultCarConfig.Icons.PerformanceWeightReductionLevel3);
		ACarConfig.Icons.PerformanceTurboLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceTurboLevel1", DefaultCarConfig.Icons.PerformanceTurboLevel1);
		ACarConfig.Icons.PerformanceTurboLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceTurboLevel2", DefaultCarConfig.Icons.PerformanceTurboLevel2);
		ACarConfig.Icons.PerformanceTurboLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceTurboLevel3", DefaultCarConfig.Icons.PerformanceTurboLevel3);
		ACarConfig.Icons.PerformanceSuperchargerLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceSuperchargerLevel1", DefaultCarConfig.Icons.PerformanceSuperchargerLevel1);
		ACarConfig.Icons.PerformanceSuperchargerLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceSuperchargerLevel2", DefaultCarConfig.Icons.PerformanceSuperchargerLevel2);
		ACarConfig.Icons.PerformanceSuperchargerLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceSuperchargerLevel3", DefaultCarConfig.Icons.PerformanceSuperchargerLevel3);
		ACarConfig.Icons.PerformanceAerodynamicsLevel1 = mINI_ReadHash(CarINI, "Icons", "PerformanceAerodynamicsLevel1", DefaultCarConfig.Icons.PerformanceAerodynamicsLevel1);
		ACarConfig.Icons.PerformanceAerodynamicsLevel2 = mINI_ReadHash(CarINI, "Icons", "PerformanceAerodynamicsLevel2", DefaultCarConfig.Icons.PerformanceAerodynamicsLevel2);
		ACarConfig.Icons.PerformanceAerodynamicsLevel3 = mINI_ReadHash(CarINI, "Icons", "PerformanceAerodynamicsLevel3", DefaultCarConfig.Icons.PerformanceAerodynamicsLevel3);

		// Names
		ACarConfig.Names.CategoryBodyShop = mINI_ReadHash(CarINI, "Names", "CategoryBodyShop", DefaultCarConfig.Names.CategoryBodyShop);
		ACarConfig.Names.CategoryPerformance = mINI_ReadHash(CarINI, "Names", "CategoryPerformance", DefaultCarConfig.Names.CategoryPerformance);
		ACarConfig.Names.CategoryPaint = mINI_ReadHash(CarINI, "Names", "CategoryPaint", DefaultCarConfig.Names.CategoryPaint);
		ACarConfig.Names.CategorySpecialties = mINI_ReadHash(CarINI, "Names", "CategorySpecialties", DefaultCarConfig.Names.CategorySpecialties);
		ACarConfig.Names.BodyShop = mINI_ReadHash(CarINI, "Names", "BodyShop", DefaultCarConfig.Names.BodyShop);
		ACarConfig.Names.Performance = mINI_ReadHash(CarINI, "Names", "Performance", DefaultCarConfig.Names.Performance);
		ACarConfig.Names.Paint = mINI_ReadHash(CarINI, "Names", "Paint", DefaultCarConfig.Names.Paint);
		ACarConfig.Names.Specialties = mINI_ReadHash(CarINI, "Names", "Specialties", DefaultCarConfig.Names.Specialties);
		ACarConfig.Names.BodyShopFrontBumper = mINI_ReadHash(CarINI, "Names", "BodyShopFrontBumper", DefaultCarConfig.Names.BodyShopFrontBumper);
		ACarConfig.Names.BodyShopRearBumper = mINI_ReadHash(CarINI, "Names", "BodyShopRearBumper", DefaultCarConfig.Names.BodyShopRearBumper);
		ACarConfig.Names.BodyShopSkirt = mINI_ReadHash(CarINI, "Names", "BodyShopSkirt", DefaultCarConfig.Names.BodyShopSkirt);
		ACarConfig.Names.BodyShopFender = mINI_ReadHash(CarINI, "Names", "BodyShopFender", DefaultCarConfig.Names.BodyShopFender);
		ACarConfig.Names.BodyShopQuarter = mINI_ReadHash(CarINI, "Names", "BodyShopQuarter", DefaultCarConfig.Names.BodyShopQuarter);
		ACarConfig.Names.BodyShopSpoiler = mINI_ReadHash(CarINI, "Names", "BodyShopSpoiler", DefaultCarConfig.Names.BodyShopSpoiler);
		ACarConfig.Names.BodyShopHood = mINI_ReadHash(CarINI, "Names", "BodyShopHood", DefaultCarConfig.Names.BodyShopHood);
		ACarConfig.Names.BodyShopEngine = mINI_ReadHash(CarINI, "Names", "BodyShopEngine", DefaultCarConfig.Names.BodyShopEngine);
		ACarConfig.Names.BodyShopTrunk = mINI_ReadHash(CarINI, "Names", "BodyShopTrunk", DefaultCarConfig.Names.BodyShopTrunk);
		ACarConfig.Names.BodyShopRoofScoops = mINI_ReadHash(CarINI, "Names", "BodyShopRoofScoops", DefaultCarConfig.Names.BodyShopRoofScoops);
		ACarConfig.Names.BodyShopInterior = mINI_ReadHash(CarINI, "Names", "BodyShopInterior", DefaultCarConfig.Names.BodyShopInterior);
		ACarConfig.Names.BodyShopRoof = mINI_ReadHash(CarINI, "Names", "BodyShopRoof", DefaultCarConfig.Names.BodyShopRoof);
		ACarConfig.Names.BodyShopHeadlights = mINI_ReadHash(CarINI, "Names", "BodyShopHeadlights", DefaultCarConfig.Names.BodyShopHeadlights);
		ACarConfig.Names.BodyShopTaillights = mINI_ReadHash(CarINI, "Names", "BodyShopTaillights", DefaultCarConfig.Names.BodyShopTaillights);
		ACarConfig.Names.BodyShopMirrors = mINI_ReadHash(CarINI, "Names", "BodyShopMirrors", DefaultCarConfig.Names.BodyShopMirrors);
		ACarConfig.Names.BodyShopExhaust = mINI_ReadHash(CarINI, "Names", "BodyShopExhaust", DefaultCarConfig.Names.BodyShopExhaust);
		ACarConfig.Names.BodyShopRims = mINI_ReadHash(CarINI, "Names", "BodyShopRims", DefaultCarConfig.Names.BodyShopRims);
		ACarConfig.Names.BodyShopRimsCustom = mINI_ReadHash(CarINI, "Names", "BodyShopRimsCustom", DefaultCarConfig.Names.BodyShopRimsCustom);
		ACarConfig.Names.BodyShopTires = mINI_ReadHash(CarINI, "Names", "BodyShopTires", DefaultCarConfig.Names.BodyShopTires);
		ACarConfig.Names.BodyShopBrakes = mINI_ReadHash(CarINI, "Names", "BodyShopBrakes", DefaultCarConfig.Names.BodyShopBrakes);
		ACarConfig.Names.BodyShopCarbonFiber = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiber", DefaultCarConfig.Names.BodyShopCarbonFiber);
		ACarConfig.Names.BodyShopCarbonFiberHood = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberHood", DefaultCarConfig.Names.BodyShopCarbonFiberHood);
		ACarConfig.Names.BodyShopCarbonFiberSpoiler = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberSpoiler", DefaultCarConfig.Names.BodyShopCarbonFiberSpoiler);
		ACarConfig.Names.BodyShopCarbonFiberRoofScoop = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberRoofScoop", DefaultCarConfig.Names.BodyShopCarbonFiberRoofScoop);
		ACarConfig.Names.BodyShopCarbonFiberMirrors = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberMirrors", DefaultCarConfig.Names.BodyShopCarbonFiberMirrors);
		ACarConfig.Names.BodyShopCarbonFiberDoor = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberDoor", DefaultCarConfig.Names.BodyShopCarbonFiberDoor);
		ACarConfig.Names.BodyShopCarbonFiberRevertDoor = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberRevertDoor", DefaultCarConfig.Names.BodyShopCarbonFiberRevertDoor);
		ACarConfig.Names.BodyShopCarbonFiberTrunk = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberTrunk", DefaultCarConfig.Names.BodyShopCarbonFiberTrunk);
		ACarConfig.Names.BodyShopCarbonFiberRevertTrunk = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberRevertTrunk", DefaultCarConfig.Names.BodyShopCarbonFiberRevertTrunk);
		ACarConfig.Names.BodyShopCarbonFiberWidebody = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberWidebody", DefaultCarConfig.Names.BodyShopCarbonFiberWidebody);
		ACarConfig.Names.BodyShopCarbonFiberRevertWidebody = mINI_ReadHash(CarINI, "Names", "BodyShopCarbonFiberRevertWidebody", DefaultCarConfig.Names.BodyShopCarbonFiberRevertWidebody);
		ACarConfig.Names.BodyShopWideBodyKits = mINI_ReadHash(CarINI, "Names", "BodyShopWideBodyKits", DefaultCarConfig.Names.BodyShopWideBodyKits);
		ACarConfig.Names.BodyShopAttachment0 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment0", DefaultCarConfig.Names.BodyShopAttachment0);
		ACarConfig.Names.BodyShopAttachment1 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment1", DefaultCarConfig.Names.BodyShopAttachment1);
		ACarConfig.Names.BodyShopAttachment2 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment2", DefaultCarConfig.Names.BodyShopAttachment2);
		ACarConfig.Names.BodyShopAttachment3 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment3", DefaultCarConfig.Names.BodyShopAttachment3);
		ACarConfig.Names.BodyShopAttachment4 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment4", DefaultCarConfig.Names.BodyShopAttachment4);
		ACarConfig.Names.BodyShopAttachment5 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment5", DefaultCarConfig.Names.BodyShopAttachment5);
		ACarConfig.Names.BodyShopAttachment6 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment6", DefaultCarConfig.Names.BodyShopAttachment6);
		ACarConfig.Names.BodyShopAttachment7 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment7", DefaultCarConfig.Names.BodyShopAttachment7);
		ACarConfig.Names.BodyShopAttachment8 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment8", DefaultCarConfig.Names.BodyShopAttachment8);
		ACarConfig.Names.BodyShopAttachment9 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment9", DefaultCarConfig.Names.BodyShopAttachment9);
		ACarConfig.Names.BodyShopAttachment10 = mINI_ReadHash(CarINI, "Names", "BodyShopAttachment10", DefaultCarConfig.Names.BodyShopAttachment10);
		ACarConfig.Names.PerformanceEngine = mINI_ReadHash(CarINI, "Names", "PerformanceEngine", DefaultCarConfig.Names.PerformanceEngine);
		ACarConfig.Names.PerformanceECU = mINI_ReadHash(CarINI, "Names", "PerformanceECU", DefaultCarConfig.Names.PerformanceECU);
		ACarConfig.Names.PerformanceTransmission = mINI_ReadHash(CarINI, "Names", "PerformanceTransmission", DefaultCarConfig.Names.PerformanceTransmission);
		ACarConfig.Names.PerformanceChassis = mINI_ReadHash(CarINI, "Names", "PerformanceChassis", DefaultCarConfig.Names.PerformanceChassis);
		ACarConfig.Names.PerformanceNitrous = mINI_ReadHash(CarINI, "Names", "PerformanceNitrous", DefaultCarConfig.Names.PerformanceNitrous);
		ACarConfig.Names.PerformanceTires = mINI_ReadHash(CarINI, "Names", "PerformanceTires", DefaultCarConfig.Names.PerformanceTires);
		ACarConfig.Names.PerformanceBrakes = mINI_ReadHash(CarINI, "Names", "PerformanceBrakes", DefaultCarConfig.Names.PerformanceBrakes);
		ACarConfig.Names.PerformanceWeightReduction = mINI_ReadHash(CarINI, "Names", "PerformanceWeightReduction", DefaultCarConfig.Names.PerformanceWeightReduction);
		ACarConfig.Names.PerformanceTurbo = mINI_ReadHash(CarINI, "Names", "PerformanceTurbo", DefaultCarConfig.Names.PerformanceTurbo);
		ACarConfig.Names.PerformanceSupercharger = mINI_ReadHash(CarINI, "Names", "PerformanceSupercharger", DefaultCarConfig.Names.PerformanceSupercharger);
		ACarConfig.Names.PerformanceAerodynamics = mINI_ReadHash(CarINI, "Names", "PerformanceAerodynamics", DefaultCarConfig.Names.PerformanceAerodynamics);
		ACarConfig.Names.PerformanceTestDyno = mINI_ReadHash(CarINI, "Names", "PerformanceTestDyno", DefaultCarConfig.Names.PerformanceTestDyno);
		ACarConfig.Names.PaintPaint = mINI_ReadHash(CarINI, "Names", "PaintPaint", DefaultCarConfig.Names.PaintPaint);
		ACarConfig.Names.PaintPaintCustom = mINI_ReadHash(CarINI, "Names", "PaintPaintCustom", DefaultCarConfig.Names.PaintPaintCustom);
		ACarConfig.Names.PaintBasePaint = mINI_ReadHash(CarINI, "Names", "PaintBasePaint", DefaultCarConfig.Names.PaintBasePaint);
		ACarConfig.Names.PaintSpoilerPaint = mINI_ReadHash(CarINI, "Names", "PaintSpoilerPaint", DefaultCarConfig.Names.PaintSpoilerPaint);
		ACarConfig.Names.PaintRoofScoopPaint = mINI_ReadHash(CarINI, "Names", "PaintRoofScoopPaint", DefaultCarConfig.Names.PaintRoofScoopPaint);
		ACarConfig.Names.PaintMirrorPaint = mINI_ReadHash(CarINI, "Names", "PaintMirrorPaint", DefaultCarConfig.Names.PaintMirrorPaint);
		ACarConfig.Names.PaintRimPaint = mINI_ReadHash(CarINI, "Names", "PaintRimPaint", DefaultCarConfig.Names.PaintRimPaint);
		ACarConfig.Names.PaintSpinnerPaint = mINI_ReadHash(CarINI, "Names", "PaintSpinnerPaint", DefaultCarConfig.Names.PaintSpinnerPaint);
		ACarConfig.Names.PaintBrakePaint = mINI_ReadHash(CarINI, "Names", "PaintBrakePaint", DefaultCarConfig.Names.PaintBrakePaint);
		ACarConfig.Names.PaintEnginePaint = mINI_ReadHash(CarINI, "Names", "PaintEnginePaint", DefaultCarConfig.Names.PaintEnginePaint);
		ACarConfig.Names.PaintTrunkPaint = mINI_ReadHash(CarINI, "Names", "PaintTrunkPaint", DefaultCarConfig.Names.PaintTrunkPaint);
		ACarConfig.Names.PaintExhaustPaint = mINI_ReadHash(CarINI, "Names", "PaintExhaustPaint", DefaultCarConfig.Names.PaintExhaustPaint);
		ACarConfig.Names.PaintVinyls = mINI_ReadHash(CarINI, "Names", "PaintVinyls", DefaultCarConfig.Names.PaintVinyls);
		ACarConfig.Names.PaintVinylsCustom = mINI_ReadHash(CarINI, "Names", "PaintVinylsCustom", DefaultCarConfig.Names.PaintVinylsCustom);
		ACarConfig.Names.PaintDecals = mINI_ReadHash(CarINI, "Names", "PaintDecals", DefaultCarConfig.Names.PaintDecals);
		ACarConfig.Names.PaintDecalsWindshield = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield", DefaultCarConfig.Names.PaintDecalsWindshield);
		ACarConfig.Names.PaintDecalsWindshield1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield1", DefaultCarConfig.Names.PaintDecalsWindshield1);
		ACarConfig.Names.PaintDecalsWindshield2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield2", DefaultCarConfig.Names.PaintDecalsWindshield2);
		ACarConfig.Names.PaintDecalsWindshield3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield3", DefaultCarConfig.Names.PaintDecalsWindshield3);
		ACarConfig.Names.PaintDecalsWindshield4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield4", DefaultCarConfig.Names.PaintDecalsWindshield4);
		ACarConfig.Names.PaintDecalsWindshield5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield5", DefaultCarConfig.Names.PaintDecalsWindshield5);
		ACarConfig.Names.PaintDecalsWindshield6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield6", DefaultCarConfig.Names.PaintDecalsWindshield6);
		ACarConfig.Names.PaintDecalsWindshield7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield7", DefaultCarConfig.Names.PaintDecalsWindshield7);
		ACarConfig.Names.PaintDecalsWindshield8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsWindshield8", DefaultCarConfig.Names.PaintDecalsWindshield8);
		ACarConfig.Names.PaintDecalsRearWindow = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow", DefaultCarConfig.Names.PaintDecalsRearWindow);
		ACarConfig.Names.PaintDecalsRearWindow1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow1", DefaultCarConfig.Names.PaintDecalsRearWindow1);
		ACarConfig.Names.PaintDecalsRearWindow2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow2", DefaultCarConfig.Names.PaintDecalsRearWindow2);
		ACarConfig.Names.PaintDecalsRearWindow3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow3", DefaultCarConfig.Names.PaintDecalsRearWindow3);
		ACarConfig.Names.PaintDecalsRearWindow4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow4", DefaultCarConfig.Names.PaintDecalsRearWindow4);
		ACarConfig.Names.PaintDecalsRearWindow5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow5", DefaultCarConfig.Names.PaintDecalsRearWindow5);
		ACarConfig.Names.PaintDecalsRearWindow6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow6", DefaultCarConfig.Names.PaintDecalsRearWindow6);
		ACarConfig.Names.PaintDecalsRearWindow7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow7", DefaultCarConfig.Names.PaintDecalsRearWindow7);
		ACarConfig.Names.PaintDecalsRearWindow8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRearWindow8", DefaultCarConfig.Names.PaintDecalsRearWindow8);
		ACarConfig.Names.PaintDecalsHood = mINI_ReadHash(CarINI, "Names", "PaintDecalsHood", DefaultCarConfig.Names.PaintDecalsHood);
		ACarConfig.Names.PaintDecalsHoodLayout1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1", DefaultCarConfig.Names.PaintDecalsHoodLayout1);
		ACarConfig.Names.PaintDecalsHoodLayout2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2", DefaultCarConfig.Names.PaintDecalsHoodLayout2);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot1", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot1);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot2", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot2);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot3", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot3);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot4", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot4);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot5", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot5);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot6", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot6);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot7", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot7);
		ACarConfig.Names.PaintDecalsHoodLayout1Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout1Slot8", DefaultCarConfig.Names.PaintDecalsHoodLayout1Slot8);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot1", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot1);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot2", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot2);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot3", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot3);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot4", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot4);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot5", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot5);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot6", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot6);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot7", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot7);
		ACarConfig.Names.PaintDecalsHoodLayout2Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsHoodLayout2Slot8", DefaultCarConfig.Names.PaintDecalsHoodLayout2Slot8);
		ACarConfig.Names.PaintDecalsLeftDoor = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor", DefaultCarConfig.Names.PaintDecalsLeftDoor);
		ACarConfig.Names.PaintDecalsLeftDoor1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor1", DefaultCarConfig.Names.PaintDecalsLeftDoor1);
		ACarConfig.Names.PaintDecalsLeftDoor2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor2", DefaultCarConfig.Names.PaintDecalsLeftDoor2);
		ACarConfig.Names.PaintDecalsLeftDoor3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor3", DefaultCarConfig.Names.PaintDecalsLeftDoor3);
		ACarConfig.Names.PaintDecalsLeftDoor4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor4", DefaultCarConfig.Names.PaintDecalsLeftDoor4);
		ACarConfig.Names.PaintDecalsLeftDoor5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor5", DefaultCarConfig.Names.PaintDecalsLeftDoor5);
		ACarConfig.Names.PaintDecalsLeftDoor6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor6", DefaultCarConfig.Names.PaintDecalsLeftDoor6);
		ACarConfig.Names.PaintDecalsLeftDoor7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor7", DefaultCarConfig.Names.PaintDecalsLeftDoor7);
		ACarConfig.Names.PaintDecalsLeftDoor8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftDoor8", DefaultCarConfig.Names.PaintDecalsLeftDoor8);
		ACarConfig.Names.PaintDecalsRightDoor = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor", DefaultCarConfig.Names.PaintDecalsRightDoor);
		ACarConfig.Names.PaintDecalsRightDoor1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor1", DefaultCarConfig.Names.PaintDecalsRightDoor1);
		ACarConfig.Names.PaintDecalsRightDoor2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor2", DefaultCarConfig.Names.PaintDecalsRightDoor2);
		ACarConfig.Names.PaintDecalsRightDoor3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor3", DefaultCarConfig.Names.PaintDecalsRightDoor3);
		ACarConfig.Names.PaintDecalsRightDoor4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor4", DefaultCarConfig.Names.PaintDecalsRightDoor4);
		ACarConfig.Names.PaintDecalsRightDoor5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor5", DefaultCarConfig.Names.PaintDecalsRightDoor5);
		ACarConfig.Names.PaintDecalsRightDoor6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor6", DefaultCarConfig.Names.PaintDecalsRightDoor6);
		ACarConfig.Names.PaintDecalsRightDoor7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor7", DefaultCarConfig.Names.PaintDecalsRightDoor7);
		ACarConfig.Names.PaintDecalsRightDoor8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightDoor8", DefaultCarConfig.Names.PaintDecalsRightDoor8);
		ACarConfig.Names.PaintDecalsLeftQuarter = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarter", DefaultCarConfig.Names.PaintDecalsLeftQuarter);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot1", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot1);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot2", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot2);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot3", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot3);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot4", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot4);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot5", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot5);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot6", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot6);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot7", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot7);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout1Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout1Slot8", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout1Slot8);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot1", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot1);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot2", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot2);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot3", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot3);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot4", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot4);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot5", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot5);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot6", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot6);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot7", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot7);
		ACarConfig.Names.PaintDecalsLeftQuarterLayout2Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsLeftQuarterLayout2Slot8", DefaultCarConfig.Names.PaintDecalsLeftQuarterLayout2Slot8);
		ACarConfig.Names.PaintDecalsRightQuarter = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarter", DefaultCarConfig.Names.PaintDecalsRightQuarter);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot1", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot1);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot2", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot2);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot3", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot3);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot4", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot4);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot5", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot5);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot6", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot6);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot7", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot7);
		ACarConfig.Names.PaintDecalsRightQuarterLayout1Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout1Slot8", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout1Slot8);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot1 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot1", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot1);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot2 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot2", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot2);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot3 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot3", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot3);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot4 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot4", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot4);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot5 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot5", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot5);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot6 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot6", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot6);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot7 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot7", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot7);
		ACarConfig.Names.PaintDecalsRightQuarterLayout2Slot8 = mINI_ReadHash(CarINI, "Names", "PaintDecalsRightQuarterLayout2Slot8", DefaultCarConfig.Names.PaintDecalsRightQuarterLayout2Slot8);
		ACarConfig.Names.PaintInstallSetup = mINI_ReadHash(CarINI, "Names", "PaintInstallSetup", DefaultCarConfig.Names.PaintInstallSetup);
		ACarConfig.Names.PaintPurchaseSetup = mINI_ReadHash(CarINI, "Names", "PaintPurchaseSetup", DefaultCarConfig.Names.PaintPurchaseSetup);
		ACarConfig.Names.SpecialtiesCustomGauges = mINI_ReadHash(CarINI, "Names", "SpecialtiesCustomGauges", DefaultCarConfig.Names.SpecialtiesCustomGauges);
		ACarConfig.Names.SpecialtiesNeon = mINI_ReadHash(CarINI, "Names", "SpecialtiesNeon", DefaultCarConfig.Names.SpecialtiesNeon);
		ACarConfig.Names.SpecialtiesUnderglowNeon = mINI_ReadHash(CarINI, "Names", "SpecialtiesUnderglowNeon", DefaultCarConfig.Names.SpecialtiesUnderglowNeon);
		ACarConfig.Names.SpecialtiesEngineNeon = mINI_ReadHash(CarINI, "Names", "SpecialtiesEngineNeon", DefaultCarConfig.Names.SpecialtiesEngineNeon);
		ACarConfig.Names.SpecialtiesCabinNeon = mINI_ReadHash(CarINI, "Names", "SpecialtiesCabinNeon", DefaultCarConfig.Names.SpecialtiesCabinNeon);
		ACarConfig.Names.SpecialtiesCabinNeonLayout = mINI_ReadHash(CarINI, "Names", "SpecialtiesCabinNeonLayout", DefaultCarConfig.Names.SpecialtiesCabinNeonLayout);
		ACarConfig.Names.SpecialtiesTrunkNeon = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkNeon", DefaultCarConfig.Names.SpecialtiesTrunkNeon);
		ACarConfig.Names.SpecialtiesWindowTint = mINI_ReadHash(CarINI, "Names", "SpecialtiesWindowTint", DefaultCarConfig.Names.SpecialtiesWindowTint);
		ACarConfig.Names.SpecialtiesHeadlightColor = mINI_ReadHash(CarINI, "Names", "SpecialtiesHeadlightColor", DefaultCarConfig.Names.SpecialtiesHeadlightColor);
		ACarConfig.Names.SpecialtiesNosPurge = mINI_ReadHash(CarINI, "Names", "SpecialtiesNosPurge", DefaultCarConfig.Names.SpecialtiesNosPurge);
		ACarConfig.Names.SpecialtiesExhaustFlame = mINI_ReadHash(CarINI, "Names", "SpecialtiesExhaustFlame", DefaultCarConfig.Names.SpecialtiesExhaustFlame);
		ACarConfig.Names.SpecialtiesTireSmoke = mINI_ReadHash(CarINI, "Names", "SpecialtiesTireSmoke", DefaultCarConfig.Names.SpecialtiesTireSmoke);
		ACarConfig.Names.SpecialtiesHydraulics = mINI_ReadHash(CarINI, "Names", "SpecialtiesHydraulics", DefaultCarConfig.Names.SpecialtiesHydraulics);
		ACarConfig.Names.SpecialtiesTrunkAudio = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudio", DefaultCarConfig.Names.SpecialtiesTrunkAudio);
		ACarConfig.Names.SpecialtiesTrunkAudioLayout = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioLayout", DefaultCarConfig.Names.SpecialtiesTrunkAudioLayout);
		ACarConfig.Names.SpecialtiesTrunkAudioComponents = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioComponents", DefaultCarConfig.Names.SpecialtiesTrunkAudioComponents);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot1 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot1", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot1);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot2 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot2", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot2);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot3 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot3", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot3);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot4 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot4", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot4);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot5 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot5", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot5);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot6 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot6", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot6);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot7 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot7", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot7);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot8 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot8", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot8);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot9 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot9", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot9);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot10 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot10", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot10);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot11 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot11", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot11);
		ACarConfig.Names.SpecialtiesTrunkAudioSlot12 = mINI_ReadHash(CarINI, "Names", "SpecialtiesTrunkAudioSlot12", DefaultCarConfig.Names.SpecialtiesTrunkAudioSlot12);
		ACarConfig.Names.SpecialtiesSpinners = mINI_ReadHash(CarINI, "Names", "SpecialtiesSpinners", DefaultCarConfig.Names.SpecialtiesSpinners);
		ACarConfig.Names.SpecialtiesSplitHoods = mINI_ReadHash(CarINI, "Names", "SpecialtiesSplitHoods", DefaultCarConfig.Names.SpecialtiesSplitHoods);
		ACarConfig.Names.SpecialtiesDoors = mINI_ReadHash(CarINI, "Names", "SpecialtiesDoors", DefaultCarConfig.Names.SpecialtiesDoors);
		ACarConfig.Names.SpecialtiesLicensePlate = mINI_ReadHash(CarINI, "Names", "SpecialtiesLicensePlate", DefaultCarConfig.Names.SpecialtiesLicensePlate);
		ACarConfig.Names.PerformanceEngineLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceEngineLevel1", DefaultCarConfig.Names.PerformanceEngineLevel1);
		ACarConfig.Names.PerformanceEngineLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceEngineLevel2", DefaultCarConfig.Names.PerformanceEngineLevel2);
		ACarConfig.Names.PerformanceEngineLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceEngineLevel3", DefaultCarConfig.Names.PerformanceEngineLevel3);
		ACarConfig.Names.PerformanceECULevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceECULevel1", DefaultCarConfig.Names.PerformanceECULevel1);
		ACarConfig.Names.PerformanceECULevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceECULevel2", DefaultCarConfig.Names.PerformanceECULevel2);
		ACarConfig.Names.PerformanceECULevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceECULevel3", DefaultCarConfig.Names.PerformanceECULevel3);
		ACarConfig.Names.PerformanceTransmissionLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceTransmissionLevel1", DefaultCarConfig.Names.PerformanceTransmissionLevel1);
		ACarConfig.Names.PerformanceTransmissionLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceTransmissionLevel2", DefaultCarConfig.Names.PerformanceTransmissionLevel2);
		ACarConfig.Names.PerformanceTransmissionLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceTransmissionLevel3", DefaultCarConfig.Names.PerformanceTransmissionLevel3);
		ACarConfig.Names.PerformanceChassisLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceChassisLevel1", DefaultCarConfig.Names.PerformanceChassisLevel1);
		ACarConfig.Names.PerformanceChassisLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceChassisLevel2", DefaultCarConfig.Names.PerformanceChassisLevel2);
		ACarConfig.Names.PerformanceChassisLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceChassisLevel3", DefaultCarConfig.Names.PerformanceChassisLevel3);
		ACarConfig.Names.PerformanceNitrousLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceNitrousLevel1", DefaultCarConfig.Names.PerformanceNitrousLevel1);
		ACarConfig.Names.PerformanceNitrousLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceNitrousLevel2", DefaultCarConfig.Names.PerformanceNitrousLevel2);
		ACarConfig.Names.PerformanceNitrousLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceNitrousLevel3", DefaultCarConfig.Names.PerformanceNitrousLevel3);
		ACarConfig.Names.PerformanceTiresLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceTiresLevel1", DefaultCarConfig.Names.PerformanceTiresLevel1);
		ACarConfig.Names.PerformanceTiresLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceTiresLevel2", DefaultCarConfig.Names.PerformanceTiresLevel2);
		ACarConfig.Names.PerformanceTiresLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceTiresLevel3", DefaultCarConfig.Names.PerformanceTiresLevel3);
		ACarConfig.Names.PerformanceBrakesLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceBrakesLevel1", DefaultCarConfig.Names.PerformanceBrakesLevel1);
		ACarConfig.Names.PerformanceBrakesLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceBrakesLevel2", DefaultCarConfig.Names.PerformanceBrakesLevel2);
		ACarConfig.Names.PerformanceBrakesLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceBrakesLevel3", DefaultCarConfig.Names.PerformanceBrakesLevel3);
		ACarConfig.Names.PerformanceWeightReductionLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceWeightReductionLevel1", DefaultCarConfig.Names.PerformanceWeightReductionLevel1);
		ACarConfig.Names.PerformanceWeightReductionLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceWeightReductionLevel2", DefaultCarConfig.Names.PerformanceWeightReductionLevel2);
		ACarConfig.Names.PerformanceWeightReductionLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceWeightReductionLevel3", DefaultCarConfig.Names.PerformanceWeightReductionLevel3);
		ACarConfig.Names.PerformanceTurboLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceTurboLevel1", DefaultCarConfig.Names.PerformanceTurboLevel1);
		ACarConfig.Names.PerformanceTurboLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceTurboLevel2", DefaultCarConfig.Names.PerformanceTurboLevel2);
		ACarConfig.Names.PerformanceTurboLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceTurboLevel3", DefaultCarConfig.Names.PerformanceTurboLevel3);
		ACarConfig.Names.PerformanceSuperchargerLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceSuperchargerLevel1", DefaultCarConfig.Names.PerformanceSuperchargerLevel1);
		ACarConfig.Names.PerformanceSuperchargerLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceSuperchargerLevel2", DefaultCarConfig.Names.PerformanceSuperchargerLevel2);
		ACarConfig.Names.PerformanceSuperchargerLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceSuperchargerLevel3", DefaultCarConfig.Names.PerformanceSuperchargerLevel3);
		ACarConfig.Names.PerformanceAerodynamicsLevel1 = mINI_ReadHash(CarINI, "Names", "PerformanceAerodynamicsLevel1", DefaultCarConfig.Names.PerformanceAerodynamicsLevel1);
		ACarConfig.Names.PerformanceAerodynamicsLevel2 = mINI_ReadHash(CarINI, "Names", "PerformanceAerodynamicsLevel2", DefaultCarConfig.Names.PerformanceAerodynamicsLevel2);
		ACarConfig.Names.PerformanceAerodynamicsLevel3 = mINI_ReadHash(CarINI, "Names", "PerformanceAerodynamicsLevel3", DefaultCarConfig.Names.PerformanceAerodynamicsLevel3);

		// Animation Types
		// Init with -1s to avoid unintended animations
		for (int s = 0; s < CARSLOTID_NUM; s++)
		{
			ACarConfig.Animations.AnimationType[s] = -1;
		}

		ACarConfig.Animations.AnimationType[CARSLOTID_FRONT_BUMPER] = mINI_ReadInteger(CarINI, "Animations", "FrontBumper", DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_BUMPER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_REAR_BUMPER] = mINI_ReadInteger(CarINI, "Animations", "RearBumper", DefaultCarConfig.Animations.AnimationType[CARSLOTID_REAR_BUMPER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_SKIRT] = mINI_ReadInteger(CarINI, "Animations", "Skirt", DefaultCarConfig.Animations.AnimationType[CARSLOTID_SKIRT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_FENDER] = mINI_ReadInteger(CarINI, "Animations", "Fender", DefaultCarConfig.Animations.AnimationType[CARSLOTID_FENDER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_QUARTER] = mINI_ReadInteger(CarINI, "Animations", "Quarter", DefaultCarConfig.Animations.AnimationType[CARSLOTID_QUARTER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_SPOILER] = mINI_ReadInteger(CarINI, "Animations", "Spoiler", DefaultCarConfig.Animations.AnimationType[CARSLOTID_SPOILER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_HOOD] = mINI_ReadInteger(CarINI, "Animations", "Hood", DefaultCarConfig.Animations.AnimationType[CARSLOTID_HOOD]);
		ACarConfig.Animations.AnimationType[CARSLOTID_ENGINE] = mINI_ReadInteger(CarINI, "Animations", "Engine", DefaultCarConfig.Animations.AnimationType[CARSLOTID_ENGINE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_TRUNK] = mINI_ReadInteger(CarINI, "Animations", "Trunk", DefaultCarConfig.Animations.AnimationType[CARSLOTID_TRUNK]);
		ACarConfig.Animations.AnimationType[CARSLOTID_ROOF] = mINI_ReadInteger(CarINI, "Animations", "RoofScoops", DefaultCarConfig.Animations.AnimationType[CARSLOTID_ROOF]);
		ACarConfig.Animations.AnimationType[CARSLOTID_BASE] = mINI_ReadInteger(CarINI, "Animations", "Interior", DefaultCarConfig.Animations.AnimationType[CARSLOTID_BASE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_TOP] = mINI_ReadInteger(CarINI, "Animations", "Roof", DefaultCarConfig.Animations.AnimationType[CARSLOTID_TOP]);
		ACarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT] = mINI_ReadInteger(CarINI, "Animations", "Headlights", DefaultCarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_BRAKELIGHT] = mINI_ReadInteger(CarINI, "Animations", "Taillights", DefaultCarConfig.Animations.AnimationType[CARSLOTID_BRAKELIGHT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_WING_MIRROR] = mINI_ReadInteger(CarINI, "Animations", "Mirrors", DefaultCarConfig.Animations.AnimationType[CARSLOTID_WING_MIRROR]);
		ACarConfig.Animations.AnimationType[CARSLOTID_EXHAUST] = mINI_ReadInteger(CarINI, "Animations", "Exhaust", DefaultCarConfig.Animations.AnimationType[CARSLOTID_EXHAUST]);
		ACarConfig.Animations.AnimationType[CARSLOTID_FRONT_WHEEL] = mINI_ReadInteger(CarINI, "Animations", "Rims", DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_WHEEL]);
		ACarConfig.Animations.AnimationType[CARSLOTID_FRONT_BRAKE] = mINI_ReadInteger(CarINI, "Animations", "Brakes", DefaultCarConfig.Animations.AnimationType[CARSLOTID_FRONT_BRAKE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_WIDE_BODY] = mINI_ReadInteger(CarINI, "Animations", "WideBodyKits", DefaultCarConfig.Animations.AnimationType[CARSLOTID_WIDE_BODY]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_FRONT] = mINI_ReadInteger(CarINI, "Animations", "Attachment0", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_FRONT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_REAR] = mINI_ReadInteger(CarINI, "Animations", "Attachment1", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_REAR]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_LEFT] = mINI_ReadInteger(CarINI, "Animations", "Attachment2", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_LEFT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadInteger(CarINI, "Animations", "Attachment3", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_RIGHT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_TOP] = mINI_ReadInteger(CarINI, "Animations", "Attachment4", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DAMAGE_TOP]);
		ACarConfig.Animations.AnimationType[CARSLOTID_BASE_PAINT] = mINI_ReadInteger(CarINI, "Animations", "BasePaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_BASE_PAINT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPOILER] = mINI_ReadInteger(CarINI, "Animations", "SpoilerPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPOILER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_ROOF] = mINI_ReadInteger(CarINI, "Animations", "RoofScoopPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_ROOF]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_MIRROR] = mINI_ReadInteger(CarINI, "Animations", "MirrorPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_MIRROR]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_RIM] = mINI_ReadInteger(CarINI, "Animations", "RimPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_RIM]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPINNER] = mINI_ReadInteger(CarINI, "Animations", "SpinnerPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_SPINNER]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_BRAKE] = mINI_ReadInteger(CarINI, "Animations", "BrakePaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_BRAKE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_ENGINE] = mINI_ReadInteger(CarINI, "Animations", "EnginePaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_ENGINE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_AUDIO] = mINI_ReadInteger(CarINI, "Animations", "TrunkPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_AUDIO]);
		ACarConfig.Animations.AnimationType[CARSLOTID_PAINT_EXHAUST] = mINI_ReadInteger(CarINI, "Animations", "ExhaustPaint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_PAINT_EXHAUST]);
		ACarConfig.Animations.AnimationType[CARSLOTID_NEON] = mINI_ReadInteger(CarINI, "Animations", "UnderglowNeon", DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON]);
		ACarConfig.Animations.AnimationType[CARSLOTID_NEON_ENGINE] = mINI_ReadInteger(CarINI, "Animations", "EngineNeon", DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_ENGINE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_NEON_CABIN] = mINI_ReadInteger(CarINI, "Animations", "CabinNeon", DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_CABIN]);
		ACarConfig.Animations.AnimationType[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadInteger(CarINI, "Animations", "CabinNeonLayout", DefaultCarConfig.Animations.AnimationType[CARSLOTID_CABIN_NEON_FRAME]);
		ACarConfig.Animations.AnimationType[CARSLOTID_NEON_TRUNK] = mINI_ReadInteger(CarINI, "Animations", "TrunkNeon", DefaultCarConfig.Animations.AnimationType[CARSLOTID_NEON_TRUNK]);
		ACarConfig.Animations.AnimationType[CARSLOTID_WINDOW_TINT] = mINI_ReadInteger(CarINI, "Animations", "WindowTint", DefaultCarConfig.Animations.AnimationType[CARSLOTID_WINDOW_TINT]);
		ACarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadInteger(CarINI, "Animations", "HeadlightColor", DefaultCarConfig.Animations.AnimationType[CARSLOTID_HEADLIGHT_BULB]);
		ACarConfig.Animations.AnimationType[CARSLOTID_NOS_PURGE] = mINI_ReadInteger(CarINI, "Animations", "NosPurge", DefaultCarConfig.Animations.AnimationType[CARSLOTID_NOS_PURGE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_HYDRAULICS] = mINI_ReadInteger(CarINI, "Animations", "Hydraulics", DefaultCarConfig.Animations.AnimationType[CARSLOTID_HYDRAULICS]);
		ACarConfig.Animations.AnimationType[CARSLOTID_TRUNK_AUDIO] = mINI_ReadInteger(CarINI, "Animations", "TrunkAudio", DefaultCarConfig.Animations.AnimationType[CARSLOTID_TRUNK_AUDIO]);
		ACarConfig.Animations.AnimationType[CARSLOTID_DOOR_STYLE] = mINI_ReadInteger(CarINI, "Animations", "Doors", DefaultCarConfig.Animations.AnimationType[CARSLOTID_DOOR_STYLE]);
		ACarConfig.Animations.AnimationType[CARSLOTID_LICENSE_PLATE] = mINI_ReadInteger(CarINI, "Animations", "LicensePlate", DefaultCarConfig.Animations.AnimationType[CARSLOTID_LICENSE_PLATE]);

		// PerformanceParts
		for (int p = 0; p < DefaultPerformancePartCount; p++)
		{
			ACarConfig.PerformanceParts.ReplacementHashes[p] = mINI_ReadHash(CarINI, "PerformanceParts", DefaultPerformancePartNames[p], DefaultCarConfig.PerformanceParts.ReplacementHashes[p]);
		}

		// StockParts
		ACarConfig.StockParts.CustomStockParts = mINI_ReadInteger(CarINI, "StockParts", "CustomStockParts", DefaultCarConfig.StockParts.CustomStockParts) != 0;
		for (int p = 0; p < CARSLOTID_NUM; p++) ACarConfig.StockParts.Parts[p] = DefaultCarConfig.StockParts.Parts[p];

		ACarConfig.StockParts.Parts[CARSLOTID_FRONT_BUMPER] = mINI_ReadHash(CarINI, "StockParts", "FrontBumper", DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_BUMPER]);
		ACarConfig.StockParts.Parts[CARSLOTID_REAR_BUMPER] = mINI_ReadHash(CarINI, "StockParts", "RearBumper", DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_BUMPER]);
		ACarConfig.StockParts.Parts[CARSLOTID_SKIRT] = mINI_ReadHash(CarINI, "StockParts", "Skirt", DefaultCarConfig.StockParts.Parts[CARSLOTID_SKIRT]);
		ACarConfig.StockParts.Parts[CARSLOTID_FENDER] = mINI_ReadHash(CarINI, "StockParts", "Fender", DefaultCarConfig.StockParts.Parts[CARSLOTID_FENDER]);
		ACarConfig.StockParts.Parts[CARSLOTID_QUARTER] = mINI_ReadHash(CarINI, "StockParts", "Quarter", DefaultCarConfig.StockParts.Parts[CARSLOTID_QUARTER]);
		ACarConfig.StockParts.Parts[CARSLOTID_SPOILER] = mINI_ReadHash(CarINI, "StockParts", "Spoiler", DefaultCarConfig.StockParts.Parts[CARSLOTID_SPOILER]);
		ACarConfig.StockParts.Parts[CARSLOTID_HOOD] = mINI_ReadHash(CarINI, "StockParts", "Hood", DefaultCarConfig.StockParts.Parts[CARSLOTID_HOOD]);
		ACarConfig.StockParts.Parts[CARSLOTID_ENGINE] = mINI_ReadHash(CarINI, "StockParts", "Engine", DefaultCarConfig.StockParts.Parts[CARSLOTID_ENGINE]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK] = mINI_ReadHash(CarINI, "StockParts", "Trunk", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK]);
		ACarConfig.StockParts.Parts[CARSLOTID_ROOF] = mINI_ReadHash(CarINI, "StockParts", "RoofScoops", DefaultCarConfig.StockParts.Parts[CARSLOTID_ROOF]);
		ACarConfig.StockParts.Parts[CARSLOTID_BASE] = mINI_ReadHash(CarINI, "StockParts", "Interior", DefaultCarConfig.StockParts.Parts[CARSLOTID_BASE]);
		ACarConfig.StockParts.Parts[CARSLOTID_TOP] = mINI_ReadHash(CarINI, "StockParts", "Roof", DefaultCarConfig.StockParts.Parts[CARSLOTID_TOP]);
		ACarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT] = mINI_ReadHash(CarINI, "StockParts", "Headlights", DefaultCarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT]);
		ACarConfig.StockParts.Parts[CARSLOTID_BRAKELIGHT] = mINI_ReadHash(CarINI, "StockParts", "Taillights", DefaultCarConfig.StockParts.Parts[CARSLOTID_BRAKELIGHT]);
		ACarConfig.StockParts.Parts[CARSLOTID_WING_MIRROR] = mINI_ReadHash(CarINI, "StockParts", "Mirrors", DefaultCarConfig.StockParts.Parts[CARSLOTID_WING_MIRROR]);
		ACarConfig.StockParts.Parts[CARSLOTID_EXHAUST] = mINI_ReadHash(CarINI, "StockParts", "Exhaust", DefaultCarConfig.StockParts.Parts[CARSLOTID_EXHAUST]);
		ACarConfig.StockParts.Parts[CARSLOTID_FRONT_WHEEL] = mINI_ReadHash(CarINI, "StockParts", "Rims", mINI_ReadHash(CarINI, "StockParts", "RimsFront", DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_WHEEL]));
		ACarConfig.StockParts.Parts[CARSLOTID_REAR_WHEEL] = mINI_ReadHash(CarINI, "StockParts", "Rims", mINI_ReadHash(CarINI, "StockParts", "RimsRear", DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_WHEEL]));
		ACarConfig.StockParts.Parts[CARSLOTID_FRONT_BRAKE] = mINI_ReadHash(CarINI, "StockParts", "Brakes", DefaultCarConfig.StockParts.Parts[CARSLOTID_FRONT_BRAKE]);
		ACarConfig.StockParts.Parts[CARSLOTID_REAR_BRAKE] = mINI_ReadHash(CarINI, "StockParts", "Brakes", DefaultCarConfig.StockParts.Parts[CARSLOTID_REAR_BRAKE]);
		ACarConfig.StockParts.Parts[CARSLOTID_WIDE_BODY] = mINI_ReadHash(CarINI, "StockParts", "WideBodyKits", DefaultCarConfig.StockParts.Parts[CARSLOTID_WIDE_BODY]);
		ACarConfig.StockParts.Parts[CARSLOTID_DAMAGE_FRONT] = mINI_ReadHash(CarINI, "StockParts", "Attachment0", DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_FRONT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DAMAGE_REAR] = mINI_ReadHash(CarINI, "StockParts", "Attachment1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_REAR]);
		ACarConfig.StockParts.Parts[CARSLOTID_DAMAGE_LEFT] = mINI_ReadHash(CarINI, "StockParts", "Attachment2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_LEFT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadHash(CarINI, "StockParts", "Attachment3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_RIGHT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DAMAGE_TOP] = mINI_ReadHash(CarINI, "StockParts", "Attachment4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DAMAGE_TOP]);
		ACarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_LEFT] = mINI_ReadHash(CarINI, "StockParts", "Attachment5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_LEFT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT] = mINI_ReadHash(CarINI, "StockParts", "Attachment6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_LEFT] = mINI_ReadHash(CarINI, "StockParts", "Attachment7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_LEFT]);
		ACarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_RIGHT] = mINI_ReadHash(CarINI, "StockParts", "Attachment8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_SILL_RIGHT]);
		ACarConfig.StockParts.Parts[CARSLOTID_HOOD_UNDER] = mINI_ReadHash(CarINI, "StockParts", "Attachment9", DefaultCarConfig.StockParts.Parts[CARSLOTID_HOOD_UNDER]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_UNDER] = mINI_ReadHash(CarINI, "StockParts", "Attachment10", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_UNDER]);
		ACarConfig.StockParts.Parts[CARSLOTID_BASE_PAINT] = mINI_ReadHash(CarINI, "StockParts", "BasePaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_BASE_PAINT]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_SPOILER] = mINI_ReadHash(CarINI, "StockParts", "SpoilerPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_SPOILER]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_ROOF] = mINI_ReadHash(CarINI, "StockParts", "RoofScoopPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_ROOF]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_MIRROR] = mINI_ReadHash(CarINI, "StockParts", "MirrorPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_MIRROR]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_RIM] = mINI_ReadHash(CarINI, "StockParts", "RimPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_RIM]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_SPINNER] = mINI_ReadHash(CarINI, "StockParts", "SpinnerPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_SPINNER]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_BRAKE] = mINI_ReadHash(CarINI, "StockParts", "BrakePaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_BRAKE]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_ENGINE] = mINI_ReadHash(CarINI, "StockParts", "EnginePaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_ENGINE]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_AUDIO] = mINI_ReadHash(CarINI, "StockParts", "TrunkPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_AUDIO]);
		ACarConfig.StockParts.Parts[CARSLOTID_PAINT_EXHAUST] = mINI_ReadHash(CarINI, "StockParts", "ExhaustPaint", DefaultCarConfig.StockParts.Parts[CARSLOTID_PAINT_EXHAUST]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER0] = mINI_ReadHash(CarINI, "StockParts", "Vinyl1", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER0]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_0] = mINI_ReadHash(CarINI, "StockParts", "Vinyl1Color1", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_0]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_1] = mINI_ReadHash(CarINI, "StockParts", "Vinyl1Color2", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_1]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_2] = mINI_ReadHash(CarINI, "StockParts", "Vinyl1Color3", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_2]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_3] = mINI_ReadHash(CarINI, "StockParts", "Vinyl1Color4", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR0_3]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER1] = mINI_ReadHash(CarINI, "StockParts", "Vinyl2", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER1]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_0] = mINI_ReadHash(CarINI, "StockParts", "Vinyl2Color1", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_0]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_1] = mINI_ReadHash(CarINI, "StockParts", "Vinyl2Color2", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_1]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_2] = mINI_ReadHash(CarINI, "StockParts", "Vinyl2Color3", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_2]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_3] = mINI_ReadHash(CarINI, "StockParts", "Vinyl2Color4", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR1_3]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER2] = mINI_ReadHash(CarINI, "StockParts", "Vinyl3", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER2]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_0] = mINI_ReadHash(CarINI, "StockParts", "Vinyl3Color1", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_0]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_1] = mINI_ReadHash(CarINI, "StockParts", "Vinyl3Color2", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_1]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_2] = mINI_ReadHash(CarINI, "StockParts", "Vinyl3Color3", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_2]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_3] = mINI_ReadHash(CarINI, "StockParts", "Vinyl3Color4", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR2_3]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER3] = mINI_ReadHash(CarINI, "StockParts", "Vinyl4", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_LAYER3]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_0] = mINI_ReadHash(CarINI, "StockParts", "Vinyl4Color1", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_0]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_1] = mINI_ReadHash(CarINI, "StockParts", "Vinyl4Color2", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_1]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_2] = mINI_ReadHash(CarINI, "StockParts", "Vinyl4Color3", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_2]);
		ACarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_3] = mINI_ReadHash(CarINI, "StockParts", "Vinyl4Color4", DefaultCarConfig.StockParts.Parts[CARSLOTID_VINYL_COLOUR3_3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsWindshield8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsRearWindow8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsHood8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_HOOD_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftDoor8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightDoor8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsLeftQuarter8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter1", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter2", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter3", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter4", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter5", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter6", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter7", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6]);
		ACarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7] = mINI_ReadHash(CarINI, "StockParts", "DecalsRightQuarter8", DefaultCarConfig.StockParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7]);
		ACarConfig.StockParts.Parts[CARSLOTID_CUSTOM_HUD] = mINI_ReadHash(CarINI, "StockParts", "CustomGauges", DefaultCarConfig.StockParts.Parts[CARSLOTID_CUSTOM_HUD]);
		ACarConfig.StockParts.Parts[CARSLOTID_HUD_BACKING_COLOUR] = mINI_ReadHash(CarINI, "StockParts", "CustomGaugesBackingColor", DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_BACKING_COLOUR]);
		ACarConfig.StockParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR] = mINI_ReadHash(CarINI, "StockParts", "CustomGaugesNeedleColor", DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR]);
		ACarConfig.StockParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR] = mINI_ReadHash(CarINI, "StockParts", "CustomGaugesCharacterColor", DefaultCarConfig.StockParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR]);
		ACarConfig.StockParts.Parts[CARSLOTID_NEON] = mINI_ReadHash(CarINI, "StockParts", "UnderglowNeon", DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON]);
		ACarConfig.StockParts.Parts[CARSLOTID_NEON_ENGINE] = mINI_ReadHash(CarINI, "StockParts", "EngineNeon", DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_ENGINE]);
		ACarConfig.StockParts.Parts[CARSLOTID_NEON_CABIN] = mINI_ReadHash(CarINI, "StockParts", "CabinNeon", DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_CABIN]);
		ACarConfig.StockParts.Parts[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadHash(CarINI, "StockParts", "CabinNeonLayout", DefaultCarConfig.StockParts.Parts[CARSLOTID_CABIN_NEON_FRAME]);
		ACarConfig.StockParts.Parts[CARSLOTID_NEON_TRUNK] = mINI_ReadHash(CarINI, "StockParts", "TrunkNeon", DefaultCarConfig.StockParts.Parts[CARSLOTID_NEON_TRUNK]);
		ACarConfig.StockParts.Parts[CARSLOTID_WINDOW_TINT] = mINI_ReadHash(CarINI, "StockParts", "WindowTint", DefaultCarConfig.StockParts.Parts[CARSLOTID_WINDOW_TINT]);
		ACarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadHash(CarINI, "StockParts", "HeadlightColor", DefaultCarConfig.StockParts.Parts[CARSLOTID_HEADLIGHT_BULB]);
		ACarConfig.StockParts.Parts[CARSLOTID_NOS_PURGE] = mINI_ReadHash(CarINI, "StockParts", "NosPurge", DefaultCarConfig.StockParts.Parts[CARSLOTID_NOS_PURGE]);
		ACarConfig.StockParts.Parts[CARSLOTID_UL_EXHAUST_FLAME] = mINI_ReadHash(CarINI, "StockParts", "ExhaustFlame", DefaultCarConfig.StockParts.Parts[CARSLOTID_UL_EXHAUST_FLAME]);
		ACarConfig.StockParts.Parts[CARSLOTID_UL_TIRE_SMOKE] = mINI_ReadHash(CarINI, "StockParts", "TireSmoke", DefaultCarConfig.StockParts.Parts[CARSLOTID_UL_TIRE_SMOKE]);
		ACarConfig.StockParts.Parts[CARSLOTID_HYDRAULICS] = mINI_ReadHash(CarINI, "StockParts", "Hydraulics", DefaultCarConfig.StockParts.Parts[CARSLOTID_HYDRAULICS]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudio", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot1", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot2", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot3", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot4", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot5", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot6", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot7", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot8", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot9", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot10", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot11", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10]);
		ACarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11] = mINI_ReadHash(CarINI, "StockParts", "TrunkAudioSlot12", DefaultCarConfig.StockParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11]);
		ACarConfig.StockParts.Parts[CARSLOTID_DOOR_STYLE] = mINI_ReadHash(CarINI, "StockParts", "Doors", DefaultCarConfig.StockParts.Parts[CARSLOTID_DOOR_STYLE]);
		ACarConfig.StockParts.Parts[CARSLOTID_LICENSE_PLATE] = mINI_ReadHash(CarINI, "StockParts", "LicensePlate", DefaultCarConfig.StockParts.Parts[CARSLOTID_LICENSE_PLATE]);


		// RandomParts
		//ACarConfig.RandomParts.ForceCustomizationLevel = mINI_ReadInteger(CarINI, "RandomParts", "ForceCustomizationLevel", DefaultCarConfig.RandomParts.ForceCustomizationLevel);
		ACarConfig.RandomParts.CustomRandomParts = mINI_ReadInteger(CarINI, "RandomParts", "CustomRandomParts", DefaultCarConfig.RandomParts.CustomRandomParts);
		ACarConfig.RandomParts.RandomRearRimProbability = mINI_ReadInteger(CarINI, "RandomParts", "RandomRearRimProbability", DefaultCarConfig.RandomParts.RandomRearRimProbability);
		ACarConfig.RandomParts.MatchSideDecals = mINI_ReadInteger(CarINI, "RandomParts", "MatchSideDecals", DefaultCarConfig.RandomParts.MatchSideDecals) != 0;
		ACarConfig.RandomParts.RandomizeInTraffic = mINI_ReadInteger(CarINI, "RandomParts", "RandomizeInTraffic", DefaultCarConfig.RandomParts.RandomizeInTraffic) != 0;
		for (int p = 0; p < CARSLOTID_NUM; p++) ACarConfig.RandomParts.Parts[p] = DefaultCarConfig.RandomParts.Parts[p];

		ACarConfig.RandomParts.Parts[CARSLOTID_FRONT_BUMPER] = mINI_ReadInteger(CarINI, "RandomParts", "FrontBumper", DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_BUMPER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_REAR_BUMPER] = mINI_ReadInteger(CarINI, "RandomParts", "RearBumper", DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_BUMPER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_SKIRT] = mINI_ReadInteger(CarINI, "RandomParts", "Skirt", DefaultCarConfig.RandomParts.Parts[CARSLOTID_SKIRT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_FENDER] = mINI_ReadInteger(CarINI, "RandomParts", "Fender", DefaultCarConfig.RandomParts.Parts[CARSLOTID_FENDER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_QUARTER] = mINI_ReadInteger(CarINI, "RandomParts", "Quarter", DefaultCarConfig.RandomParts.Parts[CARSLOTID_QUARTER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_SPOILER] = mINI_ReadInteger(CarINI, "RandomParts", "Spoiler", DefaultCarConfig.RandomParts.Parts[CARSLOTID_SPOILER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HOOD] = mINI_ReadInteger(CarINI, "RandomParts", "Hood", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HOOD]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_ENGINE] = mINI_ReadInteger(CarINI, "RandomParts", "Engine", DefaultCarConfig.RandomParts.Parts[CARSLOTID_ENGINE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK] = mINI_ReadInteger(CarINI, "RandomParts", "Trunk", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_ROOF] = mINI_ReadInteger(CarINI, "RandomParts", "RoofScoops", DefaultCarConfig.RandomParts.Parts[CARSLOTID_ROOF]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_BASE] = mINI_ReadInteger(CarINI, "RandomParts", "Interior", DefaultCarConfig.RandomParts.Parts[CARSLOTID_BASE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TOP] = mINI_ReadInteger(CarINI, "RandomParts", "Roof", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TOP]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT] = mINI_ReadInteger(CarINI, "RandomParts", "Headlights", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_BRAKELIGHT] = mINI_ReadInteger(CarINI, "RandomParts", "Taillights", DefaultCarConfig.RandomParts.Parts[CARSLOTID_BRAKELIGHT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_WING_MIRROR] = mINI_ReadInteger(CarINI, "RandomParts", "Mirrors", DefaultCarConfig.RandomParts.Parts[CARSLOTID_WING_MIRROR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_EXHAUST] = mINI_ReadInteger(CarINI, "RandomParts", "Exhaust", DefaultCarConfig.RandomParts.Parts[CARSLOTID_EXHAUST]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_FRONT_WHEEL] = mINI_ReadInteger(CarINI, "RandomParts", "Rims", mINI_ReadInteger(CarINI, "RandomParts", "RimsFront", DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_WHEEL])) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_REAR_WHEEL] = mINI_ReadInteger(CarINI, "RandomParts", "Rims", mINI_ReadInteger(CarINI, "RandomParts", "RimsRear", DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_WHEEL])) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_FRONT_BRAKE] = mINI_ReadInteger(CarINI, "RandomParts", "Brakes", DefaultCarConfig.RandomParts.Parts[CARSLOTID_FRONT_BRAKE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_REAR_BRAKE] = mINI_ReadInteger(CarINI, "RandomParts", "Brakes", DefaultCarConfig.RandomParts.Parts[CARSLOTID_REAR_BRAKE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_WIDE_BODY] = mINI_ReadInteger(CarINI, "RandomParts", "WideBodyKits", DefaultCarConfig.RandomParts.Parts[CARSLOTID_WIDE_BODY]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_FRONT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment0", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_FRONT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_REAR] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_REAR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_LEFT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_LEFT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_RIGHT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_RIGHT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_TOP] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DAMAGE_TOP]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_LEFT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_LEFT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_PANEL_RIGHT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_LEFT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_LEFT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_RIGHT] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_SILL_RIGHT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HOOD_UNDER] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment9", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HOOD_UNDER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_UNDER] = mINI_ReadInteger(CarINI, "RandomParts", "Attachment10", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_UNDER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_BASE_PAINT] = mINI_ReadInteger(CarINI, "RandomParts", "BasePaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_BASE_PAINT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPOILER] = mINI_ReadInteger(CarINI, "RandomParts", "SpoilerPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPOILER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_ROOF] = mINI_ReadInteger(CarINI, "RandomParts", "RoofScoopPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_ROOF]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_MIRROR] = mINI_ReadInteger(CarINI, "RandomParts", "MirrorPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_MIRROR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_RIM] = mINI_ReadInteger(CarINI, "RandomParts", "RimPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_RIM]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPINNER] = mINI_ReadInteger(CarINI, "RandomParts", "SpinnerPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_SPINNER]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_BRAKE] = mINI_ReadInteger(CarINI, "RandomParts", "BrakePaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_BRAKE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_ENGINE] = mINI_ReadInteger(CarINI, "RandomParts", "EnginePaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_ENGINE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_AUDIO] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_AUDIO]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_PAINT_EXHAUST] = mINI_ReadInteger(CarINI, "RandomParts", "ExhaustPaint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_PAINT_EXHAUST]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER0] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_0] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl1Color1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_1] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl1Color2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_2] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl1Color3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_3] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl1Color4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR0_3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER1] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_0] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl2Color1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_1] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl2Color2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_2] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl2Color3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_3] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl2Color4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR1_3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER2] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_0] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl3Color1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_1] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl3Color2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_2] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl3Color3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_3] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl3Color4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR2_3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER3] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_LAYER3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_0] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl4Color1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_1] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl4Color2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_2] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl4Color3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_3] = mINI_ReadInteger(CarINI, "RandomParts", "Vinyl4Color4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_VINYL_COLOUR3_3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsWindshield8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_FRONT_WINDOW_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRearWindow8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_REAR_WINDOW_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsHood8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_HOOD_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftDoor8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_DOOR_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightDoor8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_DOOR_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsLeftQuarter8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_LEFT_QUARTER_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7] = mINI_ReadInteger(CarINI, "RandomParts", "DecalsRightQuarter8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DECAL_RIGHT_QUARTER_TEX7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_CUSTOM_HUD] = mINI_ReadInteger(CarINI, "RandomParts", "CustomGauges", DefaultCarConfig.RandomParts.Parts[CARSLOTID_CUSTOM_HUD]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HUD_BACKING_COLOUR] = mINI_ReadInteger(CarINI, "RandomParts", "CustomGaugesBackingColor", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_BACKING_COLOUR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR] = mINI_ReadInteger(CarINI, "RandomParts", "CustomGaugesNeedleColor", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_NEEDLE_COLOUR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR] = mINI_ReadInteger(CarINI, "RandomParts", "CustomGaugesCharacterColor", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HUD_CHARACTER_COLOUR]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_NEON] = mINI_ReadInteger(CarINI, "RandomParts", "UnderglowNeon", DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_NEON_ENGINE] = mINI_ReadInteger(CarINI, "RandomParts", "EngineNeon", DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_ENGINE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_NEON_CABIN] = mINI_ReadInteger(CarINI, "RandomParts", "CabinNeon", DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_CABIN]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_CABIN_NEON_FRAME] = mINI_ReadInteger(CarINI, "RandomParts", "CabinNeonLayout", DefaultCarConfig.RandomParts.Parts[CARSLOTID_CABIN_NEON_FRAME]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_NEON_TRUNK] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkNeon", DefaultCarConfig.RandomParts.Parts[CARSLOTID_NEON_TRUNK]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_WINDOW_TINT] = mINI_ReadInteger(CarINI, "RandomParts", "WindowTint", DefaultCarConfig.RandomParts.Parts[CARSLOTID_WINDOW_TINT]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT_BULB] = mINI_ReadInteger(CarINI, "RandomParts", "HeadlightColor", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HEADLIGHT_BULB]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_NOS_PURGE] = mINI_ReadInteger(CarINI, "RandomParts", "NosPurge", DefaultCarConfig.RandomParts.Parts[CARSLOTID_NOS_PURGE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_UL_EXHAUST_FLAME] = mINI_ReadInteger(CarINI, "RandomParts", "ExhaustFlame", DefaultCarConfig.RandomParts.Parts[CARSLOTID_UL_EXHAUST_FLAME]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_UL_TIRE_SMOKE] = mINI_ReadInteger(CarINI, "RandomParts", "TireSmoke", DefaultCarConfig.RandomParts.Parts[CARSLOTID_UL_TIRE_SMOKE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_HYDRAULICS] = mINI_ReadInteger(CarINI, "RandomParts", "Hydraulics", DefaultCarConfig.RandomParts.Parts[CARSLOTID_HYDRAULICS]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudio", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot1", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_0]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot2", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_1]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot3", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_2]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot4", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_3]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot5", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_4]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot6", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_5]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot7", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_6]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot8", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_7]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot9", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_8]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot10", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_9]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot11", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_10]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11] = mINI_ReadInteger(CarINI, "RandomParts", "TrunkAudioSlot12", DefaultCarConfig.RandomParts.Parts[CARSLOTID_TRUNK_AUDIO_COMP_11]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_DOOR_STYLE] = mINI_ReadInteger(CarINI, "RandomParts", "Doors", DefaultCarConfig.RandomParts.Parts[CARSLOTID_DOOR_STYLE]) != 0;
		ACarConfig.RandomParts.Parts[CARSLOTID_LICENSE_PLATE] = mINI_ReadInteger(CarINI, "RandomParts", "LicensePlate", DefaultCarConfig.RandomParts.Parts[CARSLOTID_LICENSE_PLATE]) != 0;

		CarConfigs_temp.push_back(ACarConfig); // Add to temp list
	}

	CarConfigs = std::move(CarConfigs_temp); // Replace global list with temp
}

void LoadPresetCarOverrides()
{
	PresetCarOverrides.clear();

	auto PresetCarsINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_PresetCars.ini";
	mINI::INIFile PresetCarsINIFile(PresetCarsINIPath.string());
	mINI::INIStructure PresetCarsINI;
	PresetCarsINIFile.read(PresetCarsINI);

	PresetCarsOnlyListed = mINI_ReadInteger(PresetCarsINI, "PresetCars", "OnlyListedPresets", 0) != 0;

	for (int g = 0; g < PARTLINK_MAX_PRESET_GROUPS; g++)
	{
		char Key[16];
		sprintf(Key, "GroupName%d", g);

		char* Value = mINI_ReadString(PresetCarsINI, "PresetCars", Key, "");
		if (Value[0]) sprintf(PresetGroupNames[g], "%s", Value);
	}

	for (auto const& Section : PresetCarsINI)
	{
		std::string const& Name = Section.first;

		if (Name.empty()) continue;
		if (_stricmp(Name.c_str(), "PresetCars") == 0) continue;

		PresetCarOverride o;

		o.NameHash = FEHashUpper(Name.c_str());
		o.Enabled = mINI_ReadInteger(PresetCarsINI, Name, "Enabled", 1) != 0;
		o.Group = mINI_ReadInteger(PresetCarsINI, Name, "Group", 0);

		char* Cond = mINI_ReadString(PresetCarsINI, Name, "UnlockCondition", "None");
		o.UnlockCondition = PRESET_UNLOCK_NONE;
		if (_stricmp(Cond, "Code") == 0) o.UnlockCondition = PRESET_UNLOCK_CODE;
		else if (_stricmp(Cond, "Event") == 0) o.UnlockCondition = PRESET_UNLOCK_EVENT;
		else if (_stricmp(Cond, "Stage") == 0) o.UnlockCondition = PRESET_UNLOCK_STAGE;

		char* Code = mINI_ReadString(PresetCarsINI, Name, "UnlockValue", "");
		strncpy(o.UnlockValue, Code, sizeof(o.UnlockValue) - 1);
		o.UnlockValue[sizeof(o.UnlockValue) - 1] = 0;

		char* Display = mINI_ReadString(PresetCarsINI, Name, "DisplayName", "");
		strncpy(o.DisplayName, Display, sizeof(o.DisplayName) - 1);
		o.DisplayName[sizeof(o.DisplayName) - 1] = 0;

		PresetCarOverrides.push_back(o);
	}
}

void LoadRimBrands()
{
	RimBrand ARimBrand;
	std::vector<RimBrand> RimBrands_temp;

	auto RimBrandsINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_RimBrands.ini";
	mINI::INIFile RimBrandsINIFile(RimBrandsINIPath.string());
	mINI::INIStructure RimBrandsINI;
	RimBrandsINIFile.read(RimBrandsINI);

	char RimBrandID[15];

	int NumRimBrands = mINI_ReadInteger(RimBrandsINI, "RimBrands", "NumberOfRimBrands", DefaultRimBrandCount);
	RemoveRimSizeRestrictions = mINI_ReadInteger(RimBrandsINI, "RimBrands", "RemoveRimSizeRestrictions", 0) != 0;
	bool SortAlphabetically = mINI_ReadInteger(RimBrandsINI, "RimBrands", "SortAlphabetically", 0) != 0;

	for (int i = 0; i <= NumRimBrands; i++)
	{
		sprintf(RimBrandID, "Brand%d", i);

		SetRimBrandName(ARimBrand, mINI_ReadString(RimBrandsINI, RimBrandID, "BrandName", GetDefaultRimBrandName(i)));
		ARimBrand.BrandNameHash = mINI_ReadHash(RimBrandsINI, RimBrandID, "BrandName", ARimBrand.BrandNameHash);
		int d = GetMatchingDefaultRimBrand(ARimBrand.BrandNameHash);
		ARimBrand.StringHash = mINI_ReadHash(RimBrandsINI, RimBrandID, "String", GetDefaultRimBrandString(d));
		ARimBrand.TextureHash = mINI_ReadHash(RimBrandsINI, RimBrandID, "Texture", GetDefaultRimBrandTexture(d));
		ARimBrand.NoRimSize = mINI_ReadInteger(RimBrandsINI, RimBrandID, "NoRimSize", i ? 0 : 1) != 0;
		ARimBrand.HideBrandName = mINI_ReadInteger(RimBrandsINI, RimBrandID, "HideBrandName", 0) != 0;
		ARimBrand.AvailableForRegularCars = mINI_ReadInteger(RimBrandsINI, RimBrandID, "AvailableForRegularCars", 
			mINI_ReadInteger(RimBrandsINI, RimBrandID, "Car", GetDefaultRimBrandAvailableForRegularCars(d))) != 0;
		ARimBrand.AvailableForSUVs = mINI_ReadInteger(RimBrandsINI, RimBrandID, "AvailableForSUVs", 
			mINI_ReadInteger(RimBrandsINI, RimBrandID, "Suv", GetDefaultRimBrandAvailableForSUVs(d))) != 0;

		RimBrands_temp.push_back(ARimBrand); // Add to temp list
	}

	// Load from folder
	auto ExtraINIPath = CurrentWorkingDirectory / "UnlimiterData" / "RimBrands";
	if (std::filesystem::exists(ExtraINIPath))
	{
		auto it = std::filesystem::directory_iterator(ExtraINIPath);

		for (const auto& entry : it)
		{
			if (NumRimBrands >= MaximumRimBrandCount) break;

			if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
			{
				auto itINIPath = entry.path();
				mINI::INIFile itINIFile(itINIPath.string());
				mINI::INIStructure itINI;
				itINIFile.read(itINI);

				SetRimBrandName(ARimBrand, mINI_ReadString(itINI, "Brand", "BrandName", itINIPath.stem().string().c_str()));
				ARimBrand.BrandNameHash = mINI_ReadHash(itINI, "Brand", "BrandName");
				ARimBrand.TextureHash = mINI_ReadHash(itINI, "Brand", "Texture");
				ARimBrand.StringHash = mINI_ReadHash(itINI, "Brand", "String");
				ARimBrand.NoRimSize = mINI_ReadInteger(itINI, "Brand", "NoRimSize", 0) != 0;
				ARimBrand.HideBrandName = mINI_ReadInteger(itINI, "Brand", "HideBrandName", 0) != 0;
				ARimBrand.AvailableForRegularCars = mINI_ReadInteger(itINI, "Brand", "AvailableForRegularCars", 
					mINI_ReadInteger(itINI, "Brand", "Car", 1)) != 0;
				ARimBrand.AvailableForSUVs = mINI_ReadInteger(itINI, "Brand", "AvailableForSUVs",
					mINI_ReadInteger(itINI, "Brand", "Suv", 0)) != 0;

				// If we already have a grup with the same hash, overwrite it
				bool found = 0;

				for (int k = 0; k < RimBrands_temp.size(); k++)
				{
					if (RimBrands_temp[k].BrandNameHash == ARimBrand.BrandNameHash) // overwrite
					{
						RimBrands_temp[k].StringHash = ARimBrand.StringHash;
						RimBrands_temp[k].TextureHash = ARimBrand.TextureHash;
						RimBrands_temp[k].NoRimSize = ARimBrand.NoRimSize;
						RimBrands_temp[k].HideBrandName = ARimBrand.HideBrandName;
						RimBrands_temp[k].AvailableForRegularCars = ARimBrand.AvailableForRegularCars;
						RimBrands_temp[k].AvailableForSUVs = ARimBrand.AvailableForSUVs;

						found = 1;
						break;
					}
				}

				if (!found && NumRimBrands < MaximumRimBrandCount - 1)
				{
					RimBrands_temp.push_back(ARimBrand); // Add to temp list
					NumRimBrands++;
				}
			}
		}
	}

	if (SortAlphabetically && RimBrands_temp.size() > 2)
	{
		std::stable_sort(RimBrands_temp.begin() + 1, RimBrands_temp.end(),
			[](const RimBrand& a, const RimBrand& b)
			{
				return _stricmp(a.BrandName, b.BrandName) < 0;
			});
	}

	RimBrands = std::move(RimBrands_temp); // Replace global list with temp

	NumRimBrands += 0x702;
	injector::WriteMemory<short>(0x7A587D, NumRimBrands, true); // TranslateCustomizeCatToMarker
	injector::WriteMemory<short>(0x7AFEAD, NumRimBrands, true); // GetMarkerNameFromCategory
	injector::WriteMemory<short>(0x7B6098, NumRimBrands, true); // CarCustomizeManager::GetUnlockHash
	injector::WriteMemory<short>(0x7BAD74, NumRimBrands, true); // CarCustomizeManager::IsCategoryLocked
	injector::WriteMemory<short>(0x7BAF96, NumRimBrands, true); // CarCustomizeManager::IsCategoryLocked
}

void LoadVinylGroups()
{
	VinylGroup AVinylGroup;
	std::vector<VinylGroup> VinylGroups_temp;

	auto VinylGroupsINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_VinylGroups.ini";
	mINI::INIFile VinylGroupsINIFile(VinylGroupsINIPath.string());
	mINI::INIStructure VinylGroupsINI;
	VinylGroupsINIFile.read(VinylGroupsINI);

	char VinylBrandID[15];

	int NumVinylGroups = mINI_ReadInteger(VinylGroupsINI, "VinylGroups", "NumberOfVinylGroups", DefaultVinylGroupCount);

	for (int i = 0; i <= NumVinylGroups; i++)
	{
		sprintf(VinylBrandID, "Group%d", i);

		AVinylGroup.Index = mINI_ReadInteger(VinylGroupsINI, VinylBrandID, "Index", GetDefaultVinylGroupIndex(i));
		int d = GetMatchingDefaultVinylGroupIndex(AVinylGroup.Index);
		AVinylGroup.TextureHash = mINI_ReadHash(VinylGroupsINI, VinylBrandID, "Texture", GetDefaultVinylGroupTexture(d));
		AVinylGroup.StringHash = mINI_ReadHash(VinylGroupsINI, VinylBrandID, "String", GetDefaultVinylGroupString(d));
		sprintf(AVinylGroup.CameraInfoName, mINI_ReadString(VinylGroupsINI, VinylBrandID, "CameraInfo"));

		VinylGroups_temp.push_back(AVinylGroup); // Add to temp list
	}

	// Load from folder
	auto ExtraINIPath = CurrentWorkingDirectory / "UnlimiterData" / "VinylGroups";
	if (std::filesystem::exists(ExtraINIPath))
	{
		auto it = std::filesystem::directory_iterator(ExtraINIPath);

		for (const auto& entry : it)
		{
			if (NumVinylGroups >= MaximumVinylGroupCount) break;

			if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
			{
				auto itINIPath = entry.path();
				mINI::INIFile itINIFile(itINIPath.string());
				mINI::INIStructure itINI;
				itINIFile.read(itINI);

				AVinylGroup.Index = mINI_ReadInteger(itINI, "Group", "Index");
				AVinylGroup.TextureHash = mINI_ReadHash(itINI, "Group", "Texture");
				AVinylGroup.StringHash = mINI_ReadHash(itINI, "Group", "String");
				sprintf(AVinylGroup.CameraInfoName, mINI_ReadString(itINI, "Group", "CameraInfo"));

				// If we already have a grup with the same hash, overwrite it
				bool found = 0;

				for (int k = 1; k < VinylGroups_temp.size(); k++)
				{
					if (VinylGroups_temp[k].Index == AVinylGroup.Index) // overwrite
					{
						VinylGroups_temp[k].StringHash = AVinylGroup.StringHash;
						VinylGroups_temp[k].TextureHash = AVinylGroup.TextureHash;
						strcpy(AVinylGroup.CameraInfoName, VinylGroups_temp[k].CameraInfoName);

						found = 1;
						break;
					}
				}

				if (!found && NumVinylGroups < MaximumVinylGroupCount - 1)
				{
					VinylGroups_temp.push_back(AVinylGroup); // Add to temp list
					NumVinylGroups++;
				}
			}
		}
	}

	VinylGroups = std::move(VinylGroups_temp); // Replace global list with temp

	NumVinylGroups += 0x402;
	injector::WriteMemory<short>(0x7A5823, NumVinylGroups, true); // TranslateCustomizeCatToMarker
	injector::WriteMemory<short>(0x7AFE90, NumVinylGroups, true); // GetMarkerNameFromCategory
	injector::WriteMemory<short>(0x7B600C, NumVinylGroups, true); // CarCustomizeManager::GetUnlockHash
	injector::WriteMemory<short>(0x7BAEC3, NumVinylGroups, true); // CarCustomizeManager::IsCategoryLocked
	injector::WriteMemory<short>(0x7BAF10, NumVinylGroups, true); // CarCustomizeManager::IsCategoryLocked
	injector::WriteMemory<short>(0x7c0ae7, NumVinylGroups, true); // CustomizePaint::Setup
}

void LoadPaintGroups()
{
	PaintGroup APaintGroup;
	std::vector<PaintGroup> PaintGroups_temp;

	auto PaintGroupsINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_PaintGroups.ini";
	mINI::INIFile PaintGroupsINIFile(PaintGroupsINIPath.string());
	mINI::INIStructure PaintGroupsINI;
	PaintGroupsINIFile.read(PaintGroupsINI);

	char PaintBrandID[15];

	int NumPaintGroups = mINI_ReadInteger(PaintGroupsINI, "PaintGroups", "NumberOfPaintGroups", DefaultPaintBrandCount);
	if (NumPaintGroups > MaximumPaintBrandCount) NumPaintGroups = MaximumPaintBrandCount;

	UnifyPaints = mINI_ReadInteger(PaintGroupsINI, "PaintGroups", "UnifyPaints", 0) != 0;

	for (int i = 0; i <= NumPaintGroups; i++)
	{
		sprintf(PaintBrandID, "Group%d", i);

		APaintGroup.BrandNameHash = mINI_ReadHash(PaintGroupsINI, PaintBrandID, "BrandName", GetDefaultPaintBrandName(i));
		int d = GetMatchingDefaultPaintBrand(APaintGroup.BrandNameHash);
		APaintGroup.StringHash = mINI_ReadHash(PaintGroupsINI, PaintBrandID, "String", GetDefaultPaintBrandString(d));
		APaintGroup.AvailableForBody = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForBody", GetDefaultPaintBrandAvailableForBody(d)) != 0;
		APaintGroup.AvailableForRims = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForRims", GetDefaultPaintBrandAvailableForRims(d)) != 0;
		APaintGroup.AvailableForBrakes = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForBrakes", GetDefaultPaintBrandAvailableForBrakes(d)) != 0;
		APaintGroup.AvailableForHoses = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForHoses", GetDefaultPaintBrandAvailableForHoses(d)) != 0;
		APaintGroup.AvailableForTrunk = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForTrunk", GetDefaultPaintBrandAvailableForTrunk(d)) != 0;
		APaintGroup.AvailableForMuffler = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForMuffler", GetDefaultPaintBrandAvailableForMuffler(d)) != 0;
		APaintGroup.AvailableForVinyl = mINI_ReadInteger(PaintGroupsINI, PaintBrandID, "AvailableForVinyl", GetDefaultPaintBrandAvailableForVinyl(d)) != 0;

		PaintGroups_temp.push_back(APaintGroup); // Add to temp list
	}

	// Load from folder
	auto ExtraINIPath = CurrentWorkingDirectory / "UnlimiterData" / "PaintGroups";
	if (std::filesystem::exists(ExtraINIPath))
	{
		auto it = std::filesystem::directory_iterator(ExtraINIPath);

		for (const auto& entry : it)
		{
			if (NumPaintGroups >= MaximumPaintBrandCount) break;

			if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
			{
				auto itINIPath = entry.path();
				mINI::INIFile itINIFile(itINIPath.string());
				mINI::INIStructure itINI;
				itINIFile.read(itINI);

				APaintGroup.BrandNameHash = mINI_ReadHash(itINI, "Group", "BrandName");
				APaintGroup.StringHash = mINI_ReadHash(itINI, "Group", "String");
				APaintGroup.AvailableForBody = mINI_ReadInteger(itINI, "Group", "AvailableForBody", 1) != 0;
				APaintGroup.AvailableForRims = mINI_ReadInteger(itINI, "Group", "AvailableForRims", 0) != 0;
				APaintGroup.AvailableForBrakes = mINI_ReadInteger(itINI, "Group", "AvailableForBrakes", 0) != 0;
				APaintGroup.AvailableForHoses = mINI_ReadInteger(itINI, "Group", "AvailableForHoses", 1) != 0;
				APaintGroup.AvailableForTrunk = mINI_ReadInteger(itINI, "Group", "AvailableForTrunk", 1) != 0;
				APaintGroup.AvailableForMuffler = mINI_ReadInteger(itINI, "Group", "AvailableForMuffler", 1) != 0;
				APaintGroup.AvailableForVinyl = mINI_ReadInteger(itINI, "Group", "AvailableForVinyl", 0) != 0;

				// If we already have a grup with the same hash, overwrite it
				bool found = 0;

				for (int k = 1; k < PaintGroups_temp.size(); k++)
				{
					if (PaintGroups_temp[k].BrandNameHash == APaintGroup.BrandNameHash) // overwrite
					{
						PaintGroups_temp[k].StringHash = APaintGroup.StringHash;
						PaintGroups_temp[k].AvailableForBody = APaintGroup.AvailableForBody;
						PaintGroups_temp[k].AvailableForRims = APaintGroup.AvailableForRims;
						PaintGroups_temp[k].AvailableForBrakes = APaintGroup.AvailableForBrakes;
						PaintGroups_temp[k].AvailableForHoses = APaintGroup.AvailableForHoses;
						PaintGroups_temp[k].AvailableForTrunk = APaintGroup.AvailableForTrunk;
						PaintGroups_temp[k].AvailableForMuffler = APaintGroup.AvailableForMuffler;
						PaintGroups_temp[k].AvailableForVinyl = APaintGroup.AvailableForVinyl;

						found = 1;
						break;
					}
				}

				if (!found && NumPaintGroups < MaximumPaintBrandCount - 1)
				{
					PaintGroups_temp.push_back(APaintGroup); // Add to temp list
					NumPaintGroups++;
				}
			}
		}
	}

	// "Stock" group, last in the list but shown first: only holds the swatch that takes the paint off (ChoosePaintScreen_AddStockSwatch).
	// No paint has its brand and it isn't available for anything, so it's never the group a menu starts at (see IsPaintGroupAvailable).
	PaintGroup StockGroup = {};
	StockGroup.BrandNameHash = CT_bStringHash("UL_PAINT_STOCK");
	StockGroup.StringHash = mINI_ReadHash(PaintGroupsINI, "PaintGroups", "StockPaintString", CT_bStringHash("RIMS_BRAND_STOCK"));
	PaintStockGroupID = PaintGroups_temp.size();
	PaintGroups_temp.push_back(StockGroup);

	PaintGroups = std::move(PaintGroups_temp);
}

void LoadStarGazer()
{
	auto StarGazerINIPath = CurrentWorkingDirectory / "UnlimiterData" / "_StarGazer.ini";
	mINI::INIFile StarGazerINIFile(StarGazerINIPath.string());
	mINI::INIStructure StarGazerINI;
	StarGazerINIFile.read(StarGazerINI);

	TheStarGazer.Rep[0] = 0; // Default reputation for no stars
	int i;
	for (i = 1; i <= StarGazerMaxStars; i++)
	{
		if (i <= DefaultStarGazerMaxStars || StarGazerINI["StarGazer"].has(std::to_string(i)))
			TheStarGazer.Rep[i] = mINI_ReadInteger(StarGazerINI, "StarGazer", std::to_string(i), DefaultRepForStars[i]);
		else
		{
			TheStarGazer.Rep[i] = DefaultRepForStars[DefaultStarGazerMaxStars] + 1;
			break;
		}
	}

	TheStarGazer.MaxStars = i - 1;
	TheStarGazer.MaxRep = TheStarGazer.Rep[i - 1];
	TheStarGazer.ForceRep = mINI_ReadInteger(StarGazerINI, "StarGazer", "ForceRep", -1);
}

void LoadCameraInfo()
{
	CameraInfoFile ACameraInfoFile;
	StaticCameraInfoFile AStaticCameraInfoFile;

	std::vector<CameraInfoFile> PartCameraInfos_temp;
	std::vector<CameraInfoFile> VinylCameraInfos_temp;
	std::vector<StaticCameraInfoFile> StaticCameraInfos_temp;

	UseCameraInfo = false; // Default to false

	// Part Camera Infos
	auto it = std::filesystem::directory_iterator(CurrentWorkingDirectory / "UnlimiterData" / "CameraInfo" / "Part");

	for (const auto & entry : it)
	{
		if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
		{
			auto PartCameraInfoINIPath = entry.path();
			mINI::INIFile PartCameraInfoINIFile(PartCameraInfoINIPath.string());
			mINI::INIStructure PartCameraInfoINI;
			PartCameraInfoINIFile.read(PartCameraInfoINI);

			// Read camera info
			sprintf(ACameraInfoFile.Name, PartCameraInfoINIPath.stem().string().c_str());
			sprintf(ACameraInfoFile.InfoName, mINI_ReadString(PartCameraInfoINI, "CameraInfo", "Name"));
			ACameraInfoFile.Info.IsAnim = mINI_ReadInteger(PartCameraInfoINI, "CameraInfo", "IsAnim") != 0;
			ACameraInfoFile.Info.CarSlotID = mINI_ReadInteger(PartCameraInfoINI, "CameraInfo", "CarSlotID");
			ACameraInfoFile.Info.TurntableRot = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "TurntableRot");
			ACameraInfoFile.Info.FrontWheelRot = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "FrontWheelRot");
			ACameraInfoFile.Info.FoV = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "FoV");
			ACameraInfoFile.Info.XEye = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "XEye");
			ACameraInfoFile.Info.XLook = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "XLook");
			ACameraInfoFile.Info.YEye = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "YEye");
			ACameraInfoFile.Info.XRot = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "XRot");
			ACameraInfoFile.Info.Zoom = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "Zoom");
			ACameraInfoFile.Info.YRot = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "YRot");
			ACameraInfoFile.Info.AnimTime = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "AnimTime");
			ACameraInfoFile.Info.Focus = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "Focus");
			ACameraInfoFile.Info.UnkF = mINI_ReadFloat(PartCameraInfoINI, "CameraInfo", "UnkF");
			PartCameraInfos_temp.push_back(ACameraInfoFile);
			
		}
	}

	TheCameraInfoStuff.PartCameraInfos = std::move(PartCameraInfos_temp);
	// Fix offsets
	for (int i = 0; i < TheCameraInfoStuff.PartCameraInfos.size(); i++)
	{
		TheCameraInfoStuff.PartCameraInfos[i].Info.CameraInfoName = TheCameraInfoStuff.PartCameraInfos[i].InfoName;
	}

	// Vinyl Camera Infos
	it = std::filesystem::directory_iterator(CurrentWorkingDirectory / "UnlimiterData" / "CameraInfo" / "Vinyl");

	for (const auto& entry : it)
	{
		if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
		{
			auto VinylCameraInfoINIPath = entry.path();
			mINI::INIFile VinylCameraInfoINIFile(VinylCameraInfoINIPath.string());
			mINI::INIStructure VinylCameraInfoINI;
			VinylCameraInfoINIFile.read(VinylCameraInfoINI);

			// Read camera info
			sprintf(ACameraInfoFile.Name, VinylCameraInfoINIPath.stem().string().c_str());
			sprintf(ACameraInfoFile.InfoName, mINI_ReadString(VinylCameraInfoINI, "CameraInfo", "Name"));
			ACameraInfoFile.Info.IsAnim = mINI_ReadInteger(VinylCameraInfoINI, "CameraInfo", "IsAnim") != 0;
			ACameraInfoFile.Info.CarSlotID = mINI_ReadInteger(VinylCameraInfoINI, "CameraInfo", "CarSlotID");
			ACameraInfoFile.Info.TurntableRot = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "TurntableRot");
			ACameraInfoFile.Info.FrontWheelRot = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "FrontWheelRot");
			ACameraInfoFile.Info.FoV = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "FoV");
			ACameraInfoFile.Info.XEye = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "XEye");
			ACameraInfoFile.Info.XLook = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "XLook");
			ACameraInfoFile.Info.YEye = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "YEye");
			ACameraInfoFile.Info.XRot = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "XRot");
			ACameraInfoFile.Info.Zoom = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "Zoom");
			ACameraInfoFile.Info.YRot = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "YRot");
			ACameraInfoFile.Info.AnimTime = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "AnimTime");
			ACameraInfoFile.Info.Focus = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "Focus");
			ACameraInfoFile.Info.UnkF = mINI_ReadFloat(VinylCameraInfoINI, "CameraInfo", "UnkF");
			VinylCameraInfos_temp.push_back(ACameraInfoFile);
		}
	}

	TheCameraInfoStuff.VinylCameraInfos = std::move(VinylCameraInfos_temp);
	// Fix offsets
	for (int i = 0; i < TheCameraInfoStuff.VinylCameraInfos.size(); i++)
	{
		TheCameraInfoStuff.VinylCameraInfos[i].Info.CameraInfoName = TheCameraInfoStuff.VinylCameraInfos[i].InfoName;
	}

	// Static Camera Infos
	it = std::filesystem::directory_iterator(CurrentWorkingDirectory / "UnlimiterData" / "CameraInfo" / "Static");

	for (const auto& entry : it)
	{
		if (entry.is_regular_file() && entry.path().extension() == ".ini") // Check if .ini
		{
			auto StaticCameraInfoINIPath = entry.path();
			mINI::INIFile StaticCameraInfoINIFile(StaticCameraInfoINIPath.string());
			mINI::INIStructure StaticCameraInfoINI;
			StaticCameraInfoINIFile.read(StaticCameraInfoINI);

			// Read camera info
			sprintf(AStaticCameraInfoFile.Name, StaticCameraInfoINIPath.stem().string().c_str());
			sprintf(AStaticCameraInfoFile.InfoName, mINI_ReadString(StaticCameraInfoINI, "StaticCameraInfo", "Name"));
			AStaticCameraInfoFile.Info.TurntableRot = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "TurntableRot");
			AStaticCameraInfoFile.Info.FrontWheelRot = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "FrontWheelRot");
			AStaticCameraInfoFile.Info.FoV = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "FoV");
			AStaticCameraInfoFile.Info.XEye = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "XEye");
			AStaticCameraInfoFile.Info.XLook = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "XLook");
			AStaticCameraInfoFile.Info.YEye = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "YEye");
			AStaticCameraInfoFile.Info.XRot = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "XRot");
			AStaticCameraInfoFile.Info.Zoom = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "Zoom");
			AStaticCameraInfoFile.Info.YRot = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "YRot");
			AStaticCameraInfoFile.Info.AnimTime = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "AnimTime");
			AStaticCameraInfoFile.Info.Focus = mINI_ReadFloat(StaticCameraInfoINI, "StaticCameraInfo", "Focus");
			StaticCameraInfos_temp.push_back(AStaticCameraInfoFile);
		}
	}

	TheCameraInfoStuff.StaticCameraInfos = std::move(StaticCameraInfos_temp);

	// Fix offsets
	for (int i = 0; i < TheCameraInfoStuff.StaticCameraInfos.size(); i++)
	{
		TheCameraInfoStuff.StaticCameraInfos[i].Info.CameraInfoName = TheCameraInfoStuff.StaticCameraInfos[i].InfoName;
	}

	if (!TheCameraInfoStuff.PartCameraInfos.empty() 
		&& !TheCameraInfoStuff.VinylCameraInfos.empty() 
		&& !TheCameraInfoStuff.StaticCameraInfos.empty())
	{
		UseCameraInfo = true; // Use the info we just read
	}
	else
	{
		UseCameraInfo = false; // At least one of them is empty, use vanilla camera info
	}
}