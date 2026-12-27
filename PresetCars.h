#pragma once

#include "stdafx.h"
#include "stdio.h"
#include "InGameFunctions.h"
#include "GlobalVariables.h"
#include "FeCarLimits.h"

// ExtendFeCarLimits reimplements FEPlayerCarDB::GetCarFiltered (0x5162D0),
// GetCarRecordByHandle (0x503510) and the RaceStarter patch at 0x525FBB because the vanilla
// versions cannot walk its enlarged arrays. Those are the exact three addresses the preset hooks
// below take over, and whichever Init ran last silently destroyed the other's patch. So the
// fallthrough paths chain into the FeCarLimits replacements when that feature is on, instead of
// jumping back into vanilla code that would then walk a resized array.

#include <vector>
#include <algorithm>

// ---------------------------------------------------------------------------------------------
// Preset cars
//
// Ported from yugecin's nfsu2-re research:
//   BLOGx02 Customizing sponsor cars
//   BLOGx03 Customizing preset cars
//   BLOGx04 Use preset cars in quickrace
//   https://github.com/yugecin/nfsu2-re
//
// The game data contains a linked list of PresetCar entries (DDAY_PLAYER_CAR, CALEB_GTO,
// SNOOP_DOGG, the DEMO_* presets, ...). Only the sponsor subset is normally reachable, and only
// in Quick Race after typing a cheat. This exposes all of them as an extra car-select category,
// separately for customize, quick race (and splitscreen), and online (and LAN).
//
// The original hooks were raw naked-asm patches over the C stubs. Here the dispatch logic lives
// in plain C++ and the naked stubs only do the register shuffling that cannot be expressed in C,
// matching how the rest of the Unlimiter is written.
//
// Presets are enumerated from the game's runtime PresetCar list at 0x8A31E4, which is populated
// from bin block 0x00030220 in GLOBAL\\GLOBALB.LZC. Presets added through Binary therefore show
// up here automatically, with no fixed cap on how many.
//
// Note: SpeedReflect (MaxHwoy) solves the same problem differently, by writing presets into the
// 12 vanilla sponsor car slots via a hook at 0x516402. That approach caps at 12 and only covers
// presets whose FE marker is recognised. It does not overlap with the hooks below, but running
// both at once will list the same cars twice.
// ---------------------------------------------------------------------------------------------

// Made-up bits that do not collide with the FECarRecord filters (1 stock, 2 tuned, 4 career,
// 8 sponsor, 0x10 online). One per preset group, so the presets can be split into as many
// categories as there are bits: sponsor cars, boss cars, debug cars, whatever _PresetCars.ini
// says. Group 0 keeps the old value so nothing that referenced it changes meaning.
#define PARTLINK_MAX_PRESET_GROUPS 6
#define CUSTOM_IS_PRESET_CAR 0x20
#define PRESET_GROUP_BIT(g) (CUSTOM_IS_PRESET_CAR << (g))
#define PRESET_GROUP_MASK   (CUSTOM_IS_PRESET_CAR * ((1 << PARTLINK_MAX_PRESET_GROUPS) - 1))

char PresetGroupNames[PARTLINK_MAX_PRESET_GROUPS][64] =
{
	"Sponsor Cars", "Boss Cars", "Debug Cars", "Other Cars", "Cop Cars", "Traffic Cars"
};

// The last two groups are not presets. They list car types by the usage byte at CarTypeInfo+0x844
// that IsCop and IsTraffic already read, so the entries carry a car type instead of a PresetCar.
#define PRESET_GROUP_COP     4
#define PRESET_GROUP_TRAFFIC 5

#define MENU_STATE_MAIN_MENU                       0x02
#define MENU_STATE_2P_SPLITSCREEN                  0x04
#define MENU_STATE_ONLINE_MAIN_MENU                0x08
#define MENU_STATE_CAR_CUSTOMIZE                   0x20
#define MENU_STATE_CUSTOMIZE_FROM_ONLINE_MAIN_MENU 0x100
#define MENU_STATE_LAN_MAIN_MENU                   0x200

// Customizing, from the garage or from an online lobby
#define MENU_STATES_CUSTOMIZE (MENU_STATE_CAR_CUSTOMIZE | MENU_STATE_CUSTOMIZE_FROM_ONLINE_MAIN_MENU)

// Car select outside the career, in two halves because each has its own setting: quick race and
// splitscreen, and online and LAN
#define MENU_STATES_QUICKRACE (MENU_STATE_MAIN_MENU | MENU_STATE_2P_SPLITSCREEN)
#define MENU_STATES_ONLINE (MENU_STATE_ONLINE_MAIN_MENU | MENU_STATE_LAN_MAIN_MENU)
#define MENU_STATES_CARSELECT (MENU_STATES_QUICKRACE | MENU_STATES_ONLINE)

#define MSG_CARSELECT_PREV CT_bStringHash("PAD_LTRIGGER")
#define MSG_CARSELECT_NEXT CT_bStringHash("PAD_RTRIGGER")

#define _CurrentViewFilter 0x7F444C
#define _PresetCarList     0x8A31E4
#define _SponsorCarInfo_vTable  0x79AD18
#define _ride_info2        0x8389D0 // scratch RideInfo, overwritten later in Customize anyway

#define CurrentViewFilter   *(DWORD*)_CurrentViewFilter
#define profileMenuState    *(DWORD*)(_FEDatabase_0 + 0x156A8)
#define profilePlayerIndex  *(DWORD*)(_FEDatabase_0 + 0x20358)

// ProfileData.players[i].d4.currentCarSelectionCategory
#define SizeOfPlayer            0xAB4C
#define OffsetOfPlayers         0x10
#define OffsetOfD4              0xD4
#define OffsetOfSelectCategory  0x0C

#define OffsetOfEntrySlotHash   0x920 // SelectableCar

struct PresetCar : bTNode<PresetCar> // size 0x338
{
	char CarTypeName[32]; // 0x08, e.g. ESCALADE
	char Name[32];        // 0x28, e.g. SNOOP_DOGG
	DWORD PerformanceLevel;
	DWORD PartNameHashes[170];
	BYTE PerformanceParts[68];
};
static_assert(sizeof(PresetCar) == 0x338, "PresetCar size");
static_assert(offsetof(PresetCar, CarTypeName) == 0x8, "PresetCar::CarTypeName");
static_assert(offsetof(PresetCar, Name) == 0x28, "PresetCar::Name");

struct FECarRecord // size 0x18
{
	DWORD* vTable;            // 0x00
	int unk1;                 // 0x04
	DWORD Handle;             // 0x08
	float PerformanceMeasure; // 0x0C
	int unk2;                 // 0x10
	DWORD Filter;             // 0x14
};

struct SponsorCarInfo : FECarRecord // size 0x1C
{
	DWORD PresetCarHash;      // 0x18
};
static_assert(sizeof(SponsorCarInfo) == 0x1C, "SponsorCarInfo size");

PresetCar* (__cdecl* FindFEPresetCar)(DWORD NameHash) = (PresetCar * (__cdecl*)(DWORD))0x61C460;

int(__thiscall* UIQRCarSelect_GetNumberOfCarsForFilter)(DWORD* UIQRCarSelect, DWORD Flags)
= (int(__thiscall*)(DWORD*, DWORD))0x497EE0;
void(__thiscall* UIQRCarSelect_RebuildCarListFromFilter)(DWORD* UIQRCarSelect)
= (void(__thiscall*)(DWORD*))0x4EEC90;
void(__thiscall* UIQRCarSelect_RefreshHeader)(DWORD* UIQRCarSelect)
= (void(__thiscall*)(DWORD*))0x4B2310;
void(__thiscall* SponsorCarInfo_BuildRide)(SponsorCarInfo* Car, int PlayerIndex, RideInfo* ride_info, int TuningSetting)
= (void(__thiscall*)(SponsorCarInfo*, int, RideInfo*, int))0x5039D0;
void(__thiscall* PresetCarSlot_FillWithRide)(DWORD* PresetCarSlot, RideInfo* ride_info)
= (void(__thiscall*)(DWORD*, RideInfo*))0x503950;

