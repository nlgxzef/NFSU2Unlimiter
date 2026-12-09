#pragma once

struct NitrousGauge
{
	BYTE _pad000[0x20];
	FEObject* pNosMeter;
	BYTE _pad024[0x8];
	unsigned int Colour;
	unsigned int Colour2;
	BYTE _pad034[0x4];
};
static_assert(sizeof(NitrousGauge) == 0x38, "NitrousGauge size");
static_assert(offsetof(NitrousGauge, pNosMeter) == 0x20, "NitrousGauge::pNosMeter");
static_assert(offsetof(NitrousGauge, Colour) == 0x2C, "NitrousGauge::Colour");
static_assert(offsetof(NitrousGauge, Colour2) == 0x30, "NitrousGauge::Colour2");

DWORD*(__thiscall* NitrousGauge_ctor_Game)(DWORD* NitrousGauge, char const* PackageName, int player_num) = (DWORD*(__thiscall*)(DWORD*, char const*, int))0x4F6A90;
DWORD* __fastcall NitrousGauge_ctor_Hook(NitrousGauge* gauge, void* EDX_Unused, char const* PackageName, int player_num)
{
	DWORD* result = NitrousGauge_ctor_Game((DWORD*)gauge, PackageName, player_num);

	// Change color of Nitrous Gauge based on Exhaust Flame color
	DriverInfo* driver = RaceParameters_GetDriverInfoByPlayerNumber((DWORD*)_TheRaceParameters, player_num);
	if (driver)
	{
		RideInfo* ride = driver->GetRideInfo();
		if (ride)
		{
			DWORD* Part = RideInfo_GetPart(ride, CARSLOTID_UL_EXHAUST_FLAME); // get Exhaust Flame
			if (Part && ((CarPart*)Part)->PartNameHash != CT_bStringHash("VINYL_L1_COLOR01")) // First color is unused
			{

				BYTE r = Clamp(CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("RED"), 0), 0, 255);
				BYTE g = Clamp(CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("GREEN"), 0xB4), 0, 255);
				BYTE b = Clamp(CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("BLUE"), 0xFA), 0, 255);
				BYTE a = 0x96; // Default alpha

				// BGRA, the dim colour at half brightness
				gauge->Colour = (b / 2) | ((g / 2) << 8) | ((r / 2) << 16) | ((unsigned int)a << 24);
				gauge->Colour2 = b | (g << 8) | (r << 16) | ((unsigned int)a << 24);

				// Fix color of NOS_LINE object
				FEngSetColor((DWORD*)gauge->pNosMeter, gauge->Colour);
			}
		}
	}

	return result;
}