#pragma once

struct eView
{
	BYTE _pad000[0x4];
	int ID;
	BYTE _pad008[0x38];
	void* pCamera;
	BYTE _pad044[0x10];
	int field_54;
};
static_assert(sizeof(eView) == 0x58, "eView size");
static_assert(offsetof(eView, ID) == 0x4, "eView::ID");
static_assert(offsetof(eView, pCamera) == 0x40, "eView::pCamera");
static_assert(offsetof(eView, field_54) == 0x54, "eView::field_54");