// No fixed cap. The entries live in a vector that is sized once from the game's own PresetCar
// list, and the naked stubs index it through PresetCarsBase rather than a static array symbol.
// Only cap: Handle is the 1-based index, and the browser skips a Handle of 0.
// Per-preset overrides from UnlimiterData\_PresetCars.ini, keyed by the preset's own name.
struct PresetCarOverride
{
	DWORD NameHash;
	bool Enabled;
	int Group;
	int UnlockCondition;   // PRESET_UNLOCK_*
	char UnlockValue[32];  // the code as typed, for PRESET_UNLOCK_CODE
	char DisplayName[32];
};

// The game's cheat table: a pointer and a count it is happy for us to read.
#define _gEasterEggs 0x865930

// Comparing the typed name means a code works whether it is one of the game's own or one we add to the table later.
bool PresetUnlockSatisfied(int Condition, const char* Value);

bool PresetIsCodeEntered(const char* Code)
{
	// The setting is meant to make cheat-gated cars available without the cheats, and a preset
	// gated by UnlockCondition = Code is exactly that. It was only wired to
	// EasterEggs::IsPresetUnlocked, so with it on the presets stayed hidden anyway.
	if (UnlockSponsorCarsWithoutCheats) return true;

	if (!Code || !Code[0]) return false;

	EasterEggs* eggs = (EasterEggs*)_gEasterEggs;
	CheatData* Cheats = eggs->EasterEggsTable;
	int Count = (int)eggs->NumberOfEasterEggs;

	if (!Cheats || Count <= 0 || Count > 256) return false;

	for (int i = 0; i < Count; i++)
	{
		CheatData* c = &Cheats[i];

		if (!c->Triggered) continue;
		if (_stricmp(c->Name, Code) == 0) return true;
	}

	return false;
}

bool PresetUnlockSatisfied(int Condition, const char* Value)
{
	// The game's own unlock everything flag (set by ExtraOptions' UnlockAllThings, among others).
	// UnlockSystem::IsCarUnlocked answers yes to every car when it is set (0x534181), which is why
	// quick race's own sponsor category is full with it on, so the presets follow it too rather
	// than staying behind their codes and career events.
	if (*(bool*)_UnlockAllThings) return true;

	switch (Condition)
	{
	case PRESET_UNLOCK_CODE:
		return PresetIsCodeEntered(Value);

	case PRESET_UNLOCK_EVENT:
		// UnlockValue is the event's own name, the same S5_CIRCUIT_36 form the career data uses.
		if (UnlockSponsorCarsWithoutCheats) return true;
		if (!Value || !Value[0]) return false;

		return PlayerCareerState_HasCompletedEvent((DWORD*)ThePlayerCareer, bStringHash((char*)Value));

	case PRESET_UNLOCK_STAGE:
		// UnlockValue is a stage number: the car appears once the player has reached past it.
		if (UnlockSponsorCarsWithoutCheats) return true;
		if (!Value || !Value[0]) return false;

		return PlayerCareerState_CurrentStage > atoi(Value);

	default:
		return true;
	}
}

std::vector<PresetCarOverride> PresetCarOverrides;
bool PresetCarsOnlyListed = false;

PresetCarOverride* FindPresetCarOverride(DWORD NameHash)
{
	for (size_t i = 0; i < PresetCarOverrides.size(); i++)
		if (PresetCarOverrides[i].NameHash == NameHash) return &PresetCarOverrides[i];

	return nullptr;
}

std::vector<SponsorCarInfo> PresetCarsAsSponsorCars;

// Kept alongside rather than inside SponsorCarInfo: two of the code caves index the array with
// imul 0x1C, and the game reads the struct itself, so its layout has to stay exactly as it is.
// -1 means the entry is a preset; anything else is the car type a cop or traffic entry stands for.
std::vector<int> PresetCarTypes;

int PresetEntryCarType(DWORD SlotHash)
{
	if (SlotHash == 0 || SlotHash > PresetCarTypes.size()) return -1;

	return PresetCarTypes[SlotHash - 1];
}

SponsorCarInfo* PresetCarsBase = nullptr;
int NumPresetCars = 0;

// Builds fake SponsorCarInfo entries over the PresetCar list. Runs once, on first use, because the
// preset list is not populated yet when the Unlimiter initialises.
void BuildPresetCarList()
{
	if (NumPresetCars) return;

	bTList<PresetCar>* PresetCarList = (bTList<PresetCar>*)_PresetCarList;
	if (!PresetCarList->GetHead()) return; // list not loaded yet
	if ((CopCarsCategory || TrafficCarsCategory) && !FEPlayerCarDB_Player1->StockCars[0].vTable) return;

	struct Pending { DWORD Hash; int Group;  int CarType; };
	std::vector<Pending> Entries;

	// Order is the order of UnlimiterData\_PresetCars.ini. Listed presets first, in the order
	// they appear in the file, then anything the file does not mention. Moving a line moves the
	// car, which beats guessing at sort numbers.
	for (size_t o = 0; o < PresetCarOverrides.size(); o++)
	{
		PresetCarOverride& ov = PresetCarOverrides[o];

		if (!ov.Enabled) continue;
		if (!PresetUnlockSatisfied(ov.UnlockCondition, ov.UnlockValue)) continue;

		for (PresetCar* i = PresetCarList->GetHead(); i && i != PresetCarList->EndOfList(); i = i->GetNext())
		{
			if (FEHashUpper(i->Name) != ov.NameHash) continue;

			Pending e;
			e.Hash = ov.NameHash;
			e.CarType = -1;
			e.Group = (ov.Group >= 0 && ov.Group < PRESET_GROUP_COP) ? ov.Group : 0;
			Entries.push_back(e);
			break;
		}
	}

	if (!PresetCarsOnlyListed)
	{
		for (PresetCar* i = PresetCarList->GetHead(); i && i != PresetCarList->EndOfList(); i = i->GetNext())
		{
			DWORD Hash = FEHashUpper(i->Name);
			if (FindPresetCarOverride(Hash)) continue; // already placed above, or deliberately out

			Pending e;
			e.Hash = Hash;
			e.Group = 0;
			e.CarType = -1;
			Entries.push_back(e);
		}
	}

	// Cop and traffic cars, appended as entries backed by a car type
	for (int Pass = 0; Pass < 2; Pass++)
	{
		if (Pass == 0 && !CopCarsCategory) continue;
		if (Pass == 1 && !TrafficCarsCategory) continue;

		for (int t = 0; t < CarCount; t++)
		{
			if (Pass == 0 ? !IsCop((BYTE)t) : !IsTraffic((BYTE)t)) continue;

			Pending e;
			e.Hash = 0;
			e.CarType = t;
			e.Group = (Pass == 0) ? PRESET_GROUP_COP : PRESET_GROUP_TRAFFIC;
			Entries.push_back(e);
		}
	}

	if (Entries.empty()) return;

	PresetCarsAsSponsorCars.clear();
	PresetCarsAsSponsorCars.reserve(Entries.size());

	PresetCarTypes.clear();
	PresetCarTypes.reserve(Entries.size());

	for (size_t n = 0; n < Entries.size(); n++)
	{
		SponsorCarInfo s;

		s.vTable = (DWORD*)_SponsorCarInfo_vTable;
		// FEStockCar and SponsorCarInfo are the same 0x1C bytes with the same fields; only the vtable
		// and the meaning of +0x18 differ, preset hash for one, car type for the other. A cop or
		// traffic entry is a plain car type, so it gets the stock car vtable and its type, and
		// the game resolves the model, the name and the paint through its own stock car path.
		// With the sponsor vtable it was resolving a PresetCar that did not exist and faulting on
		// the null that came back.
		bool IsCarTypeEntry = Entries[n].CarType >= 0;

		s.vTable = IsCarTypeEntry
			? (DWORD*)FEPlayerCarDB_Player1->StockCars[0].vTable
			: (DWORD*)_SponsorCarInfo_vTable;

		s.unk1 = 0;
		// +1 because entries with a Handle of 0 get skipped by the car browser
		s.Handle = (DWORD)n + 1;
		s.PerformanceMeasure = .0f;
		s.unk2 = IsCarTypeEntry ? 1 : 0; // unk2, the "slot is used" flag on a stock car
		s.Filter = PRESET_GROUP_BIT(Entries[n].Group);
		// +0x18: car type for a stock car entry, preset hash for a preset one
		s.PresetCarHash = IsCarTypeEntry ? (DWORD)Entries[n].CarType : Entries[n].Hash;

		PresetCarsAsSponsorCars.push_back(s);
		PresetCarTypes.push_back(Entries[n].CarType);
	}

	// The vector never grows again after this point, so the base pointer stays valid
	PresetCarsBase = PresetCarsAsSponsorCars.data();
	NumPresetCars = (int)PresetCarsAsSponsorCars.size();
}

