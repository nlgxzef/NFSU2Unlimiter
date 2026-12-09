#pragma once

struct ScreenConstructorData
{
	const char* PackageName;
	void* pPackage;
	unsigned int HelpHash;
	int field_0C;
	int Arg;
};
static_assert(sizeof(ScreenConstructorData) == 0x14, "ScreenConstructorData size");
static_assert(offsetof(ScreenConstructorData, PackageName) == 0x0, "ScreenConstructorData::PackageName");
static_assert(offsetof(ScreenConstructorData, pPackage) == 0x4, "ScreenConstructorData::pPackage");
static_assert(offsetof(ScreenConstructorData, HelpHash) == 0x8, "ScreenConstructorData::HelpHash");
static_assert(offsetof(ScreenConstructorData, field_0C) == 0xC, "ScreenConstructorData::field_0C");
static_assert(offsetof(ScreenConstructorData, Arg) == 0x10, "ScreenConstructorData::Arg");
