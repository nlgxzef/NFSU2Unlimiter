#pragma once

struct Player
{
	BYTE _pad000[0x238];
	void* field_238;
	BYTE _pad23C[0x784];
};
static_assert(sizeof(Player) == 0x9C0, "Player size");
static_assert(offsetof(Player, field_238) == 0x238, "Player::field_238");