int CountPresetCars()
{
	BuildPresetCarList();
	return NumPresetCars;
}

void SetCarSelectCategory(DWORD NewCategory)
{
	CurrentViewFilter = NewCategory;

	*(DWORD*)(_FEDatabase_0 + OffsetOfPlayers + profilePlayerIndex * SizeOfPlayer
		+ OffsetOfD4 + OffsetOfSelectCategory) = NewCategory;
}

// Returns 1 if the category rotation was handled here, 0 to fall through to the game's own code.
int PresetGroupCount(DWORD Flags); // defined further down

// The rotation used to be two mirrored switch statements with a fall-through chain, which cannot
// grow past one preset category. It is now an ordered list built per call from whatever actually
// has cars in it, so adding a group requires no code.
// Whether the car select of the menu we are in offers the preset categories. Online and LAN have
// a setting of their own: they used to ride on the quick race one, which left no way to have
// presets in one and not the other.
bool PresetsOfferedInCarSelect(DWORD MenuState)
{
	if (MenuState & MENU_STATES_ONLINE) return PresetCarsInOnline;
	if (MenuState & MENU_STATES_QUICKRACE) return PresetCarsInQuickRace;

	return false;
}

// The game's own order, from UIQRCarSelect::ScrollCarLists (0x4EED10), with the preset groups after it.
// Quick race goes stock and tuned, stock, tuned, career, sponsor. Online and LAN go stock and tuned,
// stock, tuned, online cars, career (0x4EEE35): the online cars are the ranked slots, each tied to a
// race mode, and the game offers them whether or not any are set. Leaving them out of this list
// took them out of the online car select.
int PresetBuildCategoryOrder(DWORD* UIQRCarSelect, bool InCarSelect, bool Online, DWORD* Out)
{
	int n = 0;

	Out[n++] = 1 | 2; // stock and tuned together, the screen always opens on this
	Out[n++] = 1;     // IS_STOCK_CAR

	if (UIQRCarSelect_GetNumberOfCarsForFilter(UIQRCarSelect, 2)) Out[n++] = 2; // tuned
	if (Online) Out[n++] = 0x10; // online cars
	if (InCarSelect && UIQRCarSelect_GetNumberOfCarsForFilter(UIQRCarSelect, 4)) Out[n++] = 4; // career

	// The game's own SPONSOR CARS category is left out on purpose: the sponsor cars are part of
	// the preset list, so keeping it would show every one of them twice.
	for (int g = 0; g < PARTLINK_MAX_PRESET_GROUPS; g++)
		if (PresetGroupCount(PRESET_GROUP_BIT(g))) Out[n++] = PRESET_GROUP_BIT(g);

	return n;
}

// The category to move to, or 0 to leave the rotation to the game's own code. Only the choice is
// made here: the change itself goes through the game's tail of ScrollCarLists (see the code cave).
DWORD __fastcall UIQRCarSelect_NextCategory(DWORD* UIQRCarSelect, void* EDX_Unused, DWORD Message)
{
	DWORD MenuState = profileMenuState;

	bool InCustomize = (MenuState & MENU_STATES_CUSTOMIZE) && PresetCarsInCustomize;
	bool InCarSelect = (MenuState & MENU_STATES_CARSELECT) && PresetsOfferedInCarSelect(MenuState);

	if (!InCustomize && !InCarSelect) return 0;

	bool Online = (MenuState & MENU_STATES_ONLINE) != 0;

	DWORD Order[8 + PARTLINK_MAX_PRESET_GROUPS];
	int Count = PresetBuildCategoryOrder(UIQRCarSelect, InCarSelect, Online, Order);

	if (Count < 2) return 0;

	DWORD Current = CurrentViewFilter;
	int At = 0;

	for (int i = 0; i < Count; i++)
		if (Order[i] == Current) { At = i; break; }

	if (Message == MSG_CARSELECT_NEXT) At = (At + 1) % Count;
	else if (Message == MSG_CARSELECT_PREV) At = (At + Count - 1) % Count;
	else return 0;

	return Order[At];
}

void __stdcall UIQRCarSelect_PostRefreshHeader(DWORD* UIQRCarSelect); // defined further down

// Runs once the game has made the change: its tail sets the race mode plate's visibility after
// RefreshHeader, so a name put on the plate there would be hidden again straight away.
void __stdcall UIQRCarSelect_AfterCategoryChange(DWORD* UIQRCarSelect)
{
	UIQRCarSelect_PostRefreshHeader(UIQRCarSelect);
}

// 0x4EED10 UIQRCarSelect::ScrollCarLists
//
// A category picked here is handed to the game's own tail at 0x4EEF77, the code every branch of
// ScrollCarLists ends in. It stores the category for the player, rebuilds the list, refreshes the
// header, and then does what setting the category by hand had skipped: the online race mode
// plate shown for the online cars and hidden for the rest, with the selected slot's mode on it
// (SetOnlineSlotInfo), and the career markers online. Without it the plate kept whatever the last
// category had put on it. The tail expects the category in eax, this in esi and the caller's esi
// on the stack, as the prologue leaves them, and ends in pop esi / ret 4, so it is entered as a
// call with a return into AfterTail and a dummy argument for its ret 4 to take.
void __declspec(naked) UIQRCarSelect_ScrollCarListsCodeCave()
{
	_asm
	{
		push ecx                                   // preserve this
		push dword ptr[esp + 8]                    // message
		mov ecx, [esp + 4]                         // this
		call UIQRCarSelect_NextCategory    // __fastcall: ecx = this, stack = message
		pop ecx                                    // restore this
		test eax, eax
		jnz Handled

		// Not our category rotation: replay the original prologue and jump back in.
		// The overwritten instruction was a 5 byte 'mov eax, ds:[0x7F444C]'.
		mov eax, _CurrentViewFilter                // immediate
		mov eax, [eax]
		push 0x4EED15
		retn

		Handled :
		push ecx                                   // this, for after the tail
			push 0                                     // taken by the tail's ret 4
			push offset AfterTail
			push esi                                   // the tail ends in pop esi
			mov esi, ecx
			push 0x4EEF77
			retn

			AfterTail :
		pop ecx                                    // this
			push ecx
			call UIQRCarSelect_AfterCategoryChange     // __stdcall
			retn 0x4
	}
}

