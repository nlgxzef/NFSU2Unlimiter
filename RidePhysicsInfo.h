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


void __fastcall RidePhysicsInfo_RebuildPhysicsInfo(RidePhysicsInfo* ride_physics_info, void* EDX_Unused, int PhysicsType, bool ShouldComputeMiscStats, float a4)
{
    CarTypeInfo* car_type; // edi
    float v6; // st7
    float v7; // st6
    float v8; // st7
    char v9; // cl
    int v10; // edx
    float v11; // [esp+4h] [ebp-8h]
    CompleatCarPhysicsInfo ccpi; // copy of the car type's physics values
    float a4a; // [esp+18h] [ebp+Ch]

    float* PerformanceClassRange = (float*)_PerformanceClassRange;
    float flt_7A1A80 = *(float*)0x7A1A80;

    if (ride_physics_info->Type != -1)
    {
        car_type = (CarTypeInfo*)GetCarTypeInfo(ride_physics_info->Type);

        memcpy(&ccpi, &car_type->PhysicsInfo, sizeof(ccpi));
        WheelInfo* Wheels = ccpi.BasePhysicsInfo.Wheels; // 0 fl, 1 fr, 2 rr, 3 rl

        // get wheel offsets from rideinfo + custom attr
        RideInfo* ride_info = RidePhysicsInfo_GetRideInfo(ride_physics_info);
        CarPart* FenderPart = ride_info->mPartsTable[CARSLOTID_FENDER]; // FENDER
        CarPart* QuarterPart = ride_info->mPartsTable[CARSLOTID_QUARTER]; // QUARTER
        CarPart* WideBodyPart = ride_info->mPartsTable[CARSLOTID_WIDE_BODY]; // WIDE_BODY

        // Check our custom attributes for track width
        float FrontTireOffset = 0;
        float RearTireOffset = 0;
        float FrontTireWidth = Wheels[0].Width;
        float RearTireWidth = Wheels[2].Width;
        float FrontTireRadius = Wheels[0].Radius;
        float RearTireRadius = Wheels[2].Radius;

		bool HasWideBody = WideBodyPart && (ride_info->mPartsEnabled[CARSLOTID_WIDE_BODY] == 1);

        if (HasWideBody) // check has WIDE_BODY and its visibility
        {
            FrontTireOffset = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("FRONT_TIRE_OFFSET"), 0.0f);
            RearTireOffset = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("REAR_TIRE_OFFSET"), 0.0f);

            FrontTireWidth = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("FRONT_TIRE_WIDTH"), -1.0f);
            RearTireWidth = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("REAR_TIRE_WIDTH"), -1.0f);

            FrontTireRadius = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("FRONT_TIRE_RADIUS"), -1.0f);
            RearTireRadius = CarPart_GetAppliedAttributeFParam(WideBodyPart, EDX_Unused, CT_bStringHash("REAR_TIRE_RADIUS"), -1.0f);
        }

        bool TakeBodyOffsets = AccumulateTireOffsets || !HasWideBody;
        
        if (TakeBodyOffsets && FenderPart && (ride_info->mPartsEnabled[CARSLOTID_FENDER] == 1)) // check has FENDER and its visibility
        {
            FrontTireOffset += CarPart_GetAppliedAttributeFParam(FenderPart, EDX_Unused, CT_bStringHash("FRONT_TIRE_OFFSET"), 0.0f);
        }
        if (TakeBodyOffsets && QuarterPart && (ride_info->mPartsEnabled[CARSLOTID_QUARTER] == 1)) // check has QUARTER and its visibility
        {
            RearTireOffset += CarPart_GetAppliedAttributeFParam(QuarterPart, EDX_Unused, CT_bStringHash("REAR_TIRE_OFFSET"), 0.0f);
        }
        

        // Set wheel offsets
        Wheels[0].YRenderOffset += FrontTireOffset;
        Wheels[0].WideBodyYRenderOffset += FrontTireOffset;
        Wheels[1].YRenderOffset -= FrontTireOffset;
        Wheels[1].WideBodyYRenderOffset -= FrontTireOffset;
        Wheels[2].YRenderOffset -= RearTireOffset;
        Wheels[2].WideBodyYRenderOffset -= RearTireOffset;
        Wheels[3].YRenderOffset += RearTireOffset;
        Wheels[3].WideBodyYRenderOffset += RearTireOffset;

		// Set tire widths
        if (FrontTireWidth != -1.0f)
        {
            Wheels[0].Width = FrontTireWidth; // fl
            Wheels[1].Width = FrontTireWidth; // fr
        }
        if (RearTireWidth != -1.0f)
        {
            Wheels[2].Width = RearTireWidth; // rr
            Wheels[3].Width = RearTireWidth; // rl
        }
        
		// Set tire radius
        if (FrontTireRadius != -1.0f)
        {
            Wheels[0].Radius = FrontTireRadius; // fl
            Wheels[1].Radius = FrontTireRadius; // fr
        }
        if (RearTireRadius != -1.0f)
        {
            Wheels[2].Radius = RearTireRadius; // rr
            Wheels[3].Radius = RearTireRadius; // rl
        }
		

        float* CarPhysicsInfoPtr = (float*)&ride_physics_info->mCarPhysicsInfo;
        float* UpgradesPtr = (float*)&ride_physics_info->mUpgrades;
        float* AccelerationTablePtr = (float*)&ride_physics_info->AccelerationTable;

        CompleatCarPhysicsInfo_BuildCarPhysicsInfo((float*)&ccpi, CarPhysicsInfoPtr, UpgradesPtr, a4);
        CompleatCarPhysicsInfo_ApplyJunkmanUpgrades((float*)&ccpi, CarPhysicsInfoPtr, UpgradesPtr);
        if (CustomPhysicsSpec_GetNumActiveTunings((DWORD*)&ride_physics_info->mCustomSpec) > 0)
            CustomPhysicsSpec_RebuildCustomTunings((DWORD*)&ride_physics_info->mCustomSpec);
        MakeAccelerationTable(AccelerationTablePtr, (float*)ride_physics_info);
        if (car_type->UsageType)
        {
            ride_physics_info->CarClass = 3;
        }
        else
        {
            v11 = 0.0;
            a4a = ride_physics_info->AccelerationTable.__base.MinArg;
            if (a4a <= ride_physics_info->AccelerationTable.__base.MaxArg)
            {
                do
                {
                    v6 = Table_GetValue(AccelerationTablePtr, a4a);
                    v7 = a4a * ride_physics_info->mCarPhysicsInfo.Aero.Drag * a4a / ride_physics_info->mCarPhysicsInfo.Body.Mass;
                    if (v6 < v7)
                        break;
                    v11 = (v6 - v7) * flt_7A1A80 + v11;
                    v8 = flt_7A1A80 + a4a;
                    a4a = v8;
                } while (v8 <= ride_physics_info->AccelerationTable.__base.MaxArg);
            }
            ride_physics_info->field_008 = v11;
            v9 = 3;
            v10 = 3;
            while (v11 <= PerformanceClassRange[v10])
            {
                if (--v10 < 0)
                    goto LABEL_13;
            }
            v9 = 3 - v10;
        LABEL_13:
            ride_physics_info->CarClass = v9;                // CalculateCarClass
            if (ShouldComputeMiscStats)
                RidePhysicsInfo_ComputeMiscStats((DWORD*)ride_physics_info);
        }
        switch (PhysicsType)
        {
        case 3:
            CompleatCarPhysicsInfo_TuneForDrift((float*)&ccpi, CarPhysicsInfoPtr, UpgradesPtr);
            MakeAccelerationTable(AccelerationTablePtr, (float*)ride_physics_info);
            break;
        case 10:
        case 5:
            CompleatCarPhysicsInfo_TuneForShortTrack((float*)&ccpi, CarPhysicsInfoPtr, UpgradesPtr);
            MakeAccelerationTable(AccelerationTablePtr, (float*)ride_physics_info);
            break;
        case 2:
            CompleatCarPhysicsInfo_TuneForDragRace((float*)&ccpi, CarPhysicsInfoPtr, UpgradesPtr);
            MakeAccelerationTable(AccelerationTablePtr, (float*)ride_physics_info);
            break;
        }
    }
}

