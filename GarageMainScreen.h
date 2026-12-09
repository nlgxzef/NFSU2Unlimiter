#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

// 0x4D855B
void __declspec(naked) GarageMainScreen_HandleTick_StaticCameraInfoCodeCave()
{
	_asm
	{
		mov edx, [edi]CarTypeInfo.Index // Car Type ID
		//mov ecx, dword ptr ds : [esi + 0x118] // SelectCarCameraMover
		call SelectCarCameraMover_GetAndMoveToNewDefaultOrientation

		push 0x4D8560
		retn
	}
}

// 0x4EAF13
void __declspec(naked) GarageMainScreen_ctor_StaticCameraInfoCodeCave()
{
	_asm
	{
		mov edx, dword ptr ds : [ebp + 0x10] // Car Type ID
		mov edx, dword ptr ds : [edx]
		//mov ecx, dword ptr ds : [esi + 0x118] // SelectCarCameraMover
		call SelectCarCameraMover_GetAndSetDefaultOrientation
		test eax, eax
		jz loc_4EAF18
		mov edi, eax

		loc_4EAF18:
		push 0x4EAF18
		retn
	}
}

// FETriggerCarEffect hands over the FrontEndRenderingCar, not a GarageMainScreen
void __fastcall GarageMainScreen_TriggerCarEffect(FrontEndRenderingCar* car, void* EDX_Unused, int car_effect, float power, int terrain_type, int unk)
{
	CarRenderInfo* car_render_info;
	int position; // eax
	bVector3 location;

	car_render_info = car->pRenderInfo;
	if (car_render_info)
	{
		position = 0;
		if (car_effect == CARFX_SKID_SMOKE || car_effect == CARFX_TIRE_SPEW || car_effect == CARFX_BLOWN_TIRE || car_effect == CARFX_DRIVE_ON_FLAT_TIRE)
			position = terrain_type >> 16;
		memset(location, 0, 12);

		CarRenderInfo_TriggerEffect(car_render_info, EDX_Unused, car_effect, power, terrain_type, position, &car->Position, &car->Orientation, &location);
	}
}