// 0x534850 FEPlayerCarDB::GetNumCarsForFilter

int PresetGroupCount(DWORD Flags)
{
	BuildPresetCarList();

	if (!Flags) return 0;

	int n = 0;

	for (int i = 0; i < NumPresetCars; i++)
		if (PresetCarsBase[i].Filter & Flags) n++;

	return n;
}

// 0x534850 FEPlayerCarDB::GetNumCarsForFilter
int __stdcall CountAvailablePresetCars(DWORD Flags)
{
	// Outside the customize menu the category must not stick around unless the setting for the menu
	// we are in is on, otherwise the player can carry it into a menu that cannot handle it.
	DWORD MenuState = profileMenuState;

	if (MenuState & MENU_STATES_CUSTOMIZE)
	{
		if (!PresetCarsInCustomize) return 0;
	}
	else if (MenuState & MENU_STATES_CARSELECT)
	{
		if (!PresetsOfferedInCarSelect(MenuState)) return 0;
	}
	else return 0;

	return PresetGroupCount(Flags);
}

void __declspec(naked) FEPlayerCarDB_GetNumCarsForFilterCodeCave()
{
	_asm
	{
		test dword ptr[esp + 4], PRESET_GROUP_MASK
		jnz ItsPreset

		// Original prologue, then jump back
		sub esp, 8
		push ebx
		mov ebx, [esp + 0xC + 8]
		push 0x534858
		retn

		ItsPreset :
		push dword ptr[esp + 4]        // the group flags
			call CountAvailablePresetCars  // __stdcall, cleans its own argument
			retn 8
	}
}

// 0x5162D0 FEPlayerCarDB::GetCarFiltered
FECarRecord* __stdcall FindPresetCarAfterGivenCar(DWORD FlagsToCheck, FECarRecord* GivenCar)
{
	BuildPresetCarList();

	if (!NumPresetCars) return nullptr;

	// Walk only the group being browsed. The entries of every group live in one array, so this is
	// the filter that keeps the categories apart.
	int Start = 0;

	if (GivenCar)
	{
		Start = -1;

		for (int i = 0; i < NumPresetCars; i++)
			if (&PresetCarsBase[i] == GivenCar) { Start = i + 1; break; }

		if (Start < 0) return nullptr;
	}

	for (int i = Start; i < NumPresetCars; i++)
		if (PresetCarsBase[i].Filter & FlagsToCheck) return &PresetCarsBase[i];

	return nullptr;
}

FECARLIMITS_KEEP_ECX_2(FindPresetCarAfterGivenCar_KeepEcx, FindPresetCarAfterGivenCar)

void __declspec(naked) FEPlayerCarDB_GetCarFilteredCodeCave()
{
	_asm
	{
		test dword ptr[esp + 4], PRESET_GROUP_MASK
		jnz ItsPreset

		cmp byte ptr[ExtendFeCarLimits], 0
		jne ChainFe

		// Original prologue, then jump back
		push ebx
		push esi
		push edi
		mov edi, [esp + 0x14]
		push 0x5162D7
		retn

		ChainFe :
		jmp GetCarFiltered_KeepEcx

			ItsPreset :
		jmp FindPresetCarAfterGivenCar_KeepEcx
	}
}

// 0x503510 FEPlayerCarDB::GetCarRecordByHandle
void __declspec(naked) FEPlayerCarDB_GetCarRecordByHandleCodeCave()
{
	_asm
	{
		pushad
		call BuildPresetCarList
		popad
		// Slot hash 0 means "no car in this slot" and turns up constantly while the collection
		// is walked. The old check was a bare jbe, so 0 fell into the preset path, dec'd to -1
		// and returned PresetCarsBase - 0x1C instead of null. Requires a lower bound and a null
		// base check; flags-only comparisons so nothing is clobbered on the fallthrough.
		cmp dword ptr[esp + 4], 0
		je NotPreset
		mov eax, [NumPresetCars]
		cmp dword ptr[esp + 4], eax
		ja NotPreset
		cmp dword ptr[PresetCarsBase], 0
		je NotPreset

		mov eax, [esp + 4]
		dec eax
		imul eax, 0x1C                 // sizeof(SponsorCarInfo)
		add eax, [PresetCarsBase]
		retn 4

		NotPreset :
		cmp byte ptr[ExtendFeCarLimits], 0
			jne ChainFe

			// Original prologue, then jump back
			push esi
			push edi
			mov edi, [esp + 0xC]
			push 0x503516
			retn

			ChainFe :
		// __fastcall(this in ecx, unused edx, hash on the stack) matches this entry state
		jmp GetCarRecordByHandle_KeepEcx
	}
}

// The car lookup family, 0x503510 / 0x503550 / 0x5035C0 / 0x503680
//
// BeginCarCustomize asks several of these in turn for a car matching the slot hash before it reaches
// the patch below. Our entries carry a 1 based index as their slot hash, which matches nothing,
// and the vanilla lookups do not return null for it: they walk into the second player's
// collection from a null base. That is the 0xA118 fault in GetTunedCarByHandle and the one in
// GetCareerCarByHandle right after it, each showing the preset number in ebx.
//
// Null is the answer BeginCarCustomize already knows how to handle: the patch below sees esi == 0 and
// builds the tuned car from the preset. So every one of them answers null for our range and hands
// everything else to the original, which stays in place because the call sites are redirected
// rather than the function overwritten. That also composes with ExtendFeCarLimits, whose own
// replacements are JMPs at the start of the same functions.

bool PresetOwnsSlotHash(DWORD SlotHash)
{
	BuildPresetCarList();

	// Unsigned. A real slot hash like 2509970966 does not fit in a signed int, so casting it made
	// it negative and every genuine car looked like preset number "less than zero", which is why
	// ordinary cars started faulting: this answered null for all of them.
	return SlotHash != 0 && SlotHash <= (DWORD)NumPresetCars;
}

typedef void* (__thiscall* CarLookupFn)(DWORD*, DWORD);

CarLookupFn GameGetStockCarByHandle = (CarLookupFn)0x503550;
CarLookupFn GameGetTunedCarByHandle = (CarLookupFn)0x5035C0;
CarLookupFn GameGetCareerCarByHandle = (CarLookupFn)0x503680;

// 0x503640 FEPlayerCarDB::GetOnlineCarByHandle. Not in FeCarLimits' list, which is why it took a disassembly
// to find: GetTunedCarByHandle ends at 0x50362F and this starts after the alignment, so the
// 0x503650 in every crash log was never inside the function I thought it was.
//
//   lea esi, [ecx+8138h]      base
//   mov edx, [esi]            0x503650, the faulting read
//   add esi, 438h ; cmp eax,6 six entries of 0x438, the onlineCars array
//
// Called from BeginCarCustomize at 0x552DAA, which is the 0x552DAF return address in every log.
// It answers null for a miss anyway, so returning null for our range is its own normal path.
CarLookupFn GameGetOnlineCarByHandle = (CarLookupFn)0x503640;

void* __fastcall PresetGetStockCarByHandle(DWORD* Db, void* EDX_Unused, DWORD SlotHash)
{
	bool Ours = PresetOwnsSlotHash(SlotHash);


	return Ours ? nullptr : GameGetStockCarByHandle(Db, SlotHash);
}

void* __fastcall PresetGetTunedCarByHandle(DWORD* Db, void* EDX_Unused, DWORD SlotHash)
{
	bool Ours = PresetOwnsSlotHash(SlotHash);


	return Ours ? nullptr : GameGetTunedCarByHandle(Db, SlotHash);
}

