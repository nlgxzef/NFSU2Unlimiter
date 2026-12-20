#pragma once

#include "stdio.h"
#include "InGameFunctions.h"
#include "RideInfoStruct.h"

struct StreamingTrafficCarManager
{
	int NumLoadedCars;
	BYTE _pad004[0xC];
	BYTE DummyRideInfoData[0x8F0];
	bTList<StreamingTrafficCar> TrafficCarList;
	int NumTrafficCarTypes;
	bool Initialized;
	BYTE _pad90D[0x3];
};
static_assert(offsetof(StreamingTrafficCarManager, TrafficCarList) == 0x900, "StreamingTrafficCarManager::TrafficCarList");

BYTE TheStreamingTrafficCarManager[0x1230 + 0x920 * 64]; // 0x1230 = (0x10, DummyRideInfo = 0x8F0, other stuff = 0x330) + 0x920 * traffic car count)

void __fastcall StreamingTrafficCarManager_ApplyRandomSkins(StreamingTrafficCarManager* manager, void* EDX_Unused)
{
	char SkinNameBuf[64];
	bTList<StreamingTrafficCar>& cars = manager->TrafficCarList;

	for (StreamingTrafficCar* car = cars.GetHead(); car != cars.EndOfList(); car = car->GetNext())
	{
		RideInfo* ride = car->GetRideInfo();
		sprintf(SkinNameBuf, "%s_SKIN%d", GetCarTypeName(ride->Type), (BYTE)ride->SkinType);

		bReleasePrintf("StreamingTrafficCarManager_ApplyRandomSkins: %p = %s\n", car, SkinNameBuf);

		ride->mCompositeSkinHash = bStringHash(SkinNameBuf);
	}
}

void __fastcall StreamingTrafficCarManager_Update(DWORD* manager, void* EDX_Unused)
{
	StreamingTrafficCarManager_Update_Game(manager);
	StreamingTrafficCarManager_ApplyRandomSkins((StreamingTrafficCarManager*)manager, EDX_Unused);
}

void __fastcall StreamingTrafficCarManager_ResetStats(DWORD* manager, void* EDX_Unused)
{
	StreamingTrafficCarManager_ResetStats_Game(manager);
	StreamingTrafficCarManager_ApplyRandomSkins((StreamingTrafficCarManager*)manager, EDX_Unused);
}

// StreamingTrafficCarManager::SetInitialDesiredCarTypes: give traffic car types to traffic drivers only
void __declspec(naked) StreamingTrafficCarManager_SetInitialDesiredCarTypes_PlayerTrafficCarFixCodeCave()
{
	_asm
	{
		mov dword ptr[esp + 0x18], ebx // original instruction (DriverInfo)
		cmp [eax + edx]CarTypeInfo.UsageType, 2
		jne NotTraffic
		cmp [ebx]DriverInfo.DriverType, DRIVER_TYPE_TRAFFIC
		jne NotTraffic

		push 0x412C8E
		retn

		NotTraffic :
		push 0x412D75
			retn
	}
}

// StreamingTrafficCarManager::UnloadEverything: reset traffic drivers' rides only
void __declspec(naked) StreamingTrafficCarManager_UnloadEverything_PlayerTrafficCarFixCodeCave()
{
	_asm
	{
		cmp [eax + ecx]CarTypeInfo.UsageType, 2
		jne NotTraffic
		cmp [edi]DriverInfo.DriverType, DRIVER_TYPE_TRAFFIC
		jne NotTraffic

		push 0x4201AC // RideInfo = DummyRideInfo
		retn

		NotTraffic :
		push 0x4201BF
			retn
	}
}
