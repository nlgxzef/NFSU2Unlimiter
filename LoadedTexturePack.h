#pragma once

struct LoadedTexturePack : bTNode<LoadedTexturePack>
{
	char Filename[0x48];
	short NumInstances;
	char LoadState;
	char field_53;
	int MaxHeaderSize;
	void* pHeader;
};
static_assert(sizeof(LoadedTexturePack) == 0x5C, "LoadedTexturePack size");
static_assert(offsetof(LoadedTexturePack, Filename) == 0x8, "LoadedTexturePack::Filename");
static_assert(offsetof(LoadedTexturePack, NumInstances) == 0x50, "LoadedTexturePack::NumInstances");
static_assert(offsetof(LoadedTexturePack, LoadState) == 0x52, "LoadedTexturePack::LoadState");
static_assert(offsetof(LoadedTexturePack, pHeader) == 0x58, "LoadedTexturePack::pHeader");
