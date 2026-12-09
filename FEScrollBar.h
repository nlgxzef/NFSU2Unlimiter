#pragma once

struct FEScrollBar
{
	bool bVertical;
	bool bResizeHandle;
	bool bHandleGrabbed;
	bool bArrowsOnly;
	BYTE _pad004[0x18];
	bVector2 vBackingPos;
	bVector2 vBackingSize;
	BYTE _pad02C[0x14];
	FEObject* pBacking;
	FEObject* pHandle;
	FEObject* pFirstArrow;
	FEObject* pSecondArrow;
	FEObject* pFirstBackingEnd;
	FEObject* pSecondBackingEnd;
};
static_assert(sizeof(FEScrollBar) == 0x58, "FEScrollBar size");
static_assert(offsetof(FEScrollBar, bVertical) == 0x0, "FEScrollBar::bVertical");
static_assert(offsetof(FEScrollBar, bResizeHandle) == 0x1, "FEScrollBar::bResizeHandle");
static_assert(offsetof(FEScrollBar, bHandleGrabbed) == 0x2, "FEScrollBar::bHandleGrabbed");
static_assert(offsetof(FEScrollBar, bArrowsOnly) == 0x3, "FEScrollBar::bArrowsOnly");
static_assert(offsetof(FEScrollBar, vBackingPos) == 0x1C, "FEScrollBar::vBackingPos");
static_assert(offsetof(FEScrollBar, vBackingSize) == 0x24, "FEScrollBar::vBackingSize");
static_assert(offsetof(FEScrollBar, pBacking) == 0x40, "FEScrollBar::pBacking");
static_assert(offsetof(FEScrollBar, pHandle) == 0x44, "FEScrollBar::pHandle");
static_assert(offsetof(FEScrollBar, pFirstArrow) == 0x48, "FEScrollBar::pFirstArrow");
static_assert(offsetof(FEScrollBar, pSecondArrow) == 0x4C, "FEScrollBar::pSecondArrow");
static_assert(offsetof(FEScrollBar, pFirstBackingEnd) == 0x50, "FEScrollBar::pFirstBackingEnd");
static_assert(offsetof(FEScrollBar, pSecondBackingEnd) == 0x54, "FEScrollBar::pSecondBackingEnd");
