#pragma once

struct ThumbnailScroller
{
	void* vtbl;
	bList NodeList;
	ThumbnailNode* CurrentNode;
	void* AnimateCubic;
	const char* PackageName;
	const char* GroupName;
	FEObject* MasterObject;
	BYTE _pad020[0xC];
	bool field_2C;
	BYTE _pad02D[0x2];
	bool field_2F;
	bool field_30;
	bool field_31;
	BYTE _pad032[0x2];
	int Alignment;
	BYTE _pad038[0x10];
	float MasterWidth;
	float MasterHeight;
	BYTE _pad050[0x8];
	float SelectedX;
	float SelectedY;
	int field_60;
	ThumbnailNode* GetHead() { return NodeList.IsEmpty() ? nullptr : ThumbnailNode::FromLink(NodeList.GetHead()); }
	ThumbnailNode* GetTail() { return NodeList.IsEmpty() ? nullptr : ThumbnailNode::FromLink(NodeList.GetTail()); }
};
static_assert(sizeof(ThumbnailScroller) == 0x64, "ThumbnailScroller size");
static_assert(offsetof(ThumbnailScroller, vtbl) == 0x0, "ThumbnailScroller::vtbl");
static_assert(offsetof(ThumbnailScroller, NodeList) == 0x4, "ThumbnailScroller::NodeList");
static_assert(offsetof(ThumbnailScroller, CurrentNode) == 0xC, "ThumbnailScroller::CurrentNode");
static_assert(offsetof(ThumbnailScroller, AnimateCubic) == 0x10, "ThumbnailScroller::AnimateCubic");
static_assert(offsetof(ThumbnailScroller, PackageName) == 0x14, "ThumbnailScroller::PackageName");
static_assert(offsetof(ThumbnailScroller, GroupName) == 0x18, "ThumbnailScroller::GroupName");
static_assert(offsetof(ThumbnailScroller, MasterObject) == 0x1C, "ThumbnailScroller::MasterObject");
static_assert(offsetof(ThumbnailScroller, field_2C) == 0x2C, "ThumbnailScroller::field_2C");
static_assert(offsetof(ThumbnailScroller, field_2F) == 0x2F, "ThumbnailScroller::field_2F");
static_assert(offsetof(ThumbnailScroller, field_30) == 0x30, "ThumbnailScroller::field_30");
static_assert(offsetof(ThumbnailScroller, field_31) == 0x31, "ThumbnailScroller::field_31");
static_assert(offsetof(ThumbnailScroller, Alignment) == 0x34, "ThumbnailScroller::Alignment");
static_assert(offsetof(ThumbnailScroller, MasterWidth) == 0x48, "ThumbnailScroller::MasterWidth");
static_assert(offsetof(ThumbnailScroller, MasterHeight) == 0x4C, "ThumbnailScroller::MasterHeight");
static_assert(offsetof(ThumbnailScroller, SelectedX) == 0x58, "ThumbnailScroller::SelectedX");
static_assert(offsetof(ThumbnailScroller, SelectedY) == 0x5C, "ThumbnailScroller::SelectedY");
static_assert(offsetof(ThumbnailScroller, field_60) == 0x60, "ThumbnailScroller::field_60");
