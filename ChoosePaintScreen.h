#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

// 0x563C4C
void __declspec(naked) PushCantPaintTrunkDialogText()
{
    _asm
    {
        mov ebx, 0x740E3098 // CUSTOMIZE_CANT_PAINT_STOCK_TRUNK
        push 0x5636CD
        retn
    }
}

bool ChoosePaintScreen_CanPaintStockRims()
{
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    return SeparateRims && CarConfigs[CarTypeID].Textures.TireInnerMask;
}

bool ChoosePaintScreen_CanPaintSpinners()
{
    int WheelSlots[] = { CARSLOTID_FRONT_WHEEL, CARSLOTID_REAR_WHEEL };
    for (int WheelSlot : WheelSlots)
    {
        CarPart* Wheel = (CarPart*)RideInfo_GetPart((RideInfo*)gTheRideInfo, WheelSlot);
        if (Wheel && (Wheel->GroupNumber_UpgradeLevel >> 5) > 0
            && CarPart_HasAppliedAttribute((DWORD*)Wheel, CT_bStringHash("SPINNER_TEXTURE"))) return true;
        if (!SeparateRims) break;
    }
    return false;
}

bool __fastcall ChoosePaintScreen_CanPaintThisPart(ChoosePaintScreen* screen, void* EDX_Unused)
{
    bool result = 1; // al
    PaintSelectionThing* CategoryNode; // eax MAPDST
    int CarSlotID; // ecx
    int CarSlotIDToCheck; // esi
    DWORD* TheCarPart; // eax MAPDST
    int State = *(DWORD*)__PaintMenuState;

    if (State == 1)
        return 1;
    CategoryNode = (PaintSelectionThing*)screen->Options.pCurrentNode;
    CarSlotID = CARSLOTID_LAST_NONRENDER;
    if (CategoryNode)
        CarSlotID = CategoryNode->SlotID;
    switch (CarSlotID)
    {
    case CARSLOTID_BASE_PAINT:
        return 1;
    case CARSLOTID_PAINT_ENGINE:
        return CarCustomizeManager_IsEnginePaintable((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused);
    case CARSLOTID_PAINT_SPOILER:
        CarSlotIDToCheck = CARSLOTID_SPOILER;
        goto CheckIfPaintable;
    case CARSLOTID_PAINT_BRAKE:
        return CarCustomizeManager_AreBrakesPaintable((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused);
    case CARSLOTID_PAINT_EXHAUST:
        CarSlotIDToCheck = CARSLOTID_EXHAUST;
        goto CheckIfPaintable;
    case CARSLOTID_PAINT_AUDIO:
        return CarCustomizeManager_IsTrunkPaintable((CarCustomizeManager*)gCarCustomizeManager, EDX_Unused);
    case CARSLOTID_PAINT_SPINNER:
        return ChoosePaintScreen_CanPaintSpinners();
    case CARSLOTID_PAINT_RIM:
        CarSlotIDToCheck = CARSLOTID_FRONT_WHEEL;
        goto CheckIfPaintable;
    case CARSLOTID_PAINT_ROOF:
        CarSlotIDToCheck = CARSLOTID_ROOF;
        goto CheckIfPaintable;
    case CARSLOTID_PAINT_MIRROR:
        CarSlotIDToCheck = CARSLOTID_WING_MIRROR;
    CheckIfPaintable:
        TheCarPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, CarSlotIDToCheck);
        if (!TheCarPart
            || (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0xE0) == 0
                && !(CarSlotID == CARSLOTID_PAINT_RIM && ChoosePaintScreen_CanPaintStockRims())
                && !(CarSlotIDToCheck != CARSLOTID_FRONT_WHEEL && CarPart_IsPaintableAtAnyLevel((CarPart*)TheCarPart))
            || (CarSlotIDToCheck == CARSLOTID_SPOILER 
                || CarSlotIDToCheck == CARSLOTID_ROOF 
                || CarSlotIDToCheck == CARSLOTID_WING_MIRROR) // SPOILER, ROOF, WING_MIRROR
            && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("CARBONFIBRE"), 0)
                || CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("UNPAINTABLE"), 0))) // UNPAINTABLE
        {
            return 0;
        }
        break;
    default:
        result = 0;
        break;
    }
    return result;
}


