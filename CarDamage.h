#pragma once

struct CarDamage
{
	BYTE _pad000[0x8];
	bool VisibleDamageEnabled; // CarDamage::SetVisibleDamageEnabled
	BYTE _pad009[0xD7];
	unsigned int PartDamageBits;
	BYTE _pad0E4[0x3C];
	float LeftMirror;
	float RightMirror;
	BYTE _pad128[0x8];
	float LeftDoor;
	float RightDoor;
	BYTE _pad138[0x38];
};
static_assert(sizeof(CarDamage) == 0x170, "CarDamage size");
static_assert(offsetof(CarDamage, VisibleDamageEnabled) == 0x8, "CarDamage::VisibleDamageEnabled");
static_assert(offsetof(CarDamage, PartDamageBits) == 0xE0, "CarDamage::PartDamageBits");
static_assert(offsetof(CarDamage, LeftMirror) == 0x120, "CarDamage::LeftMirror");
static_assert(offsetof(CarDamage, RightMirror) == 0x124, "CarDamage::RightMirror");
static_assert(offsetof(CarDamage, LeftDoor) == 0x130, "CarDamage::LeftDoor");
static_assert(offsetof(CarDamage, RightDoor) == 0x134, "CarDamage::RightDoor");

// The game records damage (PartDamageBits and the sectors) even while the car doesn't show any, and its reset leaves PartDamageBits set.
// Damage only counts while visual damage (byte_89E7D2) and the car's visible damage are on.
inline bool CarDamage_IsVisible(CarDamage* damage)
{
	return damage && damage->VisibleDamageEnabled && *(bool*)0x89E7D2;
}
