#pragma once

struct CarAnimRenderInfo
{
	BYTE _pad000[0x8];
	CarAnimScene* pScene;
};
static_assert(sizeof(CarAnimRenderInfo) == 0xC, "CarAnimRenderInfo size");
static_assert(offsetof(CarAnimRenderInfo, pScene) == 0x8, "CarAnimRenderInfo::pScene");