DWORD __fastcall ChoosePaintScreen_GetPaintBrandHashFromCarSlotId(ChoosePaintScreen* screen, void* EDX_Unused, int CarSlotID)
{
    unsigned int FirstAvailableType = 0; // eax

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    int Min = CarConfigs[CarTypeID].Paint.PaintCustom ? 0 : 1;

    for (int i = Min; i < PaintGroups.size(); i++)
    {
        switch (CarSlotID)
        {
        case CARSLOTID_BASE_PAINT:
        case CARSLOTID_PAINT_SPOILER:
        case CARSLOTID_PAINT_ROOF:
        case CARSLOTID_PAINT_MIRROR:
        case CARSLOTID_PAINT_AUDIO:
            if (PaintGroups[i].AvailableForBody) FirstAvailableType = PaintGroups[i].BrandNameHash;
            break;
        case CARSLOTID_PAINT_ENGINE:
            if (PaintGroups[i].AvailableForHoses) FirstAvailableType = PaintGroups[i].BrandNameHash;
            break;
        case CARSLOTID_PAINT_BRAKE:
            if (PaintGroups[i].AvailableForBrakes) FirstAvailableType = PaintGroups[i].BrandNameHash;
            break;
        case CARSLOTID_PAINT_EXHAUST:
            if (PaintGroups[i].AvailableForMuffler) FirstAvailableType = PaintGroups[i].BrandNameHash;
            break;
        case CARSLOTID_PAINT_RIM:
        case CARSLOTID_PAINT_SPINNER:
            if (PaintGroups[i].AvailableForRims) FirstAvailableType = PaintGroups[i].BrandNameHash;
            break;
        case CARSLOTID_VINYL_COLOUR0_0:
        case CARSLOTID_VINYL_COLOUR0_1:
        case CARSLOTID_VINYL_COLOUR0_2:
        case CARSLOTID_VINYL_COLOUR0_3:
        case CARSLOTID_VINYL_COLOUR1_0:
        case CARSLOTID_VINYL_COLOUR1_1:
        case CARSLOTID_VINYL_COLOUR1_2:
        case CARSLOTID_VINYL_COLOUR1_3:
        case CARSLOTID_VINYL_COLOUR2_0:
        case CARSLOTID_VINYL_COLOUR2_1:
        case CARSLOTID_VINYL_COLOUR2_2:
        case CARSLOTID_VINYL_COLOUR2_3:
        case CARSLOTID_VINYL_COLOUR3_0:
        case CARSLOTID_VINYL_COLOUR3_1:
        case CARSLOTID_VINYL_COLOUR3_2:
        case CARSLOTID_VINYL_COLOUR3_3:
            if (PaintGroups[i].AvailableForVinyl) FirstAvailableType = PaintGroups[i].BrandNameHash;
            else FirstAvailableType = CT_bStringHash("VINYL");
            break;
        }

        if (FirstAvailableType) break;
    }

    return FirstAvailableType;
}

