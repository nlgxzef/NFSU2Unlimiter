#pragma once

struct ThumbnailNode
{
	void* vtbl;
	bNode Link;
	unsigned int Item;
	FEObject* FEngObject;
	float XPos;
	float YPos;
	unsigned int OriginalColor;
	bool IsGreyOut;
	bool IsFlashable;
	bool Locked;
	bool field_23;
	float OrigWidth;
	float OrigHeight;
	static ThumbnailNode* FromLink(bNode* link) { return link ? (ThumbnailNode*)((BYTE*)link - 4) : nullptr; }
};
static_assert(sizeof(ThumbnailNode) == 0x2C, "ThumbnailNode size");
static_assert(offsetof(ThumbnailNode, vtbl) == 0x0, "ThumbnailNode::vtbl");
static_assert(offsetof(ThumbnailNode, Link) == 0x4, "ThumbnailNode::Link");
static_assert(offsetof(ThumbnailNode, Item) == 0xC, "ThumbnailNode::Item");
static_assert(offsetof(ThumbnailNode, FEngObject) == 0x10, "ThumbnailNode::FEngObject");
static_assert(offsetof(ThumbnailNode, XPos) == 0x14, "ThumbnailNode::XPos");
static_assert(offsetof(ThumbnailNode, YPos) == 0x18, "ThumbnailNode::YPos");
static_assert(offsetof(ThumbnailNode, OriginalColor) == 0x1C, "ThumbnailNode::OriginalColor");
static_assert(offsetof(ThumbnailNode, IsGreyOut) == 0x20, "ThumbnailNode::IsGreyOut");
static_assert(offsetof(ThumbnailNode, IsFlashable) == 0x21, "ThumbnailNode::IsFlashable");
static_assert(offsetof(ThumbnailNode, Locked) == 0x22, "ThumbnailNode::Locked");
static_assert(offsetof(ThumbnailNode, field_23) == 0x23, "ThumbnailNode::field_23");
static_assert(offsetof(ThumbnailNode, OrigWidth) == 0x24, "ThumbnailNode::OrigWidth");
static_assert(offsetof(ThumbnailNode, OrigHeight) == 0x28, "ThumbnailNode::OrigHeight");

struct CategoryNode : ThumbnailNode
{
	unsigned int NameHash;
	CarPart* CurrentPart;
	bool SnapToInstalledPart;
	BYTE _pad035[0x3];
	bTList<SelectablePart> PartsList;
};
static_assert(sizeof(CategoryNode) == 0x40, "CategoryNode size");
static_assert(offsetof(CategoryNode, NameHash) == 0x2C, "CategoryNode::NameHash");
static_assert(offsetof(CategoryNode, CurrentPart) == 0x30, "CategoryNode::CurrentPart");
static_assert(offsetof(CategoryNode, SnapToInstalledPart) == 0x34, "CategoryNode::SnapToInstalledPart");
static_assert(offsetof(CategoryNode, PartsList) == 0x38, "CategoryNode::PartsList");

struct PartNode : ThumbnailNode
{
	CarPart* ThePart;
};
static_assert(sizeof(PartNode) == 0x30, "PartNode size");
static_assert(offsetof(PartNode, ThePart) == 0x2C, "PartNode::ThePart");

struct IconOption : ThumbnailNode
{
	unsigned int NameHash;
	unsigned int DescHash;
	float fScaleToPcnt;
	float fScaleStartSecs;
	float fScaleDurSecs;
	float fScaleAtStart;
	bool bAnimComplete;
	bool bReactImmediately;
	BYTE _pad046[0x2];
};
static_assert(sizeof(IconOption) == 0x48, "IconOption size");
static_assert(offsetof(IconOption, NameHash) == 0x2C, "IconOption::NameHash");
static_assert(offsetof(IconOption, DescHash) == 0x30, "IconOption::DescHash");
static_assert(offsetof(IconOption, fScaleToPcnt) == 0x34, "IconOption::fScaleToPcnt");
static_assert(offsetof(IconOption, fScaleStartSecs) == 0x38, "IconOption::fScaleStartSecs");
static_assert(offsetof(IconOption, fScaleDurSecs) == 0x3C, "IconOption::fScaleDurSecs");
static_assert(offsetof(IconOption, fScaleAtStart) == 0x40, "IconOption::fScaleAtStart");
static_assert(offsetof(IconOption, bAnimComplete) == 0x44, "IconOption::bAnimComplete");
static_assert(offsetof(IconOption, bReactImmediately) == 0x45, "IconOption::bReactImmediately");

struct RimsCategory : IconOption
{
	unsigned int RimBrand;
	bTList<SelectablePart> RimsList;
};
static_assert(sizeof(RimsCategory) == 0x54, "RimsCategory size");
static_assert(offsetof(RimsCategory, RimBrand) == 0x48, "RimsCategory::RimBrand");
static_assert(offsetof(RimsCategory, RimsList) == 0x4C, "RimsCategory::RimsList");

struct CustomizeCategoryThing : IconOption
{
	int Category;
};
static_assert(sizeof(CustomizeCategoryThing) == 0x4C, "CustomizeCategoryThing size");
static_assert(offsetof(CustomizeCategoryThing, Category) == 0x48, "CustomizeCategoryThing::Category");

