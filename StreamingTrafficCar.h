#pragma once

struct StreamingTrafficCar : bTNode<StreamingTrafficCar>
{
	BYTE _pad008[0x8];
	BYTE mRideInfoData[0x8F0];
	int LoadedTime;
	int LastCreatedTime;
	int NumInstances;
	int NumCreatedSinceLoad;
	int NumInitialDesired;
	bool WantsUnload;
	BYTE _pad915[0xB];
	RideInfo* GetRideInfo() { return (RideInfo*)mRideInfoData; }
};
static_assert(sizeof(StreamingTrafficCar) == 0x920, "StreamingTrafficCar size");