void __fastcall ChoosePaintScreen_BuildPaintCategoryList(ChoosePaintScreen* screen, void* EDX_Unused)
{
    DWORD* CarPart; // edi
    unsigned int NumColours; // eax
    PaintSelectionThing* APaintSelectionThing; // edi MAPDST
    bool IsLocked; // al MAPDST

    int State = *(DWORD*)__PaintMenuState;

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    switch (State)
    {
    case 0: // Paint Category Menu
    default:
        if (CarConfigs[CarTypeID].Paint.BasePaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_BASE_PAINT);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_BASE_PAINT,
                    CarConfigs[CarTypeID].Icons.PaintBasePaint,
                    CarConfigs[CarTypeID].Names.PaintBasePaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.SpoilerPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_SPOILER);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_SPOILER,
                    CarConfigs[CarTypeID].Icons.PaintSpoilerPaint,
                    CarConfigs[CarTypeID].Names.PaintSpoilerPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.RoofScoopPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_ROOF);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_ROOF,
                    CarConfigs[CarTypeID].Icons.PaintRoofScoopPaint,
                    CarConfigs[CarTypeID].Names.PaintRoofScoopPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.MirrorPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_MIRROR);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_MIRROR,
                    CarConfigs[CarTypeID].Icons.PaintMirrorPaint,
                    CarConfigs[CarTypeID].Names.PaintMirrorPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.RimPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_RIM);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_RIM,
                    CarConfigs[CarTypeID].Icons.PaintRimPaint,
                    CarConfigs[CarTypeID].Names.PaintRimPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.SpinnerPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_SPINNER);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_SPINNER,
                    CarConfigs[CarTypeID].Icons.PaintSpinnerPaint,
                    CarConfigs[CarTypeID].Names.PaintSpinnerPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.BrakePaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_BRAKE);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_BRAKE,
                    CarConfigs[CarTypeID].Icons.PaintBrakePaint,
                    CarConfigs[CarTypeID].Names.PaintBrakePaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.EnginePaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_ENGINE);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_ENGINE,
                    CarConfigs[CarTypeID].Icons.PaintEnginePaint,
                    CarConfigs[CarTypeID].Names.PaintEnginePaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.TrunkPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = 0; //ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_AUDIO);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_AUDIO,
                    CarConfigs[CarTypeID].Icons.PaintTrunkPaint,
                    CarConfigs[CarTypeID].Names.PaintTrunkPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        if (CarConfigs[CarTypeID].Paint.ExhaustPaint)
        {
            APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
            if (APaintSelectionThing)
            {
                IsLocked = ChoosePaintScreen_IsPaintMenuLocked(screen, CARSLOTID_PAINT_EXHAUST);
                PaintSelectionThing_Create(APaintSelectionThing,
                    CARSLOTID_PAINT_EXHAUST,
                    CarConfigs[CarTypeID].Icons.PaintExhaustPaint,
                    CarConfigs[CarTypeID].Names.PaintExhaustPaint,
                    0,
                    IsLocked);
                IconScrollerMenu_AddOption(screen, APaintSelectionThing);
            }
        }

        break;

    case 1: // Vinyl Paint
        CarPart = (DWORD*)*(DWORD*)0x839BB8;
        if (CarPart)
        {
            NumColours = CarPart_GetAppliedAttributeUParam(CarPart, CT_bStringHash("NUMREMAPCOLOURS"), 0);
            for (int i = 1; i <= NumColours; i++)
            {
                APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
                if (APaintSelectionThing)
                {
                    PaintSelectionThing_Create(APaintSelectionThing,
                        ChoosePaintScreen_GetCarSlotIDForVinylPaintLayer(screen, *(int*)_CurrCarSlotID, i),
                        FEngHashString("PAINT_ICON_%d", i),
                        CarPart_GetAppliedAttributeUParam(CarPart, FEngHashString("COLOR%dLANGUAGEHASH", i-1), CT_bStringHash("PAINT_CHOOSE_VINYL_COLORS")),
                        0,
                        0);
                    IconScrollerMenu_AddOption(screen, APaintSelectionThing);
                }
            }
        }
        break;

    /*case 2: // Decal Paint - Cut Feature
        APaintSelectionThing = (PaintSelectionThing*)j__malloc(sizeof(PaintSelectionThing));
        if (APaintSelectionThing)
        {
            PaintSelectionThing_Create(APaintSelectionThing, 97, bStringHash("PAINT_ICON_1"), bStringHash("PAINT_CHOOSE_DECAL_COLORS"), 0, 0);
            IconScrollerMenu_AddOption(screen, APaintSelectionThing);
        }
        else
            APaintSelectionThing = 0;
        break;*/
    }

    IconPanel_SetInitialPos(&screen->Options, 1);
    PaintSelectionThing* category = (PaintSelectionThing*)screen->Options.pCurrentNode;
    if (category)
        screen->PaintBrandHash = ChoosePaintScreen_GetPaintBrandHashFromCarSlotId(screen, EDX_Unused, category->SlotID);
    else
        screen->PaintBrandHash = PaintGroups[1].BrandNameHash;
}

int GetPaintIDFromType(DWORD PaintTypeHash)
{
    for (int i = 0; i < PaintGroups.size(); i++)
    {
        if (PaintTypeHash == PaintGroups[i].BrandNameHash) return i;
    }

    return 0;
}

DWORD GetPaintBrandNameHashFromType(DWORD PaintTypeHash)
{
    for (int i = 0; i < PaintGroups.size(); i++)
    {
        if (PaintTypeHash == PaintGroups[i].BrandNameHash) return PaintGroups[i].StringHash;
    }

    return 0;
}