struct PerfCategoryThing : IconOption
{
	int PerfPackageType;
};
static_assert(sizeof(PerfCategoryThing) == 0x4C, "PerfCategoryThing size");
static_assert(offsetof(PerfCategoryThing, PerfPackageType) == 0x48, "PerfCategoryThing::PerfPackageType");

struct TuningCategoryOption : IconOption
{
	int TuningCategory;
};
static_assert(sizeof(TuningCategoryOption) == 0x4C, "TuningCategoryOption size");
static_assert(offsetof(TuningCategoryOption, TuningCategory) == 0x48, "TuningCategoryOption::TuningCategory");

struct PaintShopCategoryOption : IconOption
{
	int PaintCategory;
	int field_4C;
};
static_assert(sizeof(PaintShopCategoryOption) == 0x50, "PaintShopCategoryOption size");
static_assert(offsetof(PaintShopCategoryOption, PaintCategory) == 0x48, "PaintShopCategoryOption::PaintCategory");
static_assert(offsetof(PaintShopCategoryOption, field_4C) == 0x4C, "PaintShopCategoryOption::field_4C");

struct PaintSelectionThing : IconOption
{
	CAR_SLOT_ID SlotID;
};
static_assert(sizeof(PaintSelectionThing) == 0x4C, "PaintSelectionThing size");
static_assert(offsetof(PaintSelectionThing, SlotID) == 0x48, "PaintSelectionThing::SlotID");

struct PerfMenuStartTuning : IconOption
{
};
static_assert(sizeof(PerfMenuStartTuning) == 0x48, "PerfMenuStartTuning size");

struct PSPurchaseSetup : IconOption
{
};
static_assert(sizeof(PSPurchaseSetup) == 0x48, "PSPurchaseSetup size");

struct DecalCategoryOption : IconOption
{
	int OptionID;
	bool field_4C;
	BYTE _pad04D[0x3];
	int field_50;
};
static_assert(sizeof(DecalCategoryOption) == 0x54, "DecalCategoryOption size");
static_assert(offsetof(DecalCategoryOption, OptionID) == 0x48, "DecalCategoryOption::OptionID");
static_assert(offsetof(DecalCategoryOption, field_4C) == 0x4C, "DecalCategoryOption::field_4C");
static_assert(offsetof(DecalCategoryOption, field_50) == 0x50, "DecalCategoryOption::field_50");

struct PPCustomizePackage : IconOption
{
	int OptionKind;
};
static_assert(sizeof(PPCustomizePackage) == 0x4C, "PPCustomizePackage size");
static_assert(offsetof(PPCustomizePackage, OptionKind) == 0x48, "PPCustomizePackage::OptionKind");

struct PPPackage : PPCustomizePackage
{
	PerformancePackage* ThePackage;
};
static_assert(sizeof(PPPackage) == 0x50, "PPPackage size");
static_assert(offsetof(PPPackage, ThePackage) == 0x4C, "PPPackage::ThePackage");

struct PPReturnToStock : PPCustomizePackage
{
};
static_assert(sizeof(PPReturnToStock) == 0x4C, "PPReturnToStock size");

struct IceSelectionThing : IconOption
{
	CAR_SLOT_ID SlotID;
	int field_4C;
	bool field_50;
	BYTE _pad051[0x3];
	int AnimLocation;
	const char* BrowserPackageName;
};
static_assert(sizeof(IceSelectionThing) == 0x5C, "IceSelectionThing size");
static_assert(offsetof(IceSelectionThing, SlotID) == 0x48, "IceSelectionThing::SlotID");
static_assert(offsetof(IceSelectionThing, field_4C) == 0x4C, "IceSelectionThing::field_4C");
static_assert(offsetof(IceSelectionThing, field_50) == 0x50, "IceSelectionThing::field_50");
static_assert(offsetof(IceSelectionThing, AnimLocation) == 0x54, "IceSelectionThing::AnimLocation");
static_assert(offsetof(IceSelectionThing, BrowserPackageName) == 0x58, "IceSelectionThing::BrowserPackageName");

struct IceCategoryThing : IceSelectionThing
{
	int IceCategory;
};
static_assert(sizeof(IceCategoryThing) == 0x60, "IceCategoryThing size");
static_assert(offsetof(IceCategoryThing, IceCategory) == 0x5C, "IceCategoryThing::IceCategory");

struct IceCategoryTrunkThing : IceCategoryThing
{
};
static_assert(sizeof(IceCategoryTrunkThing) == 0x60, "IceCategoryTrunkThing size");

inline void IconOption_Init(IconOption* option, unsigned int vtbl, unsigned int icon, unsigned int name, unsigned int desc, bool locked, bool ReactImmediately)
{
	option->vtbl = (void*)vtbl;
	option->Item = icon;
	option->FEngObject = nullptr;
	option->XPos = 0.0f;
	option->YPos = 0.0f;
	option->IsGreyOut = false;
	option->IsFlashable = true;
	option->Locked = locked;
	option->field_23 = false;
	option->NameHash = name;
	option->DescHash = desc;
	option->fScaleToPcnt = 1.0f;
	option->fScaleStartSecs = 1.0f;
	option->fScaleDurSecs = 1.0f;
	option->fScaleAtStart = 1.0f;
	option->bAnimComplete = true;
	option->bReactImmediately = ReactImmediately;
}
