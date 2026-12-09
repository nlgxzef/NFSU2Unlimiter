#pragma once

struct CheatData
{
	char Name[32];
	BYTE _pad020[0x10];
	bool Triggered;
	BYTE _pad031[0x3];
};
static_assert(sizeof(CheatData) == 0x34, "CheatData size");