// Whether a paint group shows up for a paint slot. The Stock group (PaintStockGroupID) is for the paints that can be taken off, also with UnifyPaints.
bool IsPaintGroupAvailable(int GroupID, int CarSlotID)
{
    if (GroupID == PaintStockGroupID)
    {
        switch (CarSlotID)
        {
        case CARSLOTID_PAINT_ENGINE:
        case CARSLOTID_PAINT_BRAKE:
        case CARSLOTID_PAINT_EXHAUST:
        case CARSLOTID_PAINT_AUDIO:
        case CARSLOTID_PAINT_RIM:
        case CARSLOTID_PAINT_SPINNER:
            return true;
        default:
            return false;
        }
    }

    if (UnifyPaints) return true;

    switch (CarSlotID)
    {
    case CARSLOTID_BASE_PAINT:
    case CARSLOTID_PAINT_SPOILER:
    case CARSLOTID_PAINT_ROOF:
    case CARSLOTID_PAINT_MIRROR:
    case CARSLOTID_PAINT_AUDIO:
        return PaintGroups[GroupID].AvailableForBody;
    case CARSLOTID_PAINT_ENGINE:
        return PaintGroups[GroupID].AvailableForHoses;
    case CARSLOTID_PAINT_BRAKE:
        return PaintGroups[GroupID].AvailableForBrakes;
    case CARSLOTID_PAINT_EXHAUST:
        return PaintGroups[GroupID].AvailableForMuffler;
    case CARSLOTID_PAINT_RIM:
    case CARSLOTID_PAINT_SPINNER:
        return PaintGroups[GroupID].AvailableForRims;
    case CARSLOTID_VINYL_COLOUR0_0:
    case CARSLOTID_VINYL_COLOUR0_1:
    case CARSLOTID_VINYL_COLOUR0_2:
    case CARSLOTID_VINYL_COLOUR0_3:
    case CARSLOTID_VINYL_COLOUR1_0:
    case CARSLOTID_VINYL_COLOUR1_1:
    case CARSLOTID_VINYL_COLOUR1_2:
    case CARSLOTID_VINYL_COLOUR1_3:
    case CARSLOTID_VINYL_COLOUR2_0:
    case CARSLOTID_VINYL_COLOUR2_1:
    case CARSLOTID_VINYL_COLOUR2_2:
    case CARSLOTID_VINYL_COLOUR2_3:
    case CARSLOTID_VINYL_COLOUR3_0:
    case CARSLOTID_VINYL_COLOUR3_1:
    case CARSLOTID_VINYL_COLOUR3_2:
    case CARSLOTID_VINYL_COLOUR3_3:
        return PaintGroups[GroupID].AvailableForVinyl;
    }

    return false;
}

int GetNumAvailablePaintIDFromType(int MinID, int CarSlotID)
{
    int result = 0;

    for (int i = MinID; i < PaintGroups.size(); i++)
        if (IsPaintGroupAvailable(i, CarSlotID)) result++;

    return result;
}

int GetNextAvailablePaintIDFromType(int CurrID, int MinID, int CarSlotID, int Direction)
{
    int num = 0;
    int *AvailableGroups = (int*)j__malloc(sizeof(int) * PaintGroups.size());

    // Get all available paint groups for the current car slot. The Stock group comes first.
    if (PaintStockGroupID != -1 && IsPaintGroupAvailable(PaintStockGroupID, CarSlotID)) AvailableGroups[num++] = PaintStockGroupID;
    for (int i = MinID; i < PaintGroups.size(); i++)
        if (i != PaintStockGroupID && IsPaintGroupAvailable(i, CarSlotID)) AvailableGroups[num++] = i;

	// Locate the current paint group ID in the available groups
    int loc = 0;

    for (int i = 0; i < num; i++)
    {
        if (AvailableGroups[i] == CurrID)
        {
            // If found, set the current ID to the index in the available groups
            loc = i;
            break;
        }
	}

	// Move to the next paint group in the specified direction
    loc += Direction;
    if (loc < 0) loc = num - 1;
    if (loc >= num) loc = 0;

    loc = AvailableGroups[loc];

	j__free(AvailableGroups);

    return loc;
}

void __fastcall ChoosePaintScreen_RedrawSwatches(ChoosePaintScreen* screen, void* EDX_Unused, int NewHighlightID)
{
    // Calculate datum offset
    char const* PackageName = screen->PackageName;
    bTList<PaintDatum>& Datums = screen->PaintDatums;
    PaintDatum* const End = (PaintDatum*)Datums.EndOfList();
    DWORD* TheCarPart;
    DWORD* FEObj;
    DWORD FEObjHsh;
    int NumHorDatums = screen->NumHorDatums; // ebx MAPDST
    int NumDatums = screen->NumDatums; // edi
    int CurrHighlightID;
    BYTE r, g, b, a;
    int i = 0;

    int DatumOffset_Prev = DatumOffset;

    if (!Datums.IsEmpty())
    {
        // Get current highlighted item
        CurrHighlightID = NewHighlightID;

        if (CurrHighlightID < DatumOffset)
        {
            DatumOffset -= NumHorDatums;
        }

        if (CurrHighlightID >= DatumOffset + NumPaintSwatchObjects)
        {
            DatumOffset += NumHorDatums;
            if (DatumOffset > NumDatums + NumHorDatums - NumPaintSwatchObjects) DatumOffset = NumDatums - (NumDatums % NumHorDatums) - NumPaintSwatchObjects;
        }

        if (DatumOffset < 0) DatumOffset = 0;
    }

    // Refresh swatches if necessary
    if (DatumOffset_Prev != DatumOffset)
    {
        // Make all swatch objects invisible first
        for (PaintDatum* dtm = Datums.GetHead(); dtm != End && i < NumPaintSwatchObjects; dtm = dtm->GetNext())
        {
            FEObjHsh = FEngHashString("PAINT_SWATCH_%d", i + 1);
            FEngSetInvisible_Pkg(PackageName, FEObjHsh);
            ++i;
        }

        // Refresh
        i = 0;
        int j = 0;
        for (PaintDatum* dtm = Datums.GetHead(); dtm != End && j < NumDatums; dtm = dtm->GetNext(), ++j)
        {
            if (j >= DatumOffset && i < NumPaintSwatchObjects)
            {
                TheCarPart = (DWORD*)dtm->ThePart;
                FEObjHsh = FEngHashString("PAINT_SWATCH_%d", i + 1);
                FEObj = (DWORD*)FEngFindObject(PackageName, FEObjHsh);
                if (FEObj) // set color
                {
                    FEngSetVisible(FEObj);

                    r = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPRED"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("RED"), 0)) % 256;
                    g = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPGREEN"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("GREEN"), 0)) % 256;
                    b = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPBLUE"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("BLUE"), 0)) % 256;
                    a = 255; // CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPALPHA"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("ALPHA"), 0)) % 256;

                    FEngSetColor(FEObj, b | ((g | ((r | 0xFFFFFF00) << 8)) << 8));
                    dtm->pSwatch = (FEObject*)FEObj;
                    ++i;
                }
            }
            else
            {
                dtm->pSwatch = nullptr; // not on screen
            }
        }
    }
}

