#pragma once

struct FEObject
{
	void* vtbl;
	FEObject* Next;
	FEObject* Prev;
	unsigned int GUID;
	unsigned int NameHash;
	char* pName;
	int Type;
	unsigned int Flags;
	unsigned short RenderContext;
	unsigned short ResourceIndex;
	unsigned int Handle;
	unsigned int UserParam;
	BYTE* pData;
	unsigned int DataSize;
	FEMinList Responses;
	FEMinList Scripts;
	void* pCurrentScript;
	void* Cached;
};
static_assert(sizeof(FEObject) == 0x5C, "FEObject size");
static_assert(offsetof(FEObject, vtbl) == 0x0, "FEObject::vtbl");
static_assert(offsetof(FEObject, Next) == 0x4, "FEObject::Next");
static_assert(offsetof(FEObject, Prev) == 0x8, "FEObject::Prev");
static_assert(offsetof(FEObject, GUID) == 0xC, "FEObject::GUID");
static_assert(offsetof(FEObject, NameHash) == 0x10, "FEObject::NameHash");
static_assert(offsetof(FEObject, pName) == 0x14, "FEObject::pName");
static_assert(offsetof(FEObject, Type) == 0x18, "FEObject::Type");
static_assert(offsetof(FEObject, Flags) == 0x1C, "FEObject::Flags");
static_assert(offsetof(FEObject, RenderContext) == 0x20, "FEObject::RenderContext");
static_assert(offsetof(FEObject, ResourceIndex) == 0x22, "FEObject::ResourceIndex");
static_assert(offsetof(FEObject, Handle) == 0x24, "FEObject::Handle");
static_assert(offsetof(FEObject, UserParam) == 0x28, "FEObject::UserParam");
static_assert(offsetof(FEObject, pData) == 0x2C, "FEObject::pData");
static_assert(offsetof(FEObject, DataSize) == 0x30, "FEObject::DataSize");
static_assert(offsetof(FEObject, Cached) == 0x58, "FEObject::Cached");

struct FEGroup : FEObject
{
	FEMinList Children;
};
static_assert(sizeof(FEGroup) == 0x6C, "FEGroup size");
static_assert(offsetof(FEGroup, Children) == 0x5C, "FEGroup::Children");
