#pragma once

struct IconPanel
{
	void* vtbl;
	bList Options;
	IconOption* pCurrentNode;
	FEObject* pMaster;
	FEObject* pScrollRegion;
	FEObject* field_18;
	const char* pPackageName;
	const char* pButtonName;
	float fIconSpacing;
	int iIndexToAdd;
	bool bWrap;
	bool bHorizontal;
	bool bJustScrolled;
	bool bReactToInput;
	bool field_30;
	BYTE _pad031[0x3];
	int field_34;
};
static_assert(sizeof(IconPanel) == 0x38, "IconPanel size");
static_assert(offsetof(IconPanel, vtbl) == 0x0, "IconPanel::vtbl");
static_assert(offsetof(IconPanel, Options) == 0x4, "IconPanel::Options");
static_assert(offsetof(IconPanel, pCurrentNode) == 0xC, "IconPanel::pCurrentNode");
static_assert(offsetof(IconPanel, pMaster) == 0x10, "IconPanel::pMaster");
static_assert(offsetof(IconPanel, pScrollRegion) == 0x14, "IconPanel::pScrollRegion");
static_assert(offsetof(IconPanel, field_18) == 0x18, "IconPanel::field_18");
static_assert(offsetof(IconPanel, pPackageName) == 0x1C, "IconPanel::pPackageName");
static_assert(offsetof(IconPanel, pButtonName) == 0x20, "IconPanel::pButtonName");
static_assert(offsetof(IconPanel, fIconSpacing) == 0x24, "IconPanel::fIconSpacing");
static_assert(offsetof(IconPanel, iIndexToAdd) == 0x28, "IconPanel::iIndexToAdd");
static_assert(offsetof(IconPanel, bWrap) == 0x2C, "IconPanel::bWrap");
static_assert(offsetof(IconPanel, bHorizontal) == 0x2D, "IconPanel::bHorizontal");
static_assert(offsetof(IconPanel, bJustScrolled) == 0x2E, "IconPanel::bJustScrolled");
static_assert(offsetof(IconPanel, bReactToInput) == 0x2F, "IconPanel::bReactToInput");
static_assert(offsetof(IconPanel, field_30) == 0x30, "IconPanel::field_30");
static_assert(offsetof(IconPanel, field_34) == 0x34, "IconPanel::field_34");

struct IconScroller : IconPanel
{
	FEScrollBar ScrollBar;
	BYTE _pad090[0x3C];
	float fWidth;
	BYTE _pad0D0[0x4];
	float fXCenter;
	float fYCenter;
	BYTE _pad0DC[0xC];
};
static_assert(sizeof(IconScroller) == 0xE8, "IconScroller size");
static_assert(offsetof(IconScroller, ScrollBar) == 0x38, "IconScroller::ScrollBar");
static_assert(offsetof(IconScroller, fWidth) == 0xCC, "IconScroller::fWidth");
static_assert(offsetof(IconScroller, fXCenter) == 0xD4, "IconScroller::fXCenter");
static_assert(offsetof(IconScroller, fYCenter) == 0xD8, "IconScroller::fYCenter");

inline FEObject* IconPanel_AddOption(IconPanel* panel, IconOption* option)
{
	return ((FEObject*(__thiscall*)(IconPanel*, IconOption*))((void**)panel->vtbl)[2])(panel, option);
}

inline void IconPanel_SetInitialPos(IconPanel* panel, unsigned int item)
{
	((void(__thiscall*)(IconPanel*, unsigned int))((void**)panel->vtbl)[8])(panel, item);
}
