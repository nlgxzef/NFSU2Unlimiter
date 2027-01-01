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

// 0x453B2D, before the arguments of eCreateLookAtMatrix get pushed: eye and target are ready, the wall and road checks come after it.
// The call itself (0x453B44) is left to other mods, which hook it for their own cameras
void __declspec(naked) CubicCameraMover_Update_RideHeightCodeCave()
{
	_asm
	{
		lea edx, [esp + 0x60] // up
		push edx
		lea edx, [esp + 0x34] // target (esp + 0x30)
		push edx
		lea edx, [esp + 0x48] // eye (esp + 0x40)
		push edx
		push esi // CubicCameraMover
		call CubicCameraMover_ApplyRideHeight

		lea edx, [esp + 0x60]
		push edx
		push 0x453B32
		retn
	}
}
