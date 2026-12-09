#pragma once

struct FEWidget
{
	void* vtbl;
	bNode Link;
	bVector2 vTopLeft;
	bVector2 vSize;
	bVector2 vBackingOffset;
	FEObject* pBacking;
	bool bEnabled;
	bool bHidden;
	bool bMovedLastUpdate;
	BYTE _pad02B[0x1];
	static FEWidget* FromLink(bNode* link) { return link ? (FEWidget*)((BYTE*)link - 4) : nullptr; }
};
static_assert(sizeof(FEWidget) == 0x2C, "FEWidget size");
static_assert(offsetof(FEWidget, vtbl) == 0x0, "FEWidget::vtbl");
static_assert(offsetof(FEWidget, Link) == 0x4, "FEWidget::Link");
static_assert(offsetof(FEWidget, vTopLeft) == 0xC, "FEWidget::vTopLeft");
static_assert(offsetof(FEWidget, vSize) == 0x14, "FEWidget::vSize");
static_assert(offsetof(FEWidget, vBackingOffset) == 0x1C, "FEWidget::vBackingOffset");
static_assert(offsetof(FEWidget, pBacking) == 0x24, "FEWidget::pBacking");
static_assert(offsetof(FEWidget, bEnabled) == 0x28, "FEWidget::bEnabled");
static_assert(offsetof(FEWidget, bHidden) == 0x29, "FEWidget::bHidden");
static_assert(offsetof(FEWidget, bMovedLastUpdate) == 0x2A, "FEWidget::bMovedLastUpdate");

struct FEStatWidget : FEWidget
{
	FEObject* pTitle;
	FEObject* pData;
	bVector2 vMaxTitleSize;
	bVector2 vMaxDataSize;
	bVector2 vDataPos;
};
static_assert(sizeof(FEStatWidget) == 0x4C, "FEStatWidget size");
static_assert(offsetof(FEStatWidget, pTitle) == 0x2C, "FEStatWidget::pTitle");
static_assert(offsetof(FEStatWidget, pData) == 0x30, "FEStatWidget::pData");
static_assert(offsetof(FEStatWidget, vDataPos) == 0x44, "FEStatWidget::vDataPos");

struct PartInfoWidget : FEStatWidget
{
	PerfPart* ThePart;
};
static_assert(sizeof(PartInfoWidget) == 0x50, "PartInfoWidget size");
static_assert(offsetof(PartInfoWidget, ThePart) == 0x4C, "PartInfoWidget::ThePart");

struct BuyPerfPartWidget : FEStatWidget
{
	PerfPart* ThePart;
};
static_assert(sizeof(BuyPerfPartWidget) == 0x50, "BuyPerfPartWidget size");
static_assert(offsetof(BuyPerfPartWidget, ThePart) == 0x4C, "BuyPerfPartWidget::ThePart");

struct NoPerfPartsWidgy : FEStatWidget
{
};
static_assert(sizeof(NoPerfPartsWidgy) == 0x4C, "NoPerfPartsWidgy size");
