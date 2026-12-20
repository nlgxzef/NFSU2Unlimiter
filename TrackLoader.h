#pragma once

#include "InGameFunctions.h"

// TrackLoader::LoadHandler: load every driver's car except real traffic drivers
void __declspec(naked) TrackLoader_LoadHandler_PlayerTrafficCarFixCodeCave()
{
	_asm
	{
		cmp [ecx + eax]CarTypeInfo.UsageType, 2 // traffic
		jne LoadCar
		cmp [esi]DriverInfo.DriverType, DRIVER_TYPE_TRAFFIC
		jne LoadCar

		push 0x57F6E8 // skip, the traffic manager loads it
		retn

		LoadCar :
		lea edx, [esi]DriverInfo.CurrentRideInfoData
			push 0x57F6AF
			retn
	}
}