void* __fastcall PresetGetOnlineCarByHandle(DWORD* Db, void* EDX_Unused, DWORD SlotHash)
{
	bool Ours = PresetOwnsSlotHash(SlotHash);


	return Ours ? nullptr : GameGetOnlineCarByHandle(Db, SlotHash);
}

void* __fastcall PresetGetCareerCarByHandle(DWORD* Db, void* EDX_Unused, DWORD SlotHash)
{
	bool Ours = PresetOwnsSlotHash(SlotHash);


	return Ours ? nullptr : GameGetCareerCarByHandle(Db, SlotHash);
}

FETunedCar* (__thiscall* FEPlayerCarDB_FindEmptyTunedCarSlot)(FEPlayerCarDB* PlayerCarDB) = (FETunedCar * (__thiscall*)(FEPlayerCarDB*))0x5036C0;

// The preset behind an entry, or null if it can't be used
PresetCar* PresetFindForEntry(DWORD SlotHash)
{
	PresetCar* Preset = FindFEPresetCar(PresetCarsBase[SlotHash - 1].PresetCarHash);

	// A preset whose model name is empty or not text means the PresetCar we resolved is not one
	if (!Preset || !Preset->CarTypeName[0]) return nullptr;

	for (int c = 0; c < 31; c++)
	{
		char ch = Preset->CarTypeName[c];
		if (ch == 0) break;
		if (ch < 0x20 || ch > 0x7E) return nullptr;
	}

	return Preset;
}

// Whether CreateTunedCarFromPresetCar can build a tuned car for this entry
bool PresetCanBeCustomized(DWORD SlotHash)
{
	return PresetEntryCarType(SlotHash) >= 0 || PresetFindForEntry(SlotHash);
}

// The entry the last tuned car was made from
DWORD PresetCustomizedSlotHash = 0;

// 0x552DBB BeginCarCustomize: no car was found for the slot hash, so build a tuned car from our entry.
// FECarConfig::FillFromStockCar only asks the entry for its car type, so cop and traffic cars don't
// have to be among the stock cars.
FETunedCar* __stdcall CreateTunedCarFromPresetCar(DWORD SlotHash)
{
	if (!PresetOwnsSlotHash(SlotHash) || !PresetCanBeCustomized(SlotHash)) return nullptr;

	FETunedCar* TunedCar = FEPlayerCarDB_FindEmptyTunedCarSlot(FEPlayerCarDB_Player1);
	if (!TunedCar) return nullptr;

	// Same names as TunedCarHash: player 2's slots come after player 1's
	int Slot = TunedCar - FEPlayerCarDB_Player1->TunedCars;
	if (Slot < 0 || Slot >= 20) Slot = 20 + (TunedCar - FEPlayerCarDB_Player2->TunedCars);

	SponsorCarInfo* Entry = &PresetCarsBase[SlotHash - 1];
	TunedCar->InitializeFromStockCar(FEngHashString("TUNED_CAR_%d", Slot), (FEStockCar*)Entry);

	// Cop and traffic cars start stock, presets get their parts and tuning
	if (PresetEntryCarType(SlotHash) < 0)
	{
		RideInfo* ride_info = (RideInfo*)_ride_info2;

		SponsorCarInfo_BuildRide(Entry, profilePlayerIndex, ride_info, 0);
		PresetCarSlot_FillWithRide((DWORD*)&TunedCar->Type, ride_info); // PresetCarSlot starts at 0x18
	}

	PresetCustomizedSlotHash = SlotHash;

	return TunedCar;
}

FEStockCar* (__thiscall* GameGetStockCarByCarType)(DWORD* FEPlayerCarDB, int CarType) = (FEStockCar * (__thiscall*)(DWORD*, int))0x5034C0;

// 0x521151 CarCustomizeManager::MaybeCommitChangesToCarStable
// Leaving customize compares a new tuned car with its stock car, removes it if nothing was changed and
// selects the stock car again. Cop and traffic cars have no stock car, so it gets one made for the comparison.
FEStockCar* __fastcall PresetGetStockCarByCarType(DWORD* FEPlayerCarDB, void* EDX_Unused, int CarType)
{
	FEStockCar* StockCar = GameGetStockCarByCarType(FEPlayerCarDB, CarType);
	if (StockCar) return StockCar;

	static FEStockCar TempStockCar;

	TempStockCar.vTable = FEPlayerCarDB_Player1->StockCars[0].vTable;
	TempStockCar.Hash = PresetCustomizedSlotHash;
	TempStockCar.unk2 = 1;
	TempStockCar.Filter = 1;
	TempStockCar.Type = CarType;

	return &TempStockCar;
}

// 0x4E2767 UIQRCarSelect::ScrollCars
// The game shows every car that isn't a racer with random parts and paint. Only our own entries should
// get those, or a tuned cop or traffic car wouldn't show its own.
void __declspec(naked) UIQRCarSelect_ScrollCars_RandomPartsCodeCave()
{
	_asm
	{
		mov edx, [ecx]CarTypeInfo.UsageType
		test edx, edx
		jz OwnParts

		push ecx
		push dword ptr[eax + OffsetOfEntrySlotHash]
		call PresetOwnsSlotHash        // __cdecl
		add esp, 4
		pop ecx
		test al, al
		jz OwnParts

		push 0x4E2804
		retn

		OwnParts :
		push 0x4E2775
			retn
	}
}

void __declspec(naked) BeginCarCustomize_SetCarInstanceIfMissingCodeCave()
{
	_asm
	{
		test esi, esi
		jnz AllGood

		// No car instance: assume a preset car was picked
		push ebx                       // slotNameHash
		call CreateTunedCarFromPresetCar
		test eax, eax
		jz AllGood                     // not one of ours, let the game fail the way it always did
		mov esi, eax
		mov byte ptr[ebp + 8 + 3], 1   // same flag the game sets when creating a tuned car from stock

		AllGood :
		mov cl, byte ptr[ebp + 8 + 3]  // overwrote this
			push 0                     // overwrote this
			push 0x552DC0
			retn
	}
}

bool(__thiscall* GameIsCarSponsorCar)(DWORD* FEPlayerCarDB, DWORD SlotHash) = (bool(__thiscall*)(DWORD*, DWORD))0x503590;
bool(__thiscall* GameIsCarStock)(DWORD* FEPlayerCarDB, DWORD SlotHash) = (bool(__thiscall*)(DWORD*, DWORD))0x516360;

// 0x4FCAE3, 0x4FCBDD UIQRCarSelect::NotificationMessage
// Customize does nothing on a sponsor car. The game only knows its own 12 sponsor slots, so our
// entries always get through, except those that can't be made into a tuned car.
bool __fastcall PresetIsCarSponsorCar(DWORD* FEPlayerCarDB, void* EDX_Unused, DWORD SlotHash)
{
	if (PresetOwnsSlotHash(SlotHash)) return !PresetCanBeCustomized(SlotHash);

	return GameIsCarSponsorCar(FEPlayerCarDB, SlotHash);
}

// 0x4FCAFC UIQRCarSelect::NotificationMessage
// Online, only stock cars are checked for a free tuned car slot. Our entries take one as well.
bool __fastcall PresetIsCarStock(DWORD* FEPlayerCarDB, void* EDX_Unused, DWORD SlotHash)
{
	return PresetOwnsSlotHash(SlotHash) || GameIsCarStock(FEPlayerCarDB, SlotHash);
}

