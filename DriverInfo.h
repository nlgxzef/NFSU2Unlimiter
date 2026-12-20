#pragma once

struct DriverInfo
{
	char field_0;
	char UniqueDriverNumber;
	BYTE _pad002[0x2];
	int DriverType;
	BYTE _pad008[0x8];
	BYTE CurrentRideInfoData[0x8F0];
	bool bOnlineDriver;
	BYTE _pad901[0x7];
	int DesiredCarType;
	char DriverName[16];
	BYTE _pad91C[0x24];
	RideInfo* GetRideInfo() { return (RideInfo*)CurrentRideInfoData; }
};
static_assert(sizeof(DriverInfo) == 0x940, "DriverInfo size");
static_assert(offsetof(DriverInfo, UniqueDriverNumber) == 0x1, "DriverInfo::UniqueDriverNumber");
static_assert(offsetof(DriverInfo, DriverType) == 0x4, "DriverInfo::DriverType");
static_assert(offsetof(DriverInfo, CurrentRideInfoData) == 0x10, "DriverInfo::CurrentRideInfo");
static_assert(offsetof(DriverInfo, bOnlineDriver) == 0x900, "DriverInfo::bOnlineDriver");
static_assert(offsetof(DriverInfo, DesiredCarType) == 0x908, "DriverInfo::DesiredCarType");
static_assert(offsetof(DriverInfo, DriverName) == 0x90C, "DriverInfo::DriverName[16]");

#define DRIVER_TYPE_TRAFFIC 3
