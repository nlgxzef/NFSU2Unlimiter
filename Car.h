#pragma once

struct Car
{
	BYTE _pad000[0x10];
	struct RideInfo* pRideInfo;
	DriverInfo* pDriverInfo;
	BYTE _pad018[0x18];
	CarDriver* pControls;
	BYTE _pad034[0x8];
	void* pCollisionVolume;
	BYTE _pad040[0x3B4];
	bool WheelAttached[4];
	BYTE _pad3F8[0x2C];
	int NumWheelsOnGround;
	BYTE _pad428[0xA8];
	int Gear;
	BYTE _pad4D4[0x80];
	struct CarRenderInfo* pRenderInfo;
	BYTE _pad558[0x6C];
	char mTopology[0x314];
	BYTE _pad8D8[0x65];
	bool HeadlightsOn;
	BYTE _pad93E[0x6];
	bool BrakelightsOn;
	BYTE _pad945[0x13];
	CarDamage* pDamage;
	BYTE _pad95C[0x8];
	bool Totaled; // only ends the race in drag, but other mods can let it get set in any mode
	BYTE _pad965[0x7B];
};
static_assert(sizeof(Car) == 0x9E0, "Car size");
static_assert(offsetof(Car, pRideInfo) == 0x10, "Car::pRideInfo");
static_assert(offsetof(Car, pDriverInfo) == 0x14, "Car::pDriverInfo");
static_assert(offsetof(Car, pControls) == 0x30, "Car::pControls");
static_assert(offsetof(Car, pCollisionVolume) == 0x3C, "Car::pCollisionVolume");
static_assert(offsetof(Car, WheelAttached) == 0x3F4, "Car::WheelAttached");
static_assert(offsetof(Car, pRenderInfo) == 0x554, "Car::pRenderInfo");
static_assert(offsetof(Car, mTopology) == 0x5C4, "Car::mTopology");
static_assert(offsetof(Car, NumWheelsOnGround) == 0x424, "Car::NumWheelsOnGround");
static_assert(offsetof(Car, Gear) == 0x4D0, "Car::Gear");
static_assert(offsetof(Car, HeadlightsOn) == 0x93D, "Car::HeadlightsOn");
static_assert(offsetof(Car, BrakelightsOn) == 0x944, "Car::BrakelightsOn");
static_assert(offsetof(Car, pDamage) == 0x958, "Car::pDamage");
static_assert(offsetof(Car, Totaled) == 0x964, "Car::Totaled");
