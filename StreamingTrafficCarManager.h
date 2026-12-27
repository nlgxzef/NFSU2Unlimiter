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

int(__thiscall* CarLoader_Load_Game)(CarLoader* loader, RideInfo* ride_info, int high_priority, int is_player_car) = (int(__thiscall*)(CarLoader*, RideInfo*, int, int))0x63BC70;
void(__thiscall* CarLoader_WaitUntilLoaded)(CarLoader* loader, int LoadedRideInfoHandle) = (void(__thiscall*)(CarLoader*, int))0x61CA50;
int(*CompositeSkin_Game)(RideInfo* ride_info) = (int(*)(RideInfo*))0x61D790;
void(__thiscall* Car_ChangeCarType_Game)(Car* car, RideInfo* ride_info) = (void(__thiscall*)(Car*, RideInfo*))0x601110;
void(__thiscall* Car_SetArtificialColour_Game)(Car* car, void* colour, int enable) = (void(__thiscall*)(Car*, void*, int))0x5ECF20;
void(__thiscall* Car_SwitchSkin_Game)(Car* car, unsigned int SkinNumber) = (void(__thiscall*)(Car*, unsigned int))0x6380C0;
CarLoader* const TheCarLoader = (CarLoader*)0x8A3288;

BYTE TheStreamingTrafficCarManager[sizeof(StreamingTrafficCarManager) + sizeof(StreamingTrafficCar) * 255]; // room for every car type, the game only had 15
static_assert(sizeof(StreamingTrafficCarManager) == 0x910, "StreamingTrafficCarManager size");

// "<CarTypeName>_SKIN<n>", or 0 for the car's own SKIN1 if it has no skin numbers
DWORD GetTrafficSkinHash(int CarTypeID, int SkinNumber)
{
	if (SkinNumber <= 0) return 0;

	char SkinNameBuf[64];
	sprintf(SkinNameBuf, "%s_SKIN%d", GetCarTypeName(CarTypeID), SkinNumber);
	return bStringHash(SkinNameBuf);
}

// 0x4127EE, 0x412B97, 0x412DFA: the skin has to be known before the car gets loaded, the loader makes its own copy of the ride
int __fastcall CarLoader_Load_TrafficCar(CarLoader* loader, void* EDX_Unused, RideInfo* ride, int high_priority, int is_player_car)
{
	ride->mCompositeSkinHash = GetTrafficSkinHash(ride->Type, ride->SkinType);
	return CarLoader_Load_Game(loader, ride, high_priority, is_player_car);
}

// 0x633C1C: traffic skins are ready to use, don't draw paint and vinyls on them
int CompositeSkin_SkipTrafficSkins(RideInfo* ride)
{
	if (CarTypeInfoArray[ride->Type].IsTraffic() && ride->mCompositeSkinHash
		&& ride->mCompositeSkinHash == GetTrafficSkinHash(ride->Type, ride->SkinType)) return 1;

	return CompositeSkin_Game(ride);
}

// Picks one of the car type's loaded skins. Keeps the current one if there is none.
void RideInfo_SetRandomTrafficSkin(RideInfo* ride)
{
	CarTypeInfo* Info = &CarTypeInfoArray[ride->Type];
	BYTE Skins[sizeof(Info->AvailableSkinNumbers)];
	int NumSkins = 0;

	for (int i = 0; i < Info->NumAvailableSkinNumbers && i < (int)sizeof(Info->AvailableSkinNumbers); i++)
	{
		DWORD SkinHash = GetTrafficSkinHash(ride->Type, Info->AvailableSkinNumbers[i]);
		if (SkinHash && GetTextureInfo(SkinHash, 0, 0)) Skins[NumSkins++] = Info->AvailableSkinNumbers[i];
	}
	if (!NumSkins) return;

	ride->SkinType = Skins[bRandom(NumSkins)];
	ride->mCompositeSkinHash = GetTrafficSkinHash(ride->Type, ride->SkinType);
}

bool Car_IsTraffic(Car* car)
{
	return car->pDriverInfo && car->pDriverInfo->DriverType == DRIVER_TYPE_TRAFFIC
		&& car->pRideInfo && CarTypeInfoArray[car->pRideInfo->Type].IsTraffic();
}

// 0x4200AB: every traffic car gets its own skin, instead of one for all cars of the same type
void __fastcall Car_ChangeCarType_RandomTrafficSkin(Car* car, void* EDX_Unused, RideInfo* ride)
{
	if (Car_IsTraffic(car))
	{
		if (ride->field_8E8) CarLoader_WaitUntilLoaded(TheCarLoader, ride->field_8E8); // LoadedRideInfoHandle, the game waits for it right after this anyway
		RideInfo_SetRandomTrafficSkin(ride);
	}

	Car_ChangeCarType_Game(car, ride);
}

// 0x42CA87: last steps of TrafficTeleporter::TeleportCar, the car is at its new place
void __fastcall Car_SetArtificialColour_RandomTrafficSkin(Car* car, void* EDX_Unused, void* colour, int enable)
{
	Car_SetArtificialColour_Game(car, colour, enable);

	if (Car_IsTraffic(car))
	{
		RideInfo_SetRandomTrafficSkin(car->pRideInfo);
		if (car->pRenderInfo) CarRenderInfo_UpdateSkin(car->pRenderInfo, car->pRideInfo->mCompositeSkinHash);
	}
}

// 0x5FB7DB: Car::DoSnapshot, replays only keep the skin number
void __fastcall Car_SwitchSkin_TrafficSkin(Car* car, void* EDX_Unused, unsigned int SkinNumber)
{
	if (!Car_IsTraffic(car))
	{
		Car_SwitchSkin_Game(car, SkinNumber);
		return;
	}

	car->pRideInfo->SkinType = SkinNumber;
	car->pRideInfo->mCompositeSkinHash = GetTrafficSkinHash(car->pRideInfo->Type, SkinNumber);
	if (car->pRenderInfo) CarRenderInfo_UpdateSkin(car->pRenderInfo, car->pRideInfo->mCompositeSkinHash);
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
