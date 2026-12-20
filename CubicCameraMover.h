#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

struct CubicCameraMover
{
	BYTE _pad00[0x2C];
	Car* CarToFollow;
	BYTE _pad30[0x30];
};
static_assert(sizeof(CubicCameraMover) == 0x60, "CubicCameraMover size");
static_assert(offsetof(CubicCameraMover, CarToFollow) == 0x2C, "CubicCameraMover::CarToFollow");

// The driving camera moves up or down as much as the body does (RIDE_HEIGHT and the tire radii)
void __stdcall CubicCameraMover_ApplyRideHeight(CubicCameraMover* camera_mover, bVector3* eye, bVector3* target, bVector3* up)
{
	bMatrix4 stance;
	Car* car = camera_mover->CarToFollow;
	if (!car || !CarRenderInfo_GetBodyKitStance(car->pRenderInfo, &stance)) return;

	float height = stance.v3.z;
	eye->x += up->x * height;
	eye->y += up->y * height;
	eye->z += up->z * height;
	target->x += up->x * height;
	target->y += up->y * height;
	target->z += up->z * height;
}

// 0x453B44, in place of the eCreateLookAtMatrix call: eye and target are ready, the wall and road checks come after it
void __declspec(naked) CubicCameraMover_Update_RideHeightCodeCave()
{
	_asm
	{
		push dword ptr ds: [esp + 0x10] // up
		push dword ptr ds: [esp + 0x10] // target
		push dword ptr ds: [esp + 0x10] // eye
		push esi // CubicCameraMover
		call CubicCameraMover_ApplyRideHeight

		push 0x5BA9A0 // eCreateLookAtMatrix, with the same arguments
		retn
	}
}