// Moves the highlight image onto a swatch
void ChoosePaintScreen_MoveHighlight(ChoosePaintScreen* screen, PaintDatum* datum)
{
    float x, y;
    FEngGetCenter((DWORD*)datum->pSwatch, &x, &y);
    FEngSetCenter((DWORD*)screen->pHighlightImage, x + screen->SwatchSpacingX, y + screen->SwatchSpacingY);
}

// The Stock group's only swatch has no part: previewing or buying it empties the slot, as it is before any paint is bought
void ChoosePaintScreen_AddStockSwatch(ChoosePaintScreen* screen, int CarSlotID)
{
    PaintDatum* datum = (PaintDatum*)j__malloc(sizeof(PaintDatum));
    if (!datum) return;

    DWORD* FEObj = (DWORD*)FEngFindObject(screen->PackageName, FEngHashString("PAINT_SWATCH_%d", 1));
    if (FEObj)
    {
        FEngSetVisible(FEObj);
        FEngSetColor(FEObj, 0xFF808080);
    }

    datum->ThePart = nullptr;
    datum->field_0C = CarSlotID;
    datum->pSwatch = (FEObject*)FEObj;
    screen->PaintDatums.AddTail(datum);
    screen->NumDatums = 1;
}

// 0x530869 ChoosePaintScreen::IsPaintMenuLocked: paints are checked by their group and upgrade level only
bool __fastcall ChoosePaintScreen_IsPaintAvailable_Hook(ChoosePaintScreen* screen, void* EDX_Unused, DWORD* TheCarPart)
{
    CarPartUnlockState State = CarPart_GetUnlockStateForFilter(CarCustomizeManager_GetPartUnlockFilter(), (CarPart*)TheCarPart);
    if (State != CARPART_UNLOCK_BY_GAME) return State == CARPART_UNLOCKED;

    return ChoosePaintScreen_IsPaintAvailable(screen, TheCarPart);
}