float __fastcall RidePhysicsInfo_GetCamberPercent(RidePhysicsInfo* ride_physics_info, void* EDX_Unused)
{
    int CarTypeID = ride_physics_info->Type;
    float result = .0f;

	RideInfo* ride_info = RidePhysicsInfo_GetRideInfo(ride_physics_info);
	BYTE* PhysUpgSpec = (BYTE*)&ride_physics_info->mUpgrades;

	// Check body kit if it has a custom camber attribute
	CarPart* BodyKitPart = ride_info->mPartsTable[CARSLOTID_WIDE_BODY];
    if (BodyKitPart && (ride_info->mPartsEnabled[CARSLOTID_WIDE_BODY] == 1)) // check has WIDE_BODY and its visibility
    {
        result += CarPart_GetAppliedAttributeFParam(BodyKitPart, EDX_Unused, CT_bStringHash("CAMBER"), 0.0f);
	}

    // Check performance parts
    result += CarConfigs[CarTypeID].Physics.CamberStock;
    if (PhysicsUpgradeSpecification_IsPerfPartInstalled(PhysUpgSpec, PERF_PART_SU_CAMBER_KIT))
        result += CarConfigs[CarTypeID].Physics.CamberKit;
    if (PhysicsUpgradeSpecification_IsPerfPartInstalled(PhysUpgSpec, PERF_PART_SU_COIL_OVER_SUSPENSION_SYSTEM))
        result += CarConfigs[CarTypeID].Physics.CamberCoilOver;

    return result;
}