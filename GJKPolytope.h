#pragma once

struct GJKPolytope
{
	BYTE _pad000[0x14];
	int NumPoints;
};
static_assert(sizeof(GJKPolytope) == 0x18, "GJKPolytope size");
static_assert(offsetof(GJKPolytope, NumPoints) == 0x14, "GJKPolytope::NumPoints");