void __fastcall ChoosePaintScreen_BuildPaintList(ChoosePaintScreen* screen, void* EDX_Unused)
{
    DWORD* TheCarPart;
    char const* PackageName = screen->PackageName;
    bTList<PaintDatum>& Datums = screen->PaintDatums;

    DWORD FEObjHsh;
    DWORD* FEObj;
    BYTE r, g, b, a;

    int SelectedDatum = 0;

    // Clean the datum list
    while (!Datums.IsEmpty())
        j__free(Datums.RemoveHead());

    // Make all swatch objects invisible first
    for (int i = 0; i < NumPaintSwatchObjects; i++)
    {
        FEObjHsh = FEngHashString("PAINT_SWATCH_%d", i + 1);
        FEngSetInvisible_Pkg(PackageName, FEObjHsh);
    }

    PaintSelectionThing* category = (PaintSelectionThing*)screen->Options.pCurrentNode;
    screen->Highlighted = nullptr;
    screen->NumDatums = 0;

    if (category)
    {
        int CarSlotID = category->SlotID;

        // Get brand of the installed part
        SelectablePart* SetupPart = CarCustomizeManager_FindInPaintSetup((CarCustomizeManager*)gCarCustomizeManager, CarSlotID);
        DWORD* InstalledPart = SetupPart ? (DWORD*)SetupPart->ThePart : RideInfo_GetPart((RideInfo*)gTheRideInfo, CarSlotID); // null in the setup: taken off

        if (InstalledPart)
        {
            if (screen->UseInstalledBrand) screen->PaintBrandHash = CarPart_GetAppliedAttributeUParam(InstalledPart, CT_bStringHash("BRAND_NAME"), 0); // BRAND_NAME
        }

        screen->UseInstalledBrand = 0;

        // Get parts list
        bTList<SelectablePart> PartsList;
        PartsList.InitList();
        if (PaintStockGroupID != -1 && screen->PaintBrandHash == PaintGroups[PaintStockGroupID].BrandNameHash)
            ChoosePaintScreen_AddStockSwatch(screen, CarSlotID);
        else
            GetPartsList(CarSlotID, &PartsList, screen->PaintBrandHash, 0);

        // Traverse the list, create datums and color the Paint Swatch objects
        for (SelectablePart* selPart = PartsList.GetHead();
            selPart != (SelectablePart*)PartsList.EndOfList();
            selPart = selPart->GetNext())
        {
            TheCarPart = (DWORD*)selPart->ThePart;

            if (TheCarPart && ChoosePaintScreen_IsPaintAvailable_Hook(screen, EDX_Unused, TheCarPart))
            {
                if (TheCarPart == InstalledPart) SelectedDatum = screen->NumDatums;

                // Make visible
                FEObjHsh = FEngHashString("PAINT_SWATCH_%d", screen->NumDatums + 1);
                FEObj = (DWORD*)FEngFindObject(PackageName, FEObjHsh);
                if (FEObj) FEngSetVisible(FEObj);

                // Add datum
                PaintDatum* datum = (PaintDatum*)j__malloc(sizeof(PaintDatum));
                if (datum)
                {
                    datum->ThePart = (CarPart*)TheCarPart;
                    datum->field_0C = CarSlotID;
                    datum->pSwatch = (FEObject*)FEObj;
                    Datums.AddTail(datum);

                    if (FEObj) // set color
                    {
                        r = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPRED"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("RED"), 0)) % 256;
                        g = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPGREEN"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("GREEN"), 0)) % 256;
                        b = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPBLUE"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("BLUE"), 0)) % 256;
                        a = 255; // CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("DISPALPHA"), CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("ALPHA"), 0)) % 256;

                        FEngSetColor(FEObj, b | ((g | ((r | 0xFFFFFF00) << 8)) << 8));
                    }
                }
            }

            // Get next
            ++screen->NumDatums;
        }

        // Show or hide locked icon
        if (Datums.IsEmpty()) // no datum
            FEngSetScript_Pkg(PackageName, CT_bStringHash("LOCK_MASTER_2"), "SHOW", 1);
        else
        {
            FEngSetScript_Pkg(PackageName, CT_bStringHash("LOCK_MASTER_2"), "HIDE", 1);

            // Refresh if selected one is out of bounds
            if (SelectedDatum >= NumPaintSwatchObjects) ChoosePaintScreen_RedrawSwatches(screen, EDX_Unused, SelectedDatum);

            // Highlight selected
            screen->Highlighted = SelectedDatum ? (PaintDatum*)Datums.GetNode(SelectedDatum) : Datums.GetHead();

            if (screen->Highlighted)
                ChoosePaintScreen_MoveHighlight(screen, screen->Highlighted);
        }

        // Cleanup
        while (!PartsList.IsEmpty())
            j__free(PartsList.RemoveHead());
    }
}

