#pragma once

struct EasterEggs
{
	bool ButtonsEnabled;
	BYTE _pad001[0x3];
	bool HaveUnlockMessage;
	BYTE _pad005[0x3];
	unsigned int UnlockMessage;
	struct CheatData* EasterEggsTable;
	unsigned int NumberOfEasterEggs;
	BYTE _pad014[0x2C];
};
static_assert(sizeof(EasterEggs) == 0x40, "EasterEggs size");
static_assert(offsetof(EasterEggs, ButtonsEnabled) == 0x0, "EasterEggs::ButtonsEnabled");
static_assert(offsetof(EasterEggs, HaveUnlockMessage) == 0x4, "EasterEggs::HaveUnlockMessage");
static_assert(offsetof(EasterEggs, UnlockMessage) == 0x8, "EasterEggs::UnlockMessage");
static_assert(offsetof(EasterEggs, EasterEggsTable) == 0xC, "EasterEggs::EasterEggsTable");
static_assert(offsetof(EasterEggs, NumberOfEasterEggs) == 0x10, "EasterEggs::NumberOfEasterEggs");
