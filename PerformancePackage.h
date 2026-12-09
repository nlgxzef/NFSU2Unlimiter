#pragma once

struct PerformancePackage
{
	int Type;
	int Level;
	unsigned int NumParts;
	BYTE PartsListData[4][0x5C];
	PerfPart* GetPart(int i) { return (PerfPart*)PartsListData[i]; }
};
static_assert(sizeof(PerformancePackage) == 0x17C, "PerformancePackage size");
static_assert(offsetof(PerformancePackage, Type) == 0x0, "PerformancePackage::Type");
static_assert(offsetof(PerformancePackage, Level) == 0x4, "PerformancePackage::Level");
static_assert(offsetof(PerformancePackage, NumParts) == 0x8, "PerformancePackage::NumParts");
static_assert(offsetof(PerformancePackage, PartsListData) == 0xC, "PerformancePackage::PartsList[4]");