// 0x525FBB: going in-game, the player car collection is searched again by slot hash
void __declspec(naked) RaceStarter_SetupPlayerCarsAndStuff_FindPresetCarWhenTuningForIngameCarCodeCave()
{
	_asm
	{
		pushfd
		pushad
		call BuildPresetCarList
		popad
		popfd

		// Same lower bound problem as GetCarRecordByHandle above
		test edi, edi
		jz NotPreset
		cmp edi, [NumPresetCars]
		ja NotPreset
		cmp dword ptr[PresetCarsBase], 0
		je NotPreset

		dec edi
		imul edi, 0x1C                 // sizeof(SponsorCarInfo)
		add edi, [PresetCarsBase]
		push 0x525FE6
		retn

		NotPreset :
		cmp byte ptr[ExtendFeCarLimits], 0
			jne ChainFe

			// Original instruction, then jump back
			add edx, 0x9BD8                // sizeof(FEPlayerCarDB)
			push 0x525FC1
			retn

			ChainFe :
		jmp RaceStarter_SetupPlayerCarsAndStuff_StartQuickRaceCodeCave1
	}
}

// 0x4B2855 tail of UIQRCarSelect::RefreshHeader. The game only knows its own categories and
// falls back to the "Stock cars" label for anything else, so relabel and show the preset name.
#define hashof_carselect_category_label CT_bStringHash("PC_FILTERTYPE")
#define hashof_OL_CarMode_Group         CT_bStringHash("OL_CARMODE_GROUP")
#define hashof_racemode                 CT_bStringHash("RACEMODE")
#define hashof_racemodevalue            CT_bStringHash("RACEMODE_DATA")

#define OffsetOfCurrentSelectedCar 0x58 // UIQRCarSelect.currentSelectedCar
#define OffsetOfUIElementPos       0x2C
#define OffsetOfUIPosLeftOffset    0x1C

// The same screen class runs the online and LAN car select, from UI_OLCarSelect.fng rather than
// UI_QRCarSelect.fng, so the package is the screen's own, at +4, where RefreshHeader (0x4B2310)
// takes it from too. Printing into the quick race package by name left the online header saying
// "Stock cars" over a preset category.
#define OffsetOfPackageName 0x04

// Borrowing the plate means printing a name into its RACEMODE caption and hiding RACEMODE_DATA,
// the value SetOnlineSlotInfo (0x497F20) fills in. FEPrintf leaves the caption's language hash at
// +60h alone and only flags the text as set by hand (bit 2 at +1Ch), so setting the same hash
// again (FEngSetLanguageHash, 0x50C900) brings back the game's own caption.
#define OffsetOfFEObjectType   0x18 // 2 is a string, as FEPrintf checks
#define OffsetOfFEObjectFlags  0x1C
#define OffsetOfFEStringLangHash 0x60

// The game shows the plate only for the online cars category, and always in the online car lot
// (0x4EEFA9 and the constructor at 0x4FA056); everywhere else it hides OL_CarMode_Group.
bool PresetCars_GameShowsRacePlate(const char* Pkg, bool OnlinePackage)
{
	if (!OnlinePackage) return false;

	return CurrentViewFilter == 0x10 || _stricmp(Pkg, "UI_OLCarLot.fng") == 0;
}

void PresetCars_RestoreRacePlate(const char* Pkg, bool OnlinePackage)
{
	BYTE* Caption = (BYTE*)FEngFindObject(Pkg, hashof_racemode);

	if (Caption && *(int*)(Caption + OffsetOfFEObjectType) == 2
		&& (*(DWORD*)(Caption + OffsetOfFEObjectFlags) & 2))
	{
		DWORD LanguageHash = *(DWORD*)(Caption + OffsetOfFEStringLangHash);
		if (LanguageHash) FEngSetLanguageHash_obj((DWORD*)Caption, LanguageHash);
	}

	// The value goes back on screen only where the game shows the plate. Hiding the group does not
	// take it along, so showing it everywhere left the last slot's mode, "Circuit" and the like,
	// floating without its plate over the all cars and stock cars categories.
	DWORD* Value = (DWORD*)FEngFindObject(Pkg, hashof_racemodevalue);

	if (Value)
	{
		if (PresetCars_GameShowsRacePlate(Pkg, OnlinePackage)) FEngSetVisible(Value);
		else FEngSetInvisible_Pkg(Pkg, hashof_racemodevalue);
	}
}

void __stdcall UIQRCarSelect_PostRefreshHeader(DWORD* UIQRCarSelect)
{
	const char* Pkg = *(const char**)((BYTE*)UIQRCarSelect + OffsetOfPackageName);
	if (!Pkg || !Pkg[0]) Pkg = "UI_QRCarSelect.fng";

	// Online, the race mode group is the game's own: it shows a ranked car's mode. It is only
	// borrowed for a preset's name, and otherwise left to the game.
	bool OnlinePackage = _stricmp(Pkg, "UI_QRCarSelect.fng") != 0;

	bool OurCategory = (CurrentViewFilter & PRESET_GROUP_MASK) != 0;

	if (OurCategory)
	{
		int CategoryGroup = 0;

		for (int g = 0; g < PARTLINK_MAX_PRESET_GROUPS; g++)
			if (CurrentViewFilter == PRESET_GROUP_BIT(g)) { CategoryGroup = g; break; }

		FEPrintf(Pkg, hashof_carselect_category_label, "%s", PresetGroupNames[CategoryGroup]);
	}

	// The plate carries a name only when asked to: a preset's in our categories with
	// ShowPresetNames, a car's in the quick race ones with ShowCarNames.
	bool ShowName = OurCategory ? ShowPresetNames : (!OnlinePackage && ShowCarNamesEverywhere);

	if (!ShowName)
	{
		PresetCars_RestoreRacePlate(Pkg, OnlinePackage);

		// Quick race has no use for the plate. Online it belongs to the game in its own
		// categories, and in ours there is nothing for it to show.
		if (!OnlinePackage || OurCategory) FEngSetInvisible_Pkg(Pkg, hashof_OL_CarMode_Group);

		return;
	}

	// Reuse the online ranked-car "race mode" label group to show the preset name
	DWORD* Group = (DWORD*)FEngFindObject(Pkg, hashof_OL_CarMode_Group);
	if (Group)
	{
		FEngSetVisible(Group);
		// Clearing the hidden flag is not enough, the group also has a HIDE script running
		FEngSetScript_Obj(Group, "SHOW", 0);
	}

	FEngSetInvisible_Pkg(Pkg, hashof_racemodevalue);

	DWORD* SelectedEntry = (DWORD*)*(DWORD*)((BYTE*)UIQRCarSelect + OffsetOfCurrentSelectedCar);
	if (!SelectedEntry) return;

	// Outside our own categories the entry is one of the game's own, stock or tuned, and both
	// derive from FEStockCar, so the car type sits at the same +0x18 the browser entry uses.
	if (!OurCategory)
	{
		// The selected entry is a UI object, not an FEStockCar: the slot hash sits at 0x920, so
		// nothing near +0x18 is the car type, and gTheRideInfo is the car being previewed rather
		// than the one highlighted. Both gave the same name for every car. The slot hash of a
		// stock car is bStringHash("STOCK_<name>"), so it names the car on its own.
		DWORD Hash = *(DWORD*)((BYTE*)SelectedEntry + OffsetOfEntrySlotHash);
		if (!Hash) return;

		bool HasName = false;

		for (int Type = 0; Type < CarCount; Type++)
		{
			char const* TypeName = GetCarTypeName(Type);
			if (!TypeName || !TypeName[0]) continue;

			char Buf[64];
			sprintf(Buf, "STOCK_%s", TypeName);

			if (bStringHash(Buf) != Hash) continue;

			FEPrintf(Pkg, hashof_racemode, "%s", TypeName);
			HasName = true;
			break;
		}

		if (!HasName) // If not stock
		{
			for (int Tuned = 0; Tuned < 20; Tuned++)
			{
				char Buf[64];
				sprintf(Buf, "TUNED_CAR_%d", Tuned);

				if (bStringHash(Buf) != Hash) continue;

				FEPrintf(Pkg, hashof_racemode, "%s", Buf);
				HasName = true;
				break;
			}
		}

		if (!HasName) FEPrintf(Pkg, hashof_racemode, ""); // If we couldn't find the name, leave it empty
	}
	else
	{
		DWORD SlotHash = *(DWORD*)((BYTE*)SelectedEntry + OffsetOfEntrySlotHash);
		if (SlotHash == 0 || SlotHash > (DWORD)NumPresetCars || !PresetCarsBase) return;

		DWORD PresetHash = PresetCarsBase[SlotHash - 1].PresetCarHash;

		if (PresetEntryCarType(SlotHash) >= 0)
		{
			int Type = PresetEntryCarType(SlotHash);
			char const* TypeName = (Type >= 0 && Type < CarCount) ? GetCarTypeName(Type) : nullptr;

			FEPrintf(Pkg, hashof_racemode, "%s", TypeName ? TypeName : "");
		}
		else
		{

			PresetCar* Preset = FindFEPresetCar(PresetHash);
			if (!Preset) return;

			// DisplayName from _PresetCars.ini was being read into the override and never used here,
			// so every preset showed the name the game gave it.
			PresetCarOverride* Override = FindPresetCarOverride(PresetHash);

			const char* Text = (Override && Override->DisplayName[0]) ? Override->DisplayName : Preset->Name;

			FEPrintf(Pkg, hashof_racemode, "%s", Text);
		}
	}

	DWORD* Label = (DWORD*)FEngFindObject(Pkg, hashof_racemode);
	if (Label)
	{
		BYTE* Pos = *(BYTE**)((BYTE*)Label + OffsetOfUIElementPos);
		if (Pos) *(float*)(Pos + OffsetOfUIPosLeftOffset) = 85.0f; // the label text is right aligned
	}
}

