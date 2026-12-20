#pragma once


bool eLightMaterial_ValidPtr(void* p)
{
	uintptr_t v = (uintptr_t)p;
	return v >= 0x00010000 && v <= 0xC0000000 && !(v & 3);
}

int ShouldReplaceByMaterial = 0;
DWORD* CurrCarRenderInfo = nullptr;

DWORD* eSolid_ReplaceTextureByMaterial(eSolid* solid, eStripEntry* entry, DWORD* orig)
{
	DWORD* result = orig;

	if (!CurrCarRenderInfo) return result;
	CarRenderInfoExtra* extra = CarRenderInfo_GetExtra((CarRenderInfo*)CurrCarRenderInfo);
	if (!extra) return result;

	BYTE Index = entry->LightMaterialIndex;
	if (Index == 0xFF) return result;

	int Count = solid->NumLightMaterials;
	eLightMaterialEntry* Table = solid->LightMaterialTable;

	if (Count <= 0 || Index >= Count || !eLightMaterial_ValidPtr(Table)) return result;

	DWORD SourceMaterialHash = Table[Index].NameHash;

	switch (SourceMaterialHash)
	{
	case CT_bStringHash("RUBBER"):
		result = extra->pTireTextureInfo ? extra->pTireTextureInfo : orig;
		break;
	default:
		break;
	}

	return result;
}

// Rotating brake discs (RotatingBrakeDiscs, CarRenderInfo_Render rewrite)
// Brake models hold the rotor and the caliper together. When a car has RotatingBrakeDiscs on, each brake is drawn twice:
// once with the rotor strips hidden (still, on the brake matrix) and once with everything else hidden (spinning, on the tire matrix).
// The strips are hidden in eViewPlatInterface::Render, where the game already skips strips textured with DEFAULTALPHA.
#define STRINGHASH_BRAKEDISC CT_bStringHash("BRAKEDISC")
#define STRINGHASH_GOLDROTOR CT_bStringHash("GOLDROTOR")

enum BrakeRenderPass
{
	BRAKE_RENDER_PASS_ALL = 0,
	BRAKE_RENDER_PASS_CALIPER = 1,
	BRAKE_RENDER_PASS_ROTOR = 2,
};

int CurrentBrakeRenderPass = BRAKE_RENDER_PASS_ALL;

// A strip is part of the rotor if it has one of the game's rotor light materials (BRAKEDISC, GOLDROTOR, as CARS\BRAKES\GEOMETRY.BIN uses them).
bool eSolid_IsBrakeRotorStrip(eSolid* solid, eStripEntry* entry)
{
	BYTE Index = entry->LightMaterialIndex;
	if (Index == 0xFF) return false;

	int Count = solid->NumLightMaterials;
	eLightMaterialEntry* Table = solid->LightMaterialTable;
	if (Count <= 0 || Index >= Count || !eLightMaterial_ValidPtr(Table)) return false;

	DWORD Hash = Table[Index].NameHash;
	return Hash == STRINGHASH_BRAKEDISC || Hash == STRINGHASH_GOLDROTOR;
}

bool __cdecl eViewPlatInterface_Render_ShouldSkipBrakeStrip(eSolid* solid, eStripEntry* entry)
{
	bool IsRotor = eSolid_IsBrakeRotorStrip(solid, entry);
	return CurrentBrakeRenderPass == BRAKE_RENDER_PASS_ROTOR ? !IsRotor : IsRotor;
}

// 0x5C5A94: eViewPlatInterface::Render, per strip, before the DEFAULTALPHA check
// eax = eSolid, edx = the strip's texture index, esi = the strip (eStripEntry). Picks the strip's texture (material-based replacement for wheels),
// then skips the strip (0x5C5BB3, as the DEFAULTALPHA check does) when it doesn't belong to the brake pass being drawn.
void __declspec(naked) eViewPlatInterface_Render_MatBasedReplacementCodeCave()
{
	__asm
	{
		mov ecx, [eax]eSolid.pTextureTable;
		mov ebp, [ecx + edx * 8]eTextureEntry.pTextureInfo;

		mov ecx, ShouldReplaceByMaterial;
		test ecx, ecx;
		jz keep;

		push eax;
		push edx;

		push ebp;		// the texture this mesh would have drawn with
		push esi;		// the mesh entry
		push eax;		// the eSolid
		call eSolid_ReplaceTextureByMaterial;
		add esp, 0x0C;

		mov ebp, eax;

		pop edx;
		pop eax;

	keep:
		mov ecx, CurrentBrakeRenderPass;
		test ecx, ecx;
		jz draw;

		push eax;
		push edx;

		push esi;		// the mesh entry
		push eax;		// the eSolid
		call eViewPlatInterface_Render_ShouldSkipBrakeStrip;
		add esp, 0x08;
		mov cl, al;

		pop edx;
		pop eax;

		test cl, cl;
		jnz skip;

	draw:
		push 0x5C5A9B;
		retn

	skip:
		push 0x5C5BB3;
		retn
	}
}

void(__thiscall* eViewPlatInterface_Render)(DWORD* view, eModel* model, bMatrix4* local_to_world, DWORD* light_context, unsigned int flags, bMatrix4* blending_matricies) = (void(__thiscall*)(DWORD*, eModel*, bMatrix4*, DWORD*, unsigned int, bMatrix4*))0x5C5930;
void __fastcall eViewPlatInterface_RenderWheel(DWORD* view, DWORD* CarRenderInfo, eModel* model, bMatrix4* local_to_world, DWORD* light_context, unsigned int flags, bMatrix4* blending_matricies)
{
	ShouldReplaceByMaterial = 1;
	eViewPlatInterface_Render(view, model, local_to_world, light_context, flags, blending_matricies);
	ShouldReplaceByMaterial = 0;
}

// 0x6162FD
void __declspec(naked) CarRenderInfo_RenderFast_GetCurrCRICodeCave()
{
	_asm
	{
		mov ecx, ebx
		mov dword ptr ds: [esp + 0x70], edi // CRI
		mov CurrCarRenderInfo, edi

		push 0x616303
		retn
	}
}

// 0x620AF8
void __declspec(naked) CarRenderInfo_Render_GetCurrCRICodeCave()
{
	_asm
	{
		push edi
		mov dword ptr ds : [esp + 0x58] , esi // CRI
		mov CurrCarRenderInfo, esi

		push 0x620AFD
		retn
	}
}