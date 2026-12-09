#pragma once

#include "CarPart.h"
#include "RidePhysicsInfoStruct.h"

#pragma pack(push, 1)
struct RideInfo
{
    int Type;
    char InstanceIndex;
    char HasDash;
    char CanBeVertexDamaged;
    char SkinType;
    char _pad008[8];
    RidePhysicsInfo mPhysics;
    signed __int8 field_580;
    unsigned __int8 HydraulicsLevel;
    char _pad582[2];
    unsigned int mCompositeSkinHash;
    unsigned int mCompositeWheelHash;
    unsigned int mCompositeSpinnerHash;
    CarPart* mPartsTable[170];
    char mPartsEnabled[170];
    char _pad8E2[2];
    CarPart* PreviewPart;
    int field_8E8;
    char _pad8EC[4];
};
#pragma pack(pop)

static_assert(offsetof(RideInfo, mPhysics) == 0x10, "RideInfo::mPhysics");
static_assert(offsetof(RideInfo, HydraulicsLevel) == 0x581, "RideInfo::HydraulicsLevel");
static_assert(offsetof(RideInfo, mCompositeSkinHash) == 0x584, "RideInfo::mCompositeSkinHash");
static_assert(offsetof(RideInfo, mPartsTable) == 0x590, "RideInfo::mPartsTable");
static_assert(offsetof(RideInfo, mPartsEnabled) == 0x838, "RideInfo::mPartsEnabled");
static_assert(offsetof(RideInfo, PreviewPart) == 0x8E4, "RideInfo::PreviewPart");
static_assert(sizeof(RideInfo) == 0x8F0, "RideInfo size");