void __declspec(naked) UIQRCarSelect_RefreshHeaderCodeCave()
{
	_asm
	{
		pushad
		push ecx
		call UIQRCarSelect_PostRefreshHeader
		popad
		// We overwrote a jmp to UIQRCarSelect::UpdateSliders, so just do it
		push 0x497CD0
		retn
	}
}

// 0x579D70 EasterEggs::IsPresetUnlocked
int __stdcall IsPresetUnlocked_AlwaysTrue(DWORD PresetCarHash)
{
	return 1;
}

#define SelectedCarHandle(player) *(DWORD*)(_FEDatabase_0 + OffsetOfPlayers + (player) * SizeOfPlayer + OffsetOfD4 + 0x04)   // 0x83AAB8
#define SelectedCarCategory(player) *(DWORD*)(_FEDatabase_0 + OffsetOfPlayers + (player) * SizeOfPlayer + OffsetOfD4 + OffsetOfSelectCategory) // 0x83AAC0

FEStockCar* (__thiscall* FEPlayerCarDB_GetCarRecordByHandle)(FEPlayerCarDB* PlayerCarDB, unsigned int Handle) = (FEStockCar * (__thiscall*)(FEPlayerCarDB*, unsigned int))0x503510;
void(__thiscall* cFrontendDatabase_RestoreFromBackupDB)(DWORD* FrontendDatabase) = (void(__thiscall*)(DWORD*))0x5347C0;

// A loaded profile can name a car that doesn't exist in this session: a preset, cop or traffic entry
// (their handles are list indexes), saved by an older build or with other options. Every screen that
// reads the selected car expects it to exist, so point it at a real car instead.
void PresetValidateSelectedCars()
{
	for (int Player = 0; Player < 2; Player++)
	{
		FEPlayerCarDB* PlayerCarDB = Player ? FEPlayerCarDB_Player2 : FEPlayerCarDB_Player1;
		DWORD Handle = SelectedCarHandle(Player);

		if (!Handle || FEPlayerCarDB_GetCarRecordByHandle(PlayerCarDB, Handle)) continue;

		bReleasePrintf("PresetValidateSelectedCars: player %d selected car %08X not found, using the first stock car\n", Player + 1, Handle);

		SelectedCarHandle(Player) = PlayerCarDB->NumStockCars > 0 ? PlayerCarDB->StockCars[0].Hash : 0;
		if (SelectedCarCategory(Player) & PRESET_GROUP_MASK) SelectedCarCategory(Player) = 1 | 2; // stock and tuned
	}
}

// 0x4FBA7C FEPkgMemcardScreen::NotificationMessage, 0x4FD628 MemoryCardMainMenu::NotificationMessage
void __fastcall cFrontendDatabase_RestoreFromBackupDB_Hook(DWORD* FrontendDatabase, void* EDX_Unused)
{
	cFrontendDatabase_RestoreFromBackupDB(FrontendDatabase);
	PresetValidateSelectedCars();
}