void __fastcall ChoosePaintScreen_ScrollPaintTypes(ChoosePaintScreen* screen, void* EDX_Unused, unsigned int MessageHash)
{
    int v10; // eax

    DWORD CurrPaintType = screen->PaintBrandHash;
    char const* PackageName = screen->PackageName;

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    PaintSelectionThing* CategoryNode = (PaintSelectionThing*)screen->Options.pCurrentNode;
    int CarSlotID = 63; // BASE_PAINT
    if (CategoryNode) CarSlotID = CategoryNode->SlotID;

    int Min = CarConfigs[CarTypeID].Paint.PaintCustom ? 0 : 1;
    int Curr = GetPaintIDFromType(CurrPaintType);

    if (GetNumAvailablePaintIDFromType(Min, CarSlotID) > 1)
    {
        switch (MessageHash)
        {
        case CT_bStringHash("PAD_LTRIGGER"):
            //if (--Curr < Min) Curr = Max;
            Curr = GetNextAvailablePaintIDFromType(Curr, Min, CarSlotID, -1);
            break;

        case CT_bStringHash("PAD_RTRIGGER"):
            //if (++Curr > Max) Curr = Min;
            Curr = GetNextAvailablePaintIDFromType(Curr, Min, CarSlotID, 1);
            break;
        }

        screen->PaintBrandHash = PaintGroups[Curr].BrandNameHash;
    }

    if (screen->PaintBrandHash == CurrPaintType)
        return;

    if (screen->Highlighted && screen->Highlighted->pSwatch)
        FEngSetScript_Obj((DWORD*)screen->Highlighted->pSwatch, "Unhighlight", 1);

    ChoosePaintScreen_BuildPaintList(screen, EDX_Unused);
    if (screen->PaintDatums.IsEmpty())
    {
        FEngSetInvisible_Pkg(PackageName, CT_bStringHash("U2_PAINT_HIGHLIGHT"));
        FEngSetScript_Pkg(PackageName, CT_bStringHash("LOCK_MASTER_2"), "SHOW", 1);
        if (*(int*)0x850078 == 1)
            FEngSetInvisible_Pkg(PackageName, CT_bStringHash("CASH"));
        goto RefreshHeader;
    }
    FEngSetVisible_Pkg(PackageName, CT_bStringHash("U2_PAINT_HIGHLIGHT"));
    FEngSetScript_Pkg(PackageName, CT_bStringHash("U2_PAINT_HIGHLIGHT"), "BLINK", 1);
    FEngSetScript_Pkg(PackageName, CT_bStringHash("LOCK_MASTER_2"), "HIDE", 1);
    if (*(int*)0x850078 == 1)
        FEngSetVisible_Pkg(PackageName, CT_bStringHash("CASH"));
    if (!screen->Highlighted || !CategoryNode)
    {
    RefreshHeader:
        MenuScreen_RefreshHeader(screen);
        return;
    }
    CarCustomizeManager_PreviewPaintPart(
        (DWORD*)gCarCustomizeManager,
        CategoryNode->SlotID,
        (DWORD*)screen->Highlighted->ThePart);
    if (screen->Highlighted->pSwatch)
        FEngSetScript_Obj((DWORD*)screen->Highlighted->pSwatch, "Highlight", 1);
    v10 = PlayerCareerState_GetCarPartCost_Game(
        (DWORD*)ThePlayerCareer,
        CategoryNode->SlotID,
        (DWORD*)screen->Highlighted->ThePart);
    FEPrintf_ObjName(PackageName, "CASH", "%$d", v10);
    MenuScreen_RefreshHeader(screen);
}

void __fastcall ChoosePaintScreen_RefreshHeader(ChoosePaintScreen* screen, void* EDX_Unused)
{
    DWORD hsh; // eax MAPDST
    DWORD CarSlotID; // ecx

    PaintSelectionThing* CategoryNode = (PaintSelectionThing*)screen->Options.pCurrentNode;
    FEngSetLanguageHash_obj((DWORD*)screen->pOptionName, CategoryNode ? CategoryNode->NameHash : 0);
    CarSlotID = 169;                              // MISC
    if (CategoryNode)
        CarSlotID = CategoryNode->SlotID;

    int State = *(DWORD*)__PaintMenuState;

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    int Min = CarConfigs[CarTypeID].Paint.PaintCustom ? 0 : 1;

    if (GetNumAvailablePaintIDFromType(Min, CarSlotID) > 1)
    {
        FEngSetVisible_Pkg(screen->PackageName, CT_bStringHash("LTRIGGER_ICON")); // LTRIGGER_ICON
        FEngSetVisible_Pkg(screen->PackageName, CT_bStringHash("RTRIGGER_ICON")); // RTRIGGER_ICON
    }
    else
    {
        
        FEngSetInvisible_Pkg(screen->PackageName, CT_bStringHash("LTRIGGER_ICON")); // LTRIGGER_ICON
        FEngSetInvisible_Pkg(screen->PackageName, CT_bStringHash("RTRIGGER_ICON")); // RTRIGGER_ICON
    }
    
    //if (State == 1) FEngSetInvisible_Pkg(screen->PackageName, 0x31A9C0A); // PAINTTYPEGROUP
    //hsh = bStringHash2("_PAINT", screen->PaintBrandHash);
    hsh = GetPaintBrandNameHashFromType(screen->PaintBrandHash);
    FEngPrintf((DWORD*)screen->pPaintText, "");
    FEngSetLanguageHash_obj((DWORD*)screen->pPaintText, hsh);

    if (screen->Highlighted)
        ChoosePaintScreen_MoveHighlight(screen, screen->Highlighted);
}

