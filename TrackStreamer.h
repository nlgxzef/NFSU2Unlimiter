#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

struct TrackStreamingSection
{
	char SectionName[8];
	__int16 SectionNumber;
	BYTE WasRendered;
	BYTE CurrentlyVisible;
	int Status;
	BYTE _pad010[0x40];
};
static_assert(sizeof(TrackStreamingSection) == 0x50, "TrackStreamingSection size");
static_assert(offsetof(TrackStreamingSection, CurrentlyVisible) == 0xB, "TrackStreamingSection::CurrentlyVisible");
static_assert(offsetof(TrackStreamingSection, Status) == 0xC, "TrackStreamingSection::Status");

BYTE* const TheTrackStreamer = (BYTE*)0x88EB00;
#define TrackStreamer_LoadingPhase (*(int*)(TheTrackStreamer + 0x168))
#define TrackStreamer_NumCurrentStreamingSections (*(int*)(TheTrackStreamer + 0x298))
#define TrackStreamer_CurrentStreamingSections ((TrackStreamingSection**)(TheTrackStreamer + 0x29C))

int(__thiscall* TrackStreamer_HandleLoading)(void* TrackStreamer) = (int(__thiscall*)(void*))0x5E6A70;
int(__thiscall* ReplaySnapshot_EndSection)(void* ReplaySnapshot) = (int(__thiscall*)(void*))0x578D90;
void(*ServiceResourceLoading)() = (void(*)())0x57EF60;

// 0x5E84D2: restoring a replay snapshot unloads the sections which weren't active yet at that time.
// The replay activates them later and waits forever for the ones that aren't loaded, so load them again.
int __fastcall TrackStreamer_DoSnapshot_ReloadSections(void* ReplaySnapshot, void* EDX_Unused)
{
	for (int i = 0; i < TrackStreamer_NumCurrentStreamingSections; i++)
	{
		TrackStreamingSection* Section = TrackStreamer_CurrentStreamingSections[i];
		if (!Section->CurrentlyVisible || Section->Status) continue;

		TrackStreamer_LoadingPhase = 5; // The phase that allocates every remaining section
		while (TrackStreamer_LoadingPhase)
		{
			TrackStreamer_HandleLoading(TheTrackStreamer);
			ServiceResourceLoading();
		}
		break;
	}

	return ReplaySnapshot_EndSection(ReplaySnapshot);
}