void InitPresetCars()
{
	// Profile loads: a selected car that no longer exists is reset to a real one
	injector::MakeCALL(0x4FBA7C, cFrontendDatabase_RestoreFromBackupDB_Hook, true); // FEPkgMemcardScreen::NotificationMessage
	injector::MakeCALL(0x4FD628, cFrontendDatabase_RestoreFromBackupDB_Hook, true); // MemoryCardMainMenu::NotificationMessage

	if (UnlockSponsorCarsWithoutCheats)
	{
		injector::MakeJMP(0x579D70, IsPresetUnlocked_AlwaysTrue, true); // EasterEggs::IsPresetUnlocked
	}

	if (!PresetCarsInCustomize && !PresetCarsInQuickRace && !PresetCarsInOnline) return;

	injector::MakeJMP(0x4EED10, UIQRCarSelect_ScrollCarListsCodeCave, true);              // UIQRCarSelect::ScrollCarLists
	injector::MakeJMP(0x4B2855, UIQRCarSelect_RefreshHeaderCodeCave, true);            // UIQRCarSelect::RefreshHeader (tail)
	injector::MakeJMP(0x534850, FEPlayerCarDB_GetNumCarsForFilterCodeCave, true);      // FEPlayerCarDB::GetNumCarsForFilter
	injector::MakeJMP(0x5162D0, FEPlayerCarDB_GetCarFilteredCodeCave, true);		   // FEPlayerCarDB::GetCarFiltered
	injector::MakeJMP(0x503510, FEPlayerCarDB_GetCarRecordByHandleCodeCave, true);     // FEPlayerCarDB::GetCarRecordByHandle

	// Customize button in the car select
	injector::MakeCALL(0x4FCAE3, PresetIsCarSponsorCar, true); // UIQRCarSelect::NotificationMessage (online)
	injector::MakeCALL(0x4FCAFC, PresetIsCarStock, true);      // UIQRCarSelect::NotificationMessage (online)
	injector::MakeCALL(0x4FCBDD, PresetIsCarSponsorCar, true); // UIQRCarSelect::NotificationMessage (quick race, LAN)

	// Must come before the 0x552DBB patch below can ever run
	// 0x503550 FEPlayerCarDB::GetStockCarByHandle
	injector::MakeCALL(0x52A7A5, PresetGetStockCarByHandle, true); // FEPlayerCarDB::AddNewTunedCar

	// 0x5035C0 FEPlayerCarDB::GetTunedCarByHandle
	injector::MakeCALL(0x5163A5, PresetGetTunedCarByHandle, true); // FEPlayerCarDB::IsCarATunedCar
	injector::MakeCALL(0x520489, PresetGetTunedCarByHandle, true); // EnterShopFromFreeRoam
	injector::MakeCALL(0x52A6C8, PresetGetTunedCarByHandle, true); // FEPlayerCarDB::DeleteTunedCar
	injector::MakeCALL(0x52A717, PresetGetTunedCarByHandle, true); // FEPlayerCarDB::AddNewTunedCar
	injector::MakeCALL(0x52A72F, PresetGetTunedCarByHandle, true); // FEPlayerCarDB::AddNewTunedCar
	injector::MakeCALL(0x530A72, PresetGetTunedCarByHandle, true); // BeginCarTuning
	injector::MakeCALL(0x530A7C, PresetGetTunedCarByHandle, true); // BeginCarTuning
	injector::MakeCALL(0x552D70, PresetGetTunedCarByHandle, true); // BeginCarCustomize
	injector::MakeCALL(0x552D7A, PresetGetTunedCarByHandle, true); // BeginCarCustomize

	// 0x503680 FEPlayerCarDB::GetCareerCarByHandle
	injector::MakeCALL(0x4EDE79, PresetGetCareerCarByHandle, true); // UICareerCarLot::NotificationMessage
	injector::MakeCALL(0x513C3C, PresetGetCareerCarByHandle, true); // PlayerCareerState::GetCurrentCareerCar
	injector::MakeCALL(0x51552C, PresetGetCareerCarByHandle, true); // CareerUnlocker::IsCarPartUnlocked
	injector::MakeCALL(0x5155BD, PresetGetCareerCarByHandle, true); // CareerUnlocker::IsPerfPartUnlocked
	injector::MakeCALL(0x515650, PresetGetCareerCarByHandle, true); // CareerUnlocker::IsPerfPackageUnlocked
	injector::MakeCALL(0x516345, PresetGetCareerCarByHandle, true); // FEPlayerCarDB::IsCarCareerCar
	injector::MakeCALL(0x521B45, PresetGetCareerCarByHandle, true); // CarCustomizeManager::BuyPerfPart
	injector::MakeCALL(0x521BEE, PresetGetCareerCarByHandle, true); // CarCustomizeManager::IsPartPurchased
	injector::MakeCALL(0x527A26, PresetGetCareerCarByHandle, true); // EventPile::MaybeAddWorldChallenge
	injector::MakeCALL(0x527B15, PresetGetCareerCarByHandle, true); // EventPile::GetMaxNumberOfEventsByType
	injector::MakeCALL(0x527BD0, PresetGetCareerCarByHandle, true); // EventPile::GetRandomEvent
	injector::MakeCALL(0x527EB5, PresetGetCareerCarByHandle, true); // PlayerCareerState::BuildListOfEvents
	injector::MakeCALL(0x52843E, PresetGetCareerCarByHandle, true); // PlayerCareerState::GetCurrentPlayerStarRating
	injector::MakeCALL(0x528A29, PresetGetCareerCarByHandle, true); // PlayerCareerState::BuyCarPart
	injector::MakeCALL(0x52A6D6, PresetGetCareerCarByHandle, true); // FEPlayerCarDB::DeleteTunedCar
	injector::MakeCALL(0x53036C, PresetGetCareerCarByHandle, true); // CarCustomizeManager::IsPerfPartPurchased
	injector::MakeCALL(0x533D48, PresetGetCareerCarByHandle, true); // WorldChallengeState::GetUniquesPartsList
	injector::MakeCALL(0x5348FA, PresetGetCareerCarByHandle, true); // FEPlayerCarDB::CareerCarChosen
	injector::MakeCALL(0x53495A, PresetGetCareerCarByHandle, true); // UICareerCarLot::CommitTrade
	injector::MakeCALL(0x539C43, PresetGetCareerCarByHandle, true); // PartsCategoryRimsIsLocked
	injector::MakeCALL(0x54FED3, PresetGetCareerCarByHandle, true); // CarCustomizeManager::BuyPerfPackage
	injector::MakeCALL(0x552D99, PresetGetCareerCarByHandle, true); // BeginCarCustomize
	injector::MakeCALL(0x552DA3, PresetGetCareerCarByHandle, true); // BeginCarCustomize
	injector::MakeCALL(0x559B0D, PresetGetCareerCarByHandle, true); // ChooseSpinnerBrand::StartDim

	// 0x503640 FEPlayerCarDB::GetOnlineCarByHandle
	injector::MakeCALL(0x530A61, PresetGetOnlineCarByHandle, true); // BeginCarTuning
	injector::MakeCALL(0x552DAA, PresetGetOnlineCarByHandle, true); // BeginCarCustomize
	injector::MakeCALL(0x552DB4, PresetGetOnlineCarByHandle, true); // BeginCarCustomize

	injector::MakeJMP(0x552DBB, BeginCarCustomize_SetCarInstanceIfMissingCodeCave, true);       // BeginCarCustomize
	injector::MakeCALL(0x521151, PresetGetStockCarByCarType, true);                             // CarCustomizeManager::MaybeCommitChangesToCarStable
	injector::MakeJMP(0x4E2767, UIQRCarSelect_ScrollCars_RandomPartsCodeCave, true);            // UIQRCarSelect::ScrollCars

	// Going in-game with a preset picked. Online reaches its car through BuildCurrentRideForPlayer
	// instead, which finds a preset through the GetCarRecordByHandle patch above, but a race
	// started from a lobby can end up here as well.
	if (PresetCarsInQuickRace || PresetCarsInOnline)
	{
		injector::MakeJMP(0x525FBB, RaceStarter_SetupPlayerCarsAndStuff_FindPresetCarWhenTuningForIngameCarCodeCave, true);        // RaceStarter
	}
}

// moved from RideInfo.h to get rid of compiler errors
void __fastcall RideInfo_FillWithPreset(DWORD* RideInfo, void* EDX_Unused, DWORD preset_hash)
{
	PresetCar* preset = FindFEPresetCar(preset_hash);
	if (preset)
	{
		DWORD CarTypeNameHash = FEHashUpper(preset->CarTypeName);
		int type = ((::CarTypeInfo*)GetCarTypeInfoFromHash(CarTypeNameHash))->Index;

		if (type != ((::RideInfo*)RideInfo)->Type)
		{
			RideInfo_Init(RideInfo, type, 1, 0, 0);
		}
		RideInfo_SetStockParts((struct RideInfo*)RideInfo, EDX_Unused, 0);

		for (int i = CARSLOTID_BASE; i < CARSLOTID_NUM; ++i)
		{
			DWORD PartNameHash = preset->PartNameHashes[i];
			if (PartNameHash && PartNameHash != 1)
			{
				DWORD* part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, type, i, PartNameHash, 0, -1);
				if (part) RideInfo_SetPart((struct RideInfo*)RideInfo, EDX_Unused, i, part);
			}

			/* // May be unneccessary, as we already set stock parts beforehand
			if (i == CARSLOTID_TOP)
			{
				DWORD* part = CarPartDatabase_NewGetCarPart((DWORD*)_CarPartDB, type, i, 0, 0, -1);
				if (part) RideInfo_SetPart((struct RideInfo*)RideInfo, EDX_Unused, i, part);
			}
			*/
		}

		int PerformanceLevel = preset->PerformanceLevel;
		if (PerformanceLevel == -1)
		{
			for (int p = PERF_PART_WT_REMOVE_REAR_SEATS; p < PERF_PART_NUM_PERF_PARTS; p++) // Skip the last 3 fake parts
			{
				BYTE PerfPart = preset->PerformanceParts[p];
				if (PerfPart != -1)
					PhysicsUpgradeSpecification_InstallPerfPart_i((DWORD*)&((::RideInfo*)RideInfo)->mPhysics.mUpgrades, p, PerfPart != 0, 0);
			}
		}
		else PhysicsUpgradeSpecification_InstallAllPerfParts((DWORD*)&((::RideInfo*)RideInfo)->mPhysics.mUpgrades, PerformanceLevel, -1);
	}
	RidePhysicsInfo_RebuildPhysicsInfo_bbb((DWORD*)&((::RideInfo*)RideInfo)->mPhysics, 1, 1, 1);
}