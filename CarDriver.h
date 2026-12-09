#pragma once

struct CarDriver
{
	BYTE _pad000[0x1E0];
	unsigned short Steering;
	BYTE _pad1E2[0x2A];
	float Throttle;
	float EBrake;
	float Brake;
	BYTE _pad218[0x8];
};
static_assert(sizeof(CarDriver) == 0x220, "CarDriver size");
static_assert(offsetof(CarDriver, Steering) == 0x1E0, "CarDriver::Steering");
static_assert(offsetof(CarDriver, Throttle) == 0x20C, "CarDriver::Throttle");
static_assert(offsetof(CarDriver, EBrake) == 0x210, "CarDriver::EBrake");
static_assert(offsetof(CarDriver, Brake) == 0x214, "CarDriver::Brake");
