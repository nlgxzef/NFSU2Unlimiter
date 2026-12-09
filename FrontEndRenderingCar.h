#pragma once

struct FrontEndRenderingCar : bTNode<FrontEndRenderingCar>
{
	CarRenderInfo* pRenderInfo;
	BYTE _pad00C[0x4];
	BYTE mRideInfoData[0x8F0];
	int ViewID;
	void* pShaperLights;
	BYTE _pad908[0x8];
	bVector3 Position;
	bMatrix4 Orientation;
	BYTE _pad960[0x220];
	RideInfo* GetRideInfo() { return (RideInfo*)mRideInfoData; }
};
static_assert(sizeof(FrontEndRenderingCar) == 0xB80, "FrontEndRenderingCar size");
static_assert(offsetof(FrontEndRenderingCar, pRenderInfo) == 0x8, "FrontEndRenderingCar::pRenderInfo");
static_assert(offsetof(FrontEndRenderingCar, mRideInfoData) == 0x10, "FrontEndRenderingCar::mRideInfo");
static_assert(offsetof(FrontEndRenderingCar, ViewID) == 0x900, "FrontEndRenderingCar::ViewID");
static_assert(offsetof(FrontEndRenderingCar, pShaperLights) == 0x904, "FrontEndRenderingCar::pShaperLights");
static_assert(offsetof(FrontEndRenderingCar, Position) == 0x910, "FrontEndRenderingCar::Position");
static_assert(offsetof(FrontEndRenderingCar, Orientation) == 0x920, "FrontEndRenderingCar::Orientation");