void __fastcall ChoosePaintScreen_ScrollVertically(ChoosePaintScreen* screen, void* EDX_Unused, unsigned int MessageHash)
{
    int CurrHighlightID; // ecx
    int NumHorDatums = screen->NumHorDatums; // ebx MAPDST
    int NumDatums = screen->NumDatums; // edi
    int NewHighlightID; // eax
    bNode* Node; // eax

    if (!screen->PaintDatums.IsEmpty()
        && NumDatums > NumHorDatums)
    {
        CurrHighlightID = screen->PaintDatums.TraversebList(screen->Highlighted) - 1;

        switch (MessageHash)
        {
        case CT_bStringHash("PAD_UP"):
            if (CurrHighlightID < NumHorDatums) // if in first line
            {
                NewHighlightID = CurrHighlightID + NumDatums - (NumDatums % NumHorDatums);
                if (NewHighlightID >= NumDatums) NewHighlightID -= NumHorDatums;
            }
            else // other lines
            {
                NewHighlightID = CurrHighlightID - NumHorDatums;
            }
            break;

        case CT_bStringHash("PAD_DOWN"):
            if (CurrHighlightID < NumDatums - NumHorDatums) // if in last line
            {
                NewHighlightID = NumHorDatums + CurrHighlightID;
            }
            else
            {
                NewHighlightID = CurrHighlightID + (NumDatums % NumHorDatums) - NumDatums;
                if (NewHighlightID < 0) NewHighlightID += NumHorDatums;
            }
            break;
        }

        // Scroll paint datum list to ensure new selection is visible
        ChoosePaintScreen_RedrawSwatches(screen, EDX_Unused, NewHighlightID);

        Node = screen->PaintDatums.GetNode(NewHighlightID/* - DatumOffset*/);

        if (Node)
            screen->Highlighted = (PaintDatum*)Node;
    }
}

void __fastcall ChoosePaintScreen_ScrollPaints(ChoosePaintScreen* screen, void* EDX_Unused, unsigned int MessageHash)
{
    if (!screen->PaintDatums.IsEmpty())
    {
        PaintDatum* CurrHighlight = screen->Highlighted;

        if (MessageHash == CT_bStringHash("PAD_LEFT") || MessageHash == CT_bStringHash("PAD_RIGHT"))
        {
            ChoosePaintScreen_ScrollHorizontally(screen, MessageHash);
        }
        else if (MessageHash == CT_bStringHash("PAD_UP") || MessageHash == CT_bStringHash("PAD_DOWN"))
        {
            ChoosePaintScreen_ScrollVertically(screen, EDX_Unused, MessageHash);
        }

        PaintDatum* NewHighlight = screen->Highlighted;

        if (NewHighlight)
        {
            if (NewHighlight != CurrHighlight)
            {
                if (CurrHighlight->pSwatch) FEngSetScript_Obj((DWORD*)CurrHighlight->pSwatch, "Unhighlight", 1);
                if (NewHighlight->pSwatch) FEngSetScript_Obj((DWORD*)NewHighlight->pSwatch, "Highlight", 1);
            }

            PaintSelectionThing* category = (PaintSelectionThing*)screen->Options.pCurrentNode;
            if (category)
            {
                CarCustomizeManager_PreviewPaintPart((DWORD*)gCarCustomizeManager, category->SlotID, (DWORD*)NewHighlight->ThePart);
                ChoosePaintScreen_MoveHighlight(screen, NewHighlight);
                int CarPartCost = PlayerCareerState_GetCarPartCost_Game((DWORD*)ThePlayerCareer, category->SlotID, (DWORD*)NewHighlight->ThePart);
                FEPrintf_ObjName(screen->PackageName, "Cash", "%$d", CarPartCost);
            }
            /*
            char const* name = GetLocalizedString(GetPaintBrandNameHashFromType(screen->PaintBrandHash));
            int CurrHighlightID = screen->PaintDatums.TraversebList(screen->Highlighted);
            FEngPrintf((DWORD*)screen->pPaintText, "%s^%d/%d", name, CurrHighlightID, screen->NumDatums); // fix "capa del palvo"*/
        }
    }
}

void __fastcall ChoosePaintScreen_StartBrowsingPaints(ChoosePaintScreen* screen, void* EDX_Unused)
{
    ChoosePaintScreen_StartBrowsingPaints_Game(screen);

    // Do custom animations
    if (!screen->PaintDatums.IsEmpty())
    {
        PaintSelectionThing* category = (PaintSelectionThing*)screen->Options.pCurrentNode;
        if (category)
        {
            GetAndDoFEPartAnim(category->SlotID, 1, 1.0f);
        }
    }
}

void __fastcall ChoosePaintScreen_StopBrowsingPaints(ChoosePaintScreen* screen, void* EDX_Unused, bool ass)
{
    ChoosePaintScreen_StopBrowsingPaints_Game(screen, ass);

    // Do custom animations
    PaintSelectionThing* category = (PaintSelectionThing*)screen->Options.pCurrentNode;
    if (category)
    {
        GetAndDoFEPartAnim(category->SlotID, 0, 1.0f);
    }
}
