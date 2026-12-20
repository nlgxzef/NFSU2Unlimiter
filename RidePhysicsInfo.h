#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

#include "RidePhysicsInfoStruct.h"
#include "RideInfo.h" // RidePhysicsInfo lives at RideInfo::mPhysics

static_assert(sizeof(CompleatCarPhysicsInfo) == 0x610, "CompleatCarPhysicsInfo size");
static_assert(offsetof(CarTypeInfo, PhysicsInfo) == 0x110, "CarTypeInfo::PhysicsInfo");
static_assert(offsetof(CarTypeInfo, UsageType) == 0x844, "CarTypeInfo::UsageType");

inline RideInfo* RidePhysicsInfo_GetRideInfo(RidePhysicsInfo* ride_physics_info)
{
    return (RideInfo*)((BYTE*)ride_physics_info - offsetof(RideInfo, mPhysics));
}


// 0x5B4DFC: RidePhysicsInfo::RebuildPhysicsInfo, its only call. The game builds the car's physics from the car type's values,
// then the wheels take the custom attributes. The rest of RebuildPhysicsInfo is the game's own.
void __fastcall CompleatCarPhysicsInfo_BuildCarPhysicsInfo_Hook(CompleatCarPhysicsInfo* ccpi, void* EDX_Unused, CarPhysicsInfo* info, PhysicsUpgradeSpecification* upgrades, bool a4)
{
    CompleatCarPhysicsInfo_BuildCarPhysicsInfo((float*)ccpi, (float*)info, (float*)upgrades, a4);

    RidePhysicsInfo* ride_physics_info = (RidePhysicsInfo*)((BYTE*)info - offsetof(RidePhysicsInfo, mCarPhysicsInfo));
    RideInfo* ride_info = RidePhysicsInfo_GetRideInfo(ride_physics_info);
    WheelInfo* Wheels = info->Wheels; // 0 fl, 1 fr, 2 rr, 3 rl

    // Track width
    float FrontTireOffset, RearTireOffset;
    RideInfo_GetBodyTireOffsets(ride_info, &FrontTireOffset, &RearTireOffset); // the same sum the rendering uses
    Wheels[0].YRenderOffset += FrontTireOffset;
    Wheels[0].WideBodyYRenderOffset += FrontTireOffset;
    Wheels[1].YRenderOffset -= FrontTireOffset;
    Wheels[1].WideBodyYRenderOffset -= FrontTireOffset;
    Wheels[2].YRenderOffset -= RearTireOffset;
    Wheels[2].WideBodyYRenderOffset -= RearTireOffset;
    Wheels[3].YRenderOffset += RearTireOffset;
    Wheels[3].WideBodyYRenderOffset += RearTireOffset;

    // Tire width (skid marks), only from a visible wide body. Without the attribute, the car's own value stays.
    // The radius isn't set here: the suspension adds it to its compression, so a larger one can bottom the car out. It's only drawn (CarRenderInfo_GetWheelRadius).
    CarPart* WideBodyPart = ride_info->mPartsTable[CARSLOTID_WIDE_BODY];
    if (!WideBodyPart || ride_info->mPartsEnabled[CARSLOTID_WIDE_BODY] != 1) return;

    Wheels[0].Width = CarPart_GetAppliedAttributeFParam(WideBodyPart, nullptr, CT_bStringHash("FRONT_TIRE_WIDTH"), Wheels[0].Width);
    Wheels[1].Width = CarPart_GetAppliedAttributeFParam(WideBodyPart, nullptr, CT_bStringHash("FRONT_TIRE_WIDTH"), Wheels[1].Width);
    Wheels[2].Width = CarPart_GetAppliedAttributeFParam(WideBodyPart, nullptr, CT_bStringHash("REAR_TIRE_WIDTH"), Wheels[2].Width);
    Wheels[3].Width = CarPart_GetAppliedAttributeFParam(WideBodyPart, nullptr, CT_bStringHash("REAR_TIRE_WIDTH"), Wheels[3].Width);
}

// Camber of one axle: the body kit's CAMBER (both axles) plus its FRONT_CAMBER or REAR_CAMBER, then the car's [Physics] values
float RidePhysicsInfo_GetAxleCamberPercent(RidePhysicsInfo* ride_physics_info, bool rear)
{
    int CarTypeID = ride_physics_info->Type;
    float result = .0f;

	RideInfo* ride_info = RidePhysicsInfo_GetRideInfo(ride_physics_info);
	BYTE* PhysUpgSpec = (BYTE*)&ride_physics_info->mUpgrades;

	// Check body kit if it has a custom camber attribute
	CarPart* BodyKitPart = ride_info->mPartsTable[CARSLOTID_WIDE_BODY];
    if (BodyKitPart && (ride_info->mPartsEnabled[CARSLOTID_WIDE_BODY] == 1)) // check has WIDE_BODY and its visibility
    {
        result += CarPart_GetAppliedAttributeFParam(BodyKitPart, nullptr, CT_bStringHash("CAMBER"), 0.0f);
        result += CarPart_GetAppliedAttributeFParam(BodyKitPart, nullptr, rear ? CT_bStringHash("REAR_CAMBER") : CT_bStringHash("FRONT_CAMBER"), 0.0f);
	}

    // Check performance parts
    result += CarConfigs[CarTypeID].Physics.CamberStock;
    if (PhysicsUpgradeSpecification_IsPerfPartInstalled(PhysUpgSpec, PERF_PART_SU_CAMBER_KIT))
        result += CarConfigs[CarTypeID].Physics.CamberKit;
    if (PhysicsUpgradeSpecification_IsPerfPartInstalled(PhysUpgSpec, PERF_PART_SU_COIL_OVER_SUSPENSION_SYSTEM))
        result += CarConfigs[CarTypeID].Physics.CamberCoilOver;

    return result;
}

// Replaces RidePhysicsInfo::GetCamberPercent in the vanilla Render and RenderFast, which only camber the front wheels
float __fastcall RidePhysicsInfo_GetCamberPercent(RidePhysicsInfo* ride_physics_info, void* EDX_Unused)
{
    return RidePhysicsInfo_GetAxleCamberPercent(ride_physics_info, false);
}