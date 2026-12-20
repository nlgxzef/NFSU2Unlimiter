#pragma once

struct eStripEntry
{
	BYTE _pad000[0x1C];
	BYTE TextureIndex;
	BYTE _pad01D[0x3];
	BYTE LightMaterialIndex;
	BYTE _pad021[0x3];
};
static_assert(sizeof(eStripEntry) == 0x24, "eStripEntry size");
static_assert(offsetof(eStripEntry, TextureIndex) == 0x1C, "eStripEntry::TextureIndex");
static_assert(offsetof(eStripEntry, LightMaterialIndex) == 0x20, "eStripEntry::LightMaterialIndex");

struct eSolidPlatInfo
{
	unsigned __int16 Version;
	unsigned __int16 StripFlags;
	unsigned __int16 NumStrips;
	unsigned __int16 NumIdxClrTable;
	unsigned int SizeofStripData;
	unsigned int DataOffset0;
	unsigned int DataOffset1;
	unsigned int DataOffset2;
	unsigned int DataOffset3;
	eStripEntry* StripEntryTable;
	unsigned __int8* StripDataStart;
};


struct eSolidPlatInterface
{
	eSolidPlatInfo* PlatInfo;
};

struct eModel; // shut up C2027

struct eTextureEntry
{
	unsigned int NameHash;
	DWORD* pTextureInfo;
};

struct eLightMaterialEntry
{
	unsigned int NameHash;
	DWORD* pLightMaterial;
};

struct eSolid : eSolidPlatInterface, bTNode<eSolid>
{
	unsigned __int8 Version;
	unsigned __int8 EndianSwapped;
	unsigned __int16 Flags;
	unsigned int NameHash;
	short NumPolys;
	short NumVerts;
	char NumBones;
	char NumTextureTableEntries;
	char NumLightMaterials;
	char NumPositionMarkerTableEntries;
	int ReferencedFrameCounter;
	float AABBMinX;
	float AABBMinY;
	float AABBMinZ;
	eTextureEntry* pTextureTable;
	float AABBMaxX;
	float AABBMaxY;
	float AABBMaxZ;
	eLightMaterialEntry* LightMaterialTable;
	bMatrix4 PivotMatrix;
	ePositionMarker* PositionMarkerTable;
	DWORD/*eNormalSmoother*/* NormalSmoother;
	bTList<eModel> ModelList;
	DWORD/*eDamageVertex*/* DamageVertexTable;
	DWORD/*eConnectivityData*/* ConnectivityData;
	float Volume;
	float Density;
	float field_0xA0;
	char Name[28];
};static_assert(offsetof(eSolid, pTextureTable) == 0x2C, "eSolid::pTextureTable");
static_assert(offsetof(eSolid, LightMaterialTable) == 0x3C, "eSolid::LightMaterialTable");
static_assert(offsetof(eSolid, NumLightMaterials) == 0x1A, "eSolid::NumLightMaterials");
static_assert(sizeof(eLightMaterialEntry) == 0x8, "eLightMaterialEntry size");

