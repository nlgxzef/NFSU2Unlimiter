#include "stdio.h"
#include "InGameFunctions.h"
#include "UnlockSystem.h"
#include "PartLink.h"
#include "ChooseRimBrand.h"

#define _CurrCarSlotID 0x8389A8

#define _PartNode_vtbl 0x79AFDC

// A PartNode the way BuildPartsList builds one (inline in the game; malloc 0x30, vtable 0x79AFDC)
PartNode* PartNode_New(CarPart* part)
{
    PartNode* node = (PartNode*)j__malloc(sizeof(PartNode));
    if (!node) return nullptr;

    node->vtbl = (void*)_PartNode_vtbl;
    node->Item = (unsigned int)part;
    node->FEngObject = nullptr;
    node->XPos = 0.0f;
    node->YPos = 0.0f;
    node->IsGreyOut = false;
    node->IsFlashable = true;
    node->Locked = false;
    node->field_23 = false;
    node->ThePart = part;
    return node;
}

// A CategoryNode the way SetupCarbonParts builds one (inline in the game; malloc 0x40, vtable 0x79BE34)
CategoryNode* CategoryNode_New(unsigned int CarSlotID, unsigned int NameHash, bool locked)
{
    CategoryNode* node = (CategoryNode*)j__malloc(sizeof(CategoryNode));
    if (!node) return nullptr;

    node->vtbl = (void*)_CategoryNode_vtbl;
    node->Item = CarSlotID;
    node->FEngObject = nullptr;
    node->XPos = 0.0f;
    node->YPos = 0.0f;
    node->IsGreyOut = false;
    node->IsFlashable = true;
    node->Locked = locked;
    node->field_23 = true;
    node->NameHash = NameHash;
    node->CurrentPart = nullptr;
    node->SnapToInstalledPart = true;
    node->PartsList.InitList();
    return node;
}

// Adds a node to a scroller and sets its icon; returns the node's FEObject or null
FEObject* ThumbnailScroller_AddNodeWithIcon(ThumbnailScroller* scroller, ThumbnailNode* node, unsigned int icon)
{
    FEObject* obj = ThumbnailScroller_AddNode(scroller, node, 1, -1);
    if (obj && obj->Handle != icon)
    {
        obj->Handle = icon;
        obj->Flags |= 0x400000u; // requires refresh
    }
    return obj;
}

// Appends a SelectablePart the way the game's parts lists do (malloc 0x10)
SelectablePart* SelectablePart_AddTail(bTList<SelectablePart>* list, CarPart* part)
{
    SelectablePart* node = (SelectablePart*)j__malloc(sizeof(SelectablePart));
    if (!node) return nullptr;

    node->ThePart = part;
    node->field_0C = 0;
    list->AddTail(node);
    return node;
}


void __fastcall PartSelectionScreen_DoSpecialScroll(PartSelectionScreen* screen, void* EDX_Unused, ThumbnailNode* category, bool on)
{
    if (category)
    {
        if (dword_838990 == 0)
        {
            int CarSlotID = category->Item;
            GetAndDoFEPartAnim(CarSlotID, on, 1.0f);

            if (!on && (CarSlotID == CARSLOTID_HEADLIGHT || CarSlotID == CARSLOTID_BRAKELIGHT))
            {
                *(bool*)_RenderFECarFlares = on;
            }
        }
    }
}

void PartSelectionScreen_AddCategoryCarbonChecked(PartSelectionScreen* PSS, unsigned int TextureHash, unsigned int LanguageHash)
{
    static const int CarbonSlots[] =
    {
        CARSLOTID_HOOD, CARSLOTID_SPOILER, CARSLOTID_ROOF, CARSLOTID_WING_MIRROR,
        CARSLOTID_DOOR_LEFT, CARSLOTID_DOOR_RIGHT,
    };

    for (int i = 0; i < (int)(sizeof(CarbonSlots) / sizeof(CarbonSlots[0])); i++)
    {
        if (!PartLink_IsSlotHidden(CarbonSlots[i]))
        {
            PartSelectionScreen_AddCategoryCarbon(PSS, TextureHash, LanguageHash);
            return;
        }
    }
}

void PartSelectionScreen_AddCategoryChecked(PartSelectionScreen* PSS, unsigned int CarSlotID, unsigned int TextureHash, unsigned int LanguageHash, bool unk)
{
    if (PartLink_IsSlotHidden((int)CarSlotID)) return;

    PartSelectionScreen_AddCategory(PSS, CarSlotID, TextureHash, LanguageHash, unk);
}

bool PartLinkStripHidden[CARSLOTID_NUM];
DWORD PartLinkStripSwapTarget[CARSLOTID_NUM];

void __fastcall PartSelectionScreen_RefreshHeader(PartSelectionScreen* screen, void* EDX_Unused); // defined below

void __fastcall PartSelectionScreen_SetupBodyShop(PartSelectionScreen* screen, void* EDX_Unused)
{
    RideInfo_UpdatePartsEnabled((RideInfo*)gTheRideInfo, nullptr);

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    char const* PartSelectionScreenPackage = screen->PackageName;

    PartSelectionScreen_ResetCategories(&screen->Categories);
    if (CarConfigs[CarTypeID].BodyShop.FrontBumper)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_FRONT_BUMPER,
            CarConfigs[CarTypeID].Icons.BodyShopFrontBumper,
            CarConfigs[CarTypeID].Names.BodyShopFrontBumper,
            0); // FRONT_BUMPER
    
    if (CarConfigs[CarTypeID].BodyShop.RearBumper)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_REAR_BUMPER,
            CarConfigs[CarTypeID].Icons.BodyShopRearBumper,
            CarConfigs[CarTypeID].Names.BodyShopRearBumper,
            0); // REAR_BUMPER
    
    if (CarConfigs[CarTypeID].BodyShop.Skirt)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_SKIRT,
            CarConfigs[CarTypeID].Icons.BodyShopSkirt,
            CarConfigs[CarTypeID].Names.BodyShopSkirt,
            0); // SKIRT
    
    if (CarConfigs[CarTypeID].BodyShop.Fender)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_FENDER,
            CarConfigs[CarTypeID].Icons.BodyShopFender,
            CarConfigs[CarTypeID].Names.BodyShopFender,
            0); // FENDER
 
    if (CarConfigs[CarTypeID].BodyShop.Quarter)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_QUARTER,
            CarConfigs[CarTypeID].Icons.BodyShopQuarter,
            CarConfigs[CarTypeID].Names.BodyShopQuarter,
            0); // QUARTER
    
    if (CarConfigs[CarTypeID].BodyShop.Spoiler)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_SPOILER,
            CarConfigs[CarTypeID].Icons.BodyShopSpoiler,
            CarConfigs[CarTypeID].Names.BodyShopSpoiler,
            0); // SPOILER
    
    if (CarConfigs[CarTypeID].BodyShop.Hood)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_HOOD,
            CarConfigs[CarTypeID].Icons.BodyShopHood,
            CarConfigs[CarTypeID].Names.BodyShopHood,
            0); // HOOD

    if (CarConfigs[CarTypeID].BodyShop.Engine && !CarConfigs[CarTypeID].Main.SyncVisualPartsWithPhysics)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_ENGINE,
            CarConfigs[CarTypeID].Icons.BodyShopEngine,
            CarConfigs[CarTypeID].Names.BodyShopEngine,
            0); // ENGINE
    
    if (CarConfigs[CarTypeID].BodyShop.Trunk)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_TRUNK,
            CarConfigs[CarTypeID].Icons.BodyShopTrunk,
            CarConfigs[CarTypeID].Names.BodyShopTrunk,
            0); // TRUNK
    
    if (CarConfigs[CarTypeID].BodyShop.RoofScoops)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_ROOF,
            CarConfigs[CarTypeID].Icons.BodyShopRoofScoops,
            CarConfigs[CarTypeID].Names.BodyShopRoofScoops,
            0); // ROOF
    
    if (CarConfigs[CarTypeID].BodyShop.Interior)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_BASE,
            CarConfigs[CarTypeID].Icons.BodyShopInterior,
            CarConfigs[CarTypeID].Names.BodyShopInterior,
            0); // BASE
    
    if (CarConfigs[CarTypeID].BodyShop.Roof)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_TOP,
            CarConfigs[CarTypeID].Icons.BodyShopRoof,
            CarConfigs[CarTypeID].Names.BodyShopRoof,
            0); // TOP
    
    if (CarConfigs[CarTypeID].BodyShop.Headlights)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_HEADLIGHT,
            CarConfigs[CarTypeID].Icons.BodyShopHeadlights,
            CarConfigs[CarTypeID].Names.BodyShopHeadlights,
            0); // HEADLIGHT
    
    if (CarConfigs[CarTypeID].BodyShop.Taillights)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_BRAKELIGHT,
            CarConfigs[CarTypeID].Icons.BodyShopTaillights,
            CarConfigs[CarTypeID].Names.BodyShopTaillights,
            0); // BRAKELIGHT
    
    if (CarConfigs[CarTypeID].BodyShop.Mirrors)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_WING_MIRROR,
            CarConfigs[CarTypeID].Icons.BodyShopMirrors,
            CarConfigs[CarTypeID].Names.BodyShopMirrors,
            0); // WING_MIRROR
    
    if (CarConfigs[CarTypeID].BodyShop.Exhaust)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_EXHAUST,
            CarConfigs[CarTypeID].Icons.BodyShopExhaust,
            CarConfigs[CarTypeID].Names.BodyShopExhaust,
            0); // EXHAUST
    
    if (CarConfigs[CarTypeID].BodyShop.Rims)
        PartSelectionScreen_AddCategoryRims(screen,
            CarConfigs[CarTypeID].Icons.BodyShopRims,
            CarConfigs[CarTypeID].Names.BodyShopRims);

    if (CarConfigs[CarTypeID].BodyShop.Tires)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_UL_TIRE_TEXTURE,
            CarConfigs[CarTypeID].Icons.BodyShopTires,
            CarConfigs[CarTypeID].Names.BodyShopTires,
            0); // TIRES

    if (CarConfigs[CarTypeID].BodyShop.Brakes && !CarConfigs[CarTypeID].Main.SyncBrakesWithPhysics)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_FRONT_BRAKE,
            CarConfigs[CarTypeID].Icons.BodyShopBrakes,
            CarConfigs[CarTypeID].Names.BodyShopBrakes,
            0); // FRONT_BRAKE
    
    if (CarConfigs[CarTypeID].BodyShop.CarbonFiber)
        PartSelectionScreen_AddCategoryCarbonChecked(screen,
            CarConfigs[CarTypeID].Icons.BodyShopCarbonFiber,
            CarConfigs[CarTypeID].Names.BodyShopCarbonFiber);
    
    if (CarConfigs[CarTypeID].BodyShop.WideBodyKits)
        PartSelectionScreen_AddCategoryChecked(screen,
            CARSLOTID_WIDE_BODY,
            CarConfigs[CarTypeID].Icons.BodyShopWideBodyKits,
            CarConfigs[CarTypeID].Names.BodyShopWideBodyKits,
            0); // WIDE_BODY
    
    int NumAttachments = CarConfigs[CarTypeID].BodyShop.Attachments;

    static const int AttachmentSlots[11] = {
        CARSLOTID_DAMAGE_FRONT,
        CARSLOTID_DAMAGE_REAR,
        CARSLOTID_DAMAGE_LEFT,
        CARSLOTID_DAMAGE_RIGHT,
        CARSLOTID_DAMAGE_TOP,
        CARSLOTID_DOOR_PANEL_LEFT,
        CARSLOTID_DOOR_PANEL_RIGHT,
        CARSLOTID_DOOR_SILL_LEFT,
        CARSLOTID_DOOR_SILL_RIGHT,
        CARSLOTID_HOOD_UNDER,
        CARSLOTID_TRUNK_UNDER,
    };

    int AttachmentAvailable[] = {
        CarConfigs[CarTypeID].BodyShop.Attachment0,
        CarConfigs[CarTypeID].BodyShop.Attachment1,
        CarConfigs[CarTypeID].BodyShop.Attachment2,
        CarConfigs[CarTypeID].BodyShop.Attachment3,
        CarConfigs[CarTypeID].BodyShop.Attachment4,
        CarConfigs[CarTypeID].BodyShop.Attachment5,
        CarConfigs[CarTypeID].BodyShop.Attachment6,
        CarConfigs[CarTypeID].BodyShop.Attachment7,
        CarConfigs[CarTypeID].BodyShop.Attachment8,
        CarConfigs[CarTypeID].BodyShop.Attachment9,
        CarConfigs[CarTypeID].BodyShop.Attachment10
    };

    DWORD AttachmentIcons[] = {
        CarConfigs[CarTypeID].Icons.BodyShopAttachment0,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment1,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment2,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment3,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment4,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment5,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment6,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment7,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment8,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment9,
        CarConfigs[CarTypeID].Icons.BodyShopAttachment10
    };
    DWORD AttachmentNames[] = {
        CarConfigs[CarTypeID].Names.BodyShopAttachment0,
        CarConfigs[CarTypeID].Names.BodyShopAttachment1,
        CarConfigs[CarTypeID].Names.BodyShopAttachment2,
        CarConfigs[CarTypeID].Names.BodyShopAttachment3,
        CarConfigs[CarTypeID].Names.BodyShopAttachment4,
        CarConfigs[CarTypeID].Names.BodyShopAttachment5,
        CarConfigs[CarTypeID].Names.BodyShopAttachment6,
        CarConfigs[CarTypeID].Names.BodyShopAttachment7,
        CarConfigs[CarTypeID].Names.BodyShopAttachment8,
        CarConfigs[CarTypeID].Names.BodyShopAttachment9,
        CarConfigs[CarTypeID].Names.BodyShopAttachment10
    };

    for (int i = 0; i < NumAttachments; i++)
    {
        if (AttachmentAvailable[i])
            PartSelectionScreen_AddCategoryChecked(screen,
            AttachmentSlots[i],
            AttachmentIcons[i],
            AttachmentNames[i],
            0);
    }

    if (*(BYTE*)0x839BC0)
    {
        *(BYTE*)0x839BC0 = 0;
        FEngSetLastButton(PartSelectionScreenPackage, 29);
    }
    else if (FEngGetLastButton(PartSelectionScreenPackage) == -1)
    {
        FEngSetLastButton(PartSelectionScreenPackage, 1);
    }
    unsigned int LastButton = FEngGetLastButton(PartSelectionScreenPackage);
    ThumbnailScroller_SnapToItem(&screen->Categories, LastButton);

    for (int i = 0; i < CARSLOTID_NUM; i++)
    {
        PartLinkStripHidden[i] = PartLink_IsSlotHidden(i);
        PartLinkStripSwapTarget[i] = PartLinkSwapTarget[i];
    }

    //PartSelectionScreen_DoSpecialScroll(screen, EDX_Unused, PartSelectionScreen[22], 1);
}

void __fastcall PartSelectionScreen_RefreshBodyShopLinks(PartSelectionScreen* screen, void* EDX_Unused)
{
    PartLink_Resolve((DWORD*)gTheRideInfo); // the installed car, not the preview

    bool Changed = false;
    for (int i = 0; i < CARSLOTID_NUM; i++)
    {
        if (PartLink_IsSlotHidden(i) != PartLinkStripHidden[i] || PartLinkSwapTarget[i] != PartLinkStripSwapTarget[i])
        {
            Changed = true;
            break;
        }
    }
    if (!Changed) return;

    PartSelectionScreen_SetupBodyShop(screen, EDX_Unused);
    PartSelectionScreen_RefreshHeader(screen, EDX_Unused);
    ThumbnailScroller_SetVisibility(&screen->Categories, 1);
}

int __cdecl GetMenuIDForVinylGroup(unsigned int group)
{
    int result = 0; // eax
    int NumVinylGroups = VinylGroups.size();

    if (group > NumVinylGroups) return 0;

    for (int i = 0; i < NumVinylGroups; i++)
    {
        if (VinylGroups[i].Index == group)
        {
            result = i;
            break;
        }
    }

    return result;
}

// The texture a vinyl part uses on a car: <car model>_<TEXTURE attribute>
DWORD GetVinylLayerHash(CarPart* part, int CarTypeID)
{
    CarPartAttribute* Attribute = (CarPartAttribute*)CarPart_GetNextAppliedAttribute((DWORD*)part, CT_bStringHash("TEXTURE"), 0);
    if (!Attribute) return 0;

    char VinylName[128];
    snprintf(VinylName, sizeof(VinylName), "%s_%s", ((CarTypeInfo*)GetCarTypeInfo(CarTypeID))->BaseModelName, *(char const**)_CarPartStringTable + 4 * Attribute->uParam);
    return bStringHash(VinylName);
}

// False while the car's VINYLS.BIN exists but its texture list isn't loaded, so there is nothing to check the vinyls against
bool CanCheckVinylTextures(int CarTypeID)
{
    char VinylsFile[72];
    snprintf(VinylsFile, sizeof(VinylsFile), "CARS\\%s\\VINYLS.BIN", GetCarTypeName(CarTypeID));
    if (!bFileExists(VinylsFile)) return true;

    DWORD* StreamingPack = eStreamPackLoader_GetLoadedStreamingPack((DWORD*)StreamingTexturePackLoader, VinylsFile);
    return StreamingPack
        && !((BYTE*)StreamingPack)[0x8A] // GetStreamingEntry skips the pack if this is set
        && StreamingPack[0xA0 / 4]; // Its texture hash table
}

bool DoesVinylTextureExist(CarPart* part, int CarTypeID)
{
    DWORD VinylLayerHash = GetVinylLayerHash(part, CarTypeID);
    if (!VinylLayerHash) return false;

    return eStreamPackLoader_GetStreamingEntry((DWORD*)StreamingTexturePackLoader, VinylLayerHash)
        || GetTextureInfo(VinylLayerHash, 0, 0);
}

// 0x545920, which can also skip the vinyls that have no texture for the car (HideVinylsWithoutTexture)
void PartSelectionScreen_AddVinylCategory(PartSelectionScreen* screen, int index, unsigned int TextureHash, unsigned int LanguageHash)
{
    CategoryNode* category = CategoryNode_New(index, LanguageHash, false);
    if (!category) return;
    category->field_23 = false;

    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    int CarPartID = GetCarPartFromSlot(CARSLOTID_VINYL_LAYER0);
    bool CheckTextures = HideVinylsWithoutTexture && CanCheckVinylTextures(CarTypeID);

    for (DWORD* p = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, CARSLOTID_VINYL_LAYER0, 0, -1);
        p;
        p = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, p, CarTypeID, CARSLOTID_VINYL_LAYER0, 0, -1))
    {
        CarPart* part = (CarPart*)p;
        int Group = part->GroupNumber_UpgradeLevel & 0x1F;

        if (part->PartID != CarPartID || Group != index) continue;
        if (!UnlockSystem_IsCarPartUnlocked(CarCustomizeManager_GetPartUnlockFilter(), CARSLOTID_VINYL_LAYER0, p, *(int*)0x8389B0)) continue;
        if (Group == 22 && part->PartNameHash == CT_bStringHash("AD_BESTBUY") && GetBuildRegion()) continue;
        if (CheckTextures && !DoesVinylTextureExist(part, CarTypeID)) continue;

        SelectablePart_AddTail(&category->PartsList, part);
    }

    category->Locked = category->PartsList.IsEmpty();

    ThumbnailScroller_AddNodeWithIcon(&screen->Categories, category, TextureHash);
    ++screen->NumCategories;
}

void __fastcall PartSelectionScreen_SetupVinyls(PartSelectionScreen* screen, void* EDX_Unused)
{
    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    char const* PartSelectionScreenPackage = screen->PackageName;

    PartSelectionScreen_ResetCategories(&screen->Categories);

    // Add categories
    bool HasNoCustomVinyls = CarConfigs[CarTypeID].Paint.VinylsCustom == 0;

    int VinylGroupsCount = VinylGroups.size();
    DWORD VinylBrandIconHash = -1;
    DWORD VinylBrandNameHash = -1;

    for (int i = 0; i < VinylGroupsCount; i++)
    {
        if (i == 0)
        {
            if (HasNoCustomVinyls) continue;

            VinylBrandIconHash = CarConfigs[CarTypeID].Icons.PaintVinylsCustom;
            VinylBrandNameHash = CarConfigs[CarTypeID].Names.PaintVinylsCustom;

            if (VinylBrandIconHash == -1) VinylBrandIconHash = VinylGroups[i].TextureHash;
            if (VinylBrandNameHash == -1) VinylBrandNameHash = VinylGroups[i].StringHash;
        }
        else
        {
            VinylBrandIconHash = VinylGroups[i].TextureHash;
            VinylBrandNameHash = VinylGroups[i].StringHash;
        }

        PartSelectionScreen_AddVinylCategory(screen, VinylGroups[i].Index, VinylBrandIconHash, VinylBrandNameHash);
    }

    unsigned int LastButton = FEngGetLastButton(PartSelectionScreenPackage);

    if (LastButton == -1)
    {
        DWORD* InstalledVinyl = CarCustomizeManager_GetInstalledVinyl((DWORD*)gCarCustomizeManager, *(int*)_CurrCarSlotID);
        if (!InstalledVinyl) InstalledVinyl = CarCustomizeManager_GetVinylInSetup((DWORD*)gCarCustomizeManager, *(int*)_CurrCarSlotID);

        if (InstalledVinyl)
        {
			LastButton = ((CarPart*)InstalledVinyl)->GroupNumber_UpgradeLevel & 0x1F;
            FEngSetLastButton(PartSelectionScreenPackage, LastButton);
        }
    }
    
    ThumbnailScroller_SnapToItem(&screen->Categories, LastButton);

    screen->InVinylMenu = 1;
    screen->field_1D1 = 1;
    screen->uiHelpHash = CT_bStringHash("HELP_VINYL_CATEGORY_SELECT");
}

bool DoesPaintPartMatchFilter(DWORD* TheCarPart, DWORD AttributeHash, int DefaultValue, int PartAttribFilter, int CarSlotID)
{
    switch (CarSlotID)
    {
    case 164: // HUD_BACKING_COLOUR
    case 165: // HUD_NEEDLE_COLOUR
    case 166: // HUD_CHARACTER_COLOUR
        return 1;
    default:
        return CarPart_GetAppliedAttributeUParam(TheCarPart, AttributeHash, DefaultValue) == PartAttribFilter;
    }
    
    return 1;
}

int GetPartsList(int CarSlotID, bTList<SelectablePart>* PartsList, unsigned int PartAttribFilter, unsigned int Unk)
{
    int PartsCount = 0; // eax MAPDST

    int SomethingUnk = *(int*)0x8389B0;
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
    int CarPartID = GetCarPartFromSlot(CarSlotID);

    int BogusCarSlotID = CarSlotID;
    bool FirstCandidate = true;

    if (PartLink_EnabledForRide((DWORD*)gTheRideInfo)) PartLink_Resolve((DWORD*)gTheRideInfo);

    DWORD* TheCarPart = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, CarSlotID, 0, -1);

    switch (CarSlotID)
    {
    case CARSLOTID_BASE:
    case CARSLOTID_FRONT_BUMPER:
    case CARSLOTID_REAR_BUMPER:
    case CARSLOTID_WIDE_BODY:
    case CARSLOTID_ROOF:
    case CARSLOTID_TOP:
    case CARSLOTID_HOOD:
    case CARSLOTID_TRUNK:
    case CARSLOTID_SKIRT:
    case CARSLOTID_SPOILER:
    case CARSLOTID_ENGINE:
    case CARSLOTID_HEADLIGHT:
    case CARSLOTID_BRAKELIGHT:
    case CARSLOTID_EXHAUST:
    case CARSLOTID_FENDER:
    case CARSLOTID_QUARTER:
    case CARSLOTID_FRONT_BRAKE:
    case CARSLOTID_REAR_BRAKE:
    case CARSLOTID_WING_MIRROR:
    case CARSLOTID_DAMAGE_FRONT:
    case CARSLOTID_DAMAGE_REAR:
    case CARSLOTID_DAMAGE_LEFT:
    case CARSLOTID_DAMAGE_RIGHT:
    case CARSLOTID_DAMAGE_TOP:
    case CARSLOTID_DOOR_PANEL_LEFT:
    case CARSLOTID_DOOR_PANEL_RIGHT:
    case CARSLOTID_DOOR_SILL_LEFT:
    case CARSLOTID_DOOR_SILL_RIGHT:
    case CARSLOTID_HOOD_UNDER:
    case CARSLOTID_TRUNK_UNDER:
    case CARSLOTID_UL_TIRE_TEXTURE:
        while (TheCarPart)
        {
            unsigned int IsCF = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("CARBONFIBRE"), 0) != 0 ? 666 : 0;
            if (((CarPart*)TheCarPart)->PartID == CarPartID && PartAttribFilter == IsCF)
            {
                if (IsCarPartOffered(CarCustomizeManager_GetPartUnlockFilter(), CarSlotID, TheCarPart, SomethingUnk, FirstCandidate)
                    && (CarSlotID != CARSLOTID_HOOD || (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) != 5)
                    && !PartLink_IsHiddenFromMenu(TheCarPart) && !PartLink_IsSlotHidden(CarSlotID)
                    && PartLink_IsPartFiltered(TheCarPart, CarTypeID, CarSlotID))
                {
                    if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
                }
            }

            TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
        }
        break;
    case CARSLOTID_FRONT_WHEEL:
    case CARSLOTID_REAR_WHEEL:
        while (TheCarPart)
        {
            if (((CarPart*)TheCarPart)->PartID == CarPartID && IsRimAvailable(CarTypeID, TheCarPart, PartAttribFilter))
            {
                if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
            }

            TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
        }
        break;
    case CARSLOTID_DECAL_HOOD:
    case CARSLOTID_DECAL_FRONT_WINDOW:
    case CARSLOTID_DECAL_REAR_WINDOW:
    case CARSLOTID_DECAL_LEFT_DOOR:
    case CARSLOTID_DECAL_RIGHT_DOOR:
    case CARSLOTID_DECAL_LEFT_QUARTER:
    case CARSLOTID_DECAL_RIGHT_QUARTER:
        while (TheCarPart)
        {
            if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;

            TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
        }
        break;
    case CARSLOTID_BASE_PAINT:
    case CARSLOTID_PAINT_ENGINE:
    case CARSLOTID_PAINT_SPOILER:
    case CARSLOTID_PAINT_BRAKE:
    case CARSLOTID_PAINT_EXHAUST:
    case CARSLOTID_PAINT_AUDIO:
    case CARSLOTID_PAINT_RIM:
    case CARSLOTID_PAINT_SPINNER:
    case CARSLOTID_PAINT_ROOF:
    case CARSLOTID_PAINT_MIRROR:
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
    case CARSLOTID_HUD_BACKING_COLOUR:
    case CARSLOTID_HUD_NEEDLE_COLOUR:
    case CARSLOTID_HUD_CHARACTER_COLOUR:
        if (UnifyPaints && 
            (CarSlotID != CARSLOTID_HUD_BACKING_COLOUR 
            && CarSlotID != CARSLOTID_HUD_NEEDLE_COLOUR 
            && CarSlotID != CARSLOTID_HUD_CHARACTER_COLOUR)) // todo: unify hud paint later
        {
            for (int s = 0; s < 5; s++)
            {
                BogusCarSlotID = PaintCarSlotIDsToLookFor[s];

                TheCarPart = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, BogusCarSlotID, 0, -1);
                while (TheCarPart)
                {
                    if (((CarPart*)TheCarPart)->PartID == GetCarPartFromSlot(BogusCarSlotID)
                        && DoesPaintPartMatchFilter(TheCarPart, CT_bStringHash("BRAND_NAME"), 0, PartAttribFilter, CarSlotID))
                    {
                        if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
                    }

                    TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, BogusCarSlotID, 0, -1);
                }
            }
        }
        else
        {
            while (TheCarPart)
            {
                if (((CarPart*)TheCarPart)->PartID == CarPartID
                    && DoesPaintPartMatchFilter(TheCarPart, CT_bStringHash("BRAND_NAME"), 0, PartAttribFilter, CarSlotID))
                {
                    if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
                }

                TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
            }
        }
        break;
        
    case CARSLOTID_VINYL_LAYER0:
    case CARSLOTID_VINYL_LAYER1:
    case CARSLOTID_VINYL_LAYER2:
    case CARSLOTID_VINYL_LAYER3:
        while (TheCarPart)
        {
            if (((CarPart*)TheCarPart)->PartID == CarPartID && (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) == PartAttribFilter)
            {
                if (IsCarPartOffered(CarCustomizeManager_GetPartUnlockFilter(), CarSlotID, TheCarPart, SomethingUnk, FirstCandidate)
                    && ((((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel & 0x1F) != 22))
                {
                    if (SelectablePart_AddTail(PartsList, (CarPart*)TheCarPart)) ++PartsCount;
                }
            }

            TheCarPart = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, TheCarPart, CarTypeID, CarSlotID, 0, -1);
        }
        break;
    default:
        return PartsCount;
    }
    return PartsCount;
}

void __fastcall PartSelectionScreen_BuildPartsList(PartSelectionScreen* screen, void* EDX_Unused, int slot)
{
    ThumbnailScroller* scroller = &screen->Parts;
    PartSelectionScreen_ResetCategories(scroller);
    screen->NumParts = 0;

    CategoryNode* category = (CategoryNode*)screen->Categories.CurrentNode;
    bTList<SelectablePart>& PartsList = category->PartsList;
    if (PartsList.IsEmpty()) return;

    for (SelectablePart* selPart = PartsList.GetHead();
        selPart != (SelectablePart*)PartsList.EndOfList();
        selPart = selPart->GetNext())
    {
        CarPart* part = selPart->ThePart;
        FEObject* obj = ThumbnailScroller_AddNode(scroller, PartNode_New(part), 1, -1);
        if (obj)
        {
            obj->Handle = part
                ? CarPart_GetAppliedAttributeUParam((DWORD*)part, CT_bStringHash("TEXTUREHASH"), CT_bStringHash("GENERIC_ICON_PARTS")) // Icon via attribute
                : CT_bStringHash("GENERIC_ICON_PARTS");
            obj->Flags |= 0x400000u;
        }
        ++screen->NumParts;
    }

    // Snap to the installed part if the category asks for it, else to the first part
    DWORD* InstalledPart = nullptr;
    if (screen->InVinylMenu)
    {
        InstalledPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, *(int*)_CurrCarSlotID);
        if (!InstalledPart) InstalledPart = CarCustomizeManager_GetVinylInSetup((DWORD*)gCarCustomizeManager, *(int*)_CurrCarSlotID);
    }
    else
    {
        InstalledPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, slot);
    }

    if (category->SnapToInstalledPart
        && InstalledPart
        && (!screen->InCarbonFibreMenu || CarPart_GetAppliedAttributeUParam(InstalledPart, CT_bStringHash("CARBONFIBRE"), 0)) // CARBONFIBRE
        && (!screen->InVinylMenu || (((CarPart*)InstalledPart)->GroupNumber_UpgradeLevel & 0x1F) == (BYTE)slot))
    {
        ThumbnailScroller_SnapToItem(scroller, (unsigned int)InstalledPart);
    }
    else
    {
        ThumbnailScroller_SnapToNode(scroller, scroller->GetHead());
    }

    scroller->field_2F = 1;
    ThumbnailScroller_SetVisibility(scroller, 1);
}

// 0x566B7A
void __declspec(naked) PartSelectionScreen_NotificationMessage_WidebodyWarningCodeCave()
{
    _asm
    {
        push eax
        push edi
        push ebx
        call IsCustomWidebody
        test al, al
        jnz loc_566C10

        loc_566B8D :
            add esp, 8
            pop eax
            push 0x566B8D
            retn

        loc_566C10 :
            add esp, 8
            pop eax
            push 0x566C10
            retn
    }
}
/*
void __declspec(naked) PartSelectionScreen_NotificationMessage_WidebodyWarningCodeCave()
{
    _asm
    {
        cmp edi, 1
        je loc_566B8D
        cmp edi, 2
        jz loc_566B8D
        cmp edi, 11
        jz loc_566B8D
        cmp edi, 23
        jz loc_566B8D
        cmp edi, 24
        jnz loc_566C10

        loc_566B8D:
            push 0x566C10 // 0x566B8D
            retn

        loc_566C10:
            push 0x566C10
            retn
    }
}*/

char const* __fastcall PartSelectionScreen_GetPartName(PartSelectionScreen* screen, void* EDX_Unused, DWORD* TheCarPart)
{
    unsigned int AppliedAttributeUParam; // eax
    char const* result; // eax

    if (!TheCarPart)
        return ""; // NONE
    if (!CarPart_HasAppliedAttribute(TheCarPart, CT_bStringHash("LANGUAGEHASH"))) // LANGUAGEHASH
        return CarPart_GetName(TheCarPart); // Debug Name
    AppliedAttributeUParam = CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("LANGUAGEHASH"), 0); // Name from LANGUAGEHASH
    result = SearchForString(AppliedAttributeUParam);
    if (!result)
        return SearchForString(CT_bStringHash("DEFAULT_STRING_ERROR"));
    return result;
}

bool PartSelectionScreen_CanPaintThisPart(DWORD* TheCarPart)
{
    int UpgradeLevel = (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel >> 5);
    int CarSlotID = ((CarPart*)TheCarPart)->PartID;
    bool Paint = 0;

    switch (CarSlotID)
    {
        case CARSLOTID_ENGINE:
        case CARSLOTID_TRUNK_AUDIO:
            Paint = (UpgradeLevel > 2) || (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("UNPAINTABLE"), 1) == 0);
            break;
        case CARSLOTID_SPOILER:
        case CARSLOTID_ROOF:
        case CARSLOTID_WING_MIRROR:
            Paint = (UpgradeLevel > 0) 
                && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("UNPAINTABLE"), 0) == 0) 
                && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("CARBONFIBRE"), 0) == 0);
            break;
        case CARSLOTID_FRONT_WHEEL:
        case CARSLOTID_REAR_WHEEL:
        case CARSLOTID_FRONT_BRAKE:
        case CARSLOTID_REAR_BRAKE:
        case CARSLOTID_EXHAUST:
            Paint = (UpgradeLevel > 0)
                && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("UNPAINTABLE"), 0) == 0);
            break;
        case CARSLOTID_FRONT_BUMPER:
        case CARSLOTID_REAR_BUMPER:
        case CARSLOTID_SKIRT:
        case CARSLOTID_WIDE_BODY:
            Paint = (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("UNPAINTABLE"), 0) == 0)
                && (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("CARBONFIBRE"), 0) == 0);
            break;
    }

    return Paint;
}

bool PartSelectionScreen_CanNeonThisPart(DWORD* TheCarPart)
{
    int UpgradeLevel = (((CarPart*)TheCarPart)->GroupNumber_UpgradeLevel >> 5);
    int CarSlotID = ((CarPart*)TheCarPart)->PartID;
    bool Neon = 0;

    switch (CarSlotID)
    {
    case CARSLOTID_ENGINE:
    case CARSLOTID_TRUNK_AUDIO:
        Neon = (UpgradeLevel > 2) || (CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("NEON"), 1) != 0);
        break;
    case CARSLOTID_FRONT_BUMPER:
    case CARSLOTID_REAR_BUMPER:
    case CARSLOTID_SKIRT:
    case CARSLOTID_WIDE_BODY:
        Neon = 1;
        break;
    }

    return Neon;
}

void __fastcall PartSelectionScreen_RefreshHeader(PartSelectionScreen* screen, void* EDX_Unused)
{
    PartSelectionScreen_RefreshHeader_Game(screen);

    // Read Part Options for the car
    //DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    //int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    //FEngSetLanguageHash(screen->PackageName, CT_bStringHash("HEADER_TEXT"), CarConfigs[CarTypeID].Category.BodyShop);

    RefreshDetailsPane(screen->PackageName, &screen->Parts);
}

void __fastcall PartSelectionScreen_StartBrowsingParts(PartSelectionScreen* screen, void* EDX_Unused)
{
    PartSelectionScreen_StartBrowsingParts_Game(screen);

    SetDetailsPaneVisibility(screen->PackageName, 1);

    PartSelectionScreen_DoSpecialScroll(screen, EDX_Unused, screen->Categories.CurrentNode, 1);
}

void __fastcall PartSelectionScreen_StopBrowsingParts(PartSelectionScreen* screen, void* EDX_Unused, bool ass)
{
    PartSelectionScreen_StopBrowsingParts_Game(screen, ass);

    SetDetailsPaneVisibility(screen->PackageName, 0);

    PartSelectionScreen_DoSpecialScroll(screen, EDX_Unused, screen->Categories.CurrentNode, 0);

    if (dword_838990 == 0) PartSelectionScreen_RefreshBodyShopLinks(screen, EDX_Unused);
}

// Adds a carbon conversion category (doors, trunk, kit) showing either the convert or the revert option
void PartSelectionScreen_AddCarbonConversion(PartSelectionScreen* screen, unsigned int CarSlotID, int Unlockable,
    unsigned int ConvertIcon, unsigned int ConvertName, unsigned int RevertIcon, unsigned int RevertName)
{
    bool locked = UnlockSystem_IsUnlockableUnlocked(CarCustomizeManager_GetPartUnlockFilter(), Unlockable, 3, *(DWORD*)0x8389B0) == 0;
    bool IsNone = *(DWORD*)RideInfo_GetPart((RideInfo*)gTheRideInfo, CarSlotID) == CT_bStringHash("CARBON FIBRE NONE");

    CategoryNode* node = CategoryNode_New(CarSlotID, IsNone ? ConvertName : RevertName, locked);
    ThumbnailScroller_AddNodeWithIcon(&screen->Categories, node, IsNone ? ConvertIcon : RevertIcon);
}

void __fastcall PartSelectionScreen_SetupCarbonParts(PartSelectionScreen* screen, void* EDX_Unused, unsigned int slot)
{
    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    PartSelectionScreen_ResetCategories(&screen->Categories);
    screen->NumCategories = 0;
    PartSelectionScreen_AddCategoryChecked(
        screen, 
        CARSLOTID_HOOD, 
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberHood,
        CarConfigs[CarTypeID].Names.BodyShopCarbonFiberHood,
        1);// VISUAL_PART_CARBON_FIBRE_HOODS

    PartSelectionScreen_AddCategoryChecked(
        screen, 
        CARSLOTID_SPOILER,
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberSpoiler,
        CarConfigs[CarTypeID].Names.BodyShopCarbonFiberSpoiler,
        1);// VISUAL_PART_CARBON_FIBRE_SPOILERS

    PartSelectionScreen_AddCategoryChecked(
        screen, 
        CARSLOTID_ROOF,
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberRoofScoop,
        CarConfigs[CarTypeID].Names.BodyShopCarbonFiberRoofScoop,
        1);// VISUAL_PART_CARBON_FIBRE_ROOF_SCOOP

    PartSelectionScreen_AddCategoryChecked(
        screen, 
        CARSLOTID_WING_MIRROR,
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberMirrors,
        CarConfigs[CarTypeID].Names.BodyShopCarbonFiberMirrors,
        1);// VISUAL_PART_CARBON_FIBRE_MIRRORS

    if (CFDoorsFix)
    {
        PartSelectionScreen_AddCarbonConversion(screen, CARSLOTID_DOOR_CARBON, 85,
            CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberDoor, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberDoor, // VISUAL_PART_CARBON_FIBRE_DOORS
            CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberRevertDoor, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberRevertDoor); // VISUAL_PART_REVERT_CARBON_FIBRE_DOORS
        ++screen->NumCategories;
    }

    PartSelectionScreen_AddCarbonConversion(screen, CARSLOTID_TRUNK_CARBON, 86,
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberTrunk, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberTrunk, // VISUAL_PART_CARBON_FIBRE_TRUNK
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberRevertTrunk, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberRevertTrunk); // VISUAL_PART_REVERT_CARBON_FIBRE_TRUNK
    ++screen->NumCategories;

    PartSelectionScreen_AddCarbonConversion(screen, CARSLOTID_KIT_CARBON, 85,
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberWidebody, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberWidebody, // VISUAL_PART_CARBON_FIBRE_KITS
        CarConfigs[CarTypeID].Icons.BodyShopCarbonFiberRevertWidebody, CarConfigs[CarTypeID].Names.BodyShopCarbonFiberRevertWidebody); // VISUAL_PART_REVERT_CARBON_FIBRE_KITS
    ++screen->NumCategories;

    ThumbnailNode* Node = ThumbnailScroller_FindNode(&screen->Categories, slot);
    if (!Node) Node = screen->Categories.GetHead();

    ThumbnailScroller_SnapToNode(&screen->Categories, Node);
    screen->Categories.NodeList.TraversebList(nullptr);
    screen->Categories.field_2F = 1;
    ThumbnailScroller_SetVisibility(&screen->Categories, 1);
    screen->field_1D1 = 1;
    PartSelectionScreen_RefreshHeader(screen, EDX_Unused);
}

#define byte_8381E1 *(BYTE*)0x8381E1
#define dword_7FA1A8 *(int*)0x7FA1A8
#define dword_8763EC *(float*)0x8763EC
#define dword_83A9D8 *(DWORD*)0x83A9D8
#define dword_83898C *(DWORD*)0x83898C
#define dword_838970 *(DWORD*)0x838970
#define dword_838990 *(DWORD*)0x838990
#define dword_8389A0 *(DWORD*)0x8389A0

bool __fastcall PartSelectionScreen_HandleCarbonDoors(PartSelectionScreen* screen, void* EDX_Unused, DWORD message)
{
    if (!screen->InCarbonFibreMenu) return false;

    ThumbnailNode* category = screen->Categories.CurrentNode;
    if (!category || category->Item != CARSLOTID_DOOR_CARBON) return false;

    const char* Pkg = screen->PackageName;

    // PAD_ACCEPT / mouse accept
    if (message == CT_bStringHash("PAD_ACCEPT") || message == CT_bStringHash("BUTTON_PRESSED"))
    {
        if (screen->Categories.NodeList.IsEmpty()) return false;
        if (category->Locked) return false;

        DWORD* DoorCarbonPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, CARSLOTID_DOOR_CARBON);
        DWORD DialogText;
        if (*DoorCarbonPart == CT_bStringHash("CARBON FIBRE NONE"))
        {
            bool MustBuy = *(int*)_FEDatabase == 1
                && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, CARSLOTID_DOOR_CARBON, DoorCarbonPart);
            DialogText = MustBuy ? CT_bStringHash("CONFIRM_PURCHASE_CONVERT_DOORS_TO_CARBON")
                : CT_bStringHash("CONFIRM_CONVERT_DOORS_TO_CARBON");
        }
        else DialogText = CT_bStringHash("CONFIRM_REVERT_DOORS_FROM_CARBON");

        PartSelectionScreen_SetControlMask();
        DialogInterface_ShowTwoButtons(Pkg, "",
            0xF770,      // YES
            0x61C,       // NO
            0x51123592,  // YES
            0xB4623F67,  // NO
            0xB4623F67,  // cancel
            1, DialogText);
        dword_838970 = 0xB4623F67;
        screen->Categories.field_2F = 0;
        ThumbnailScroller_SetVisibility(&screen->Categories, 0);
        FEngSetScript_Pkg(Pkg, CT_bStringHash("_EVENT_HANDLER_"), "DIM", 1);
        MakeFrontendSound(8, screen->SoundOwner);
        return true;
    }

    // YES
    if (message == 0x51123592)
    {
        PartSelectionScreen_UnsetControlMask();

        DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
        int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);
        int PartID = GetCarPartFromSlot(CARSLOTID_DOOR_CARBON);

        // The game builds a bList and takes its head/tail; first/last match is the same thing without allocating
        DWORD* FirstPart = nullptr;
        DWORD* LastPart = nullptr;
        for (DWORD* p = CarPartDatabase_NewGetFirstCarPart((DWORD*)_CarPartDB, CarTypeID, CARSLOTID_DOOR_CARBON, 0, -1);
            p; p = CarPartDatabase_NewGetNextCarPart((DWORD*)_CarPartDB, p, CarTypeID, CARSLOTID_DOOR_CARBON, 0, -1))
        {
            if (((CarPart*)p)->PartID == PartID
                && CarCustomizeManager_IsPartAvailable((DWORD*)gCarCustomizeManager, CARSLOTID_DOOR_CARBON, p))
            {
                if (!FirstPart) FirstPart = p;
                LastPart = p;
            }
        }
        if (!FirstPart) return false;  // no door carbon parts for this car: let the game handle it

        bool IsNone = *RideInfo_GetPart((RideInfo*)gTheRideInfo, CARSLOTID_DOOR_CARBON) == CT_bStringHash("CARBON FIBRE NONE");
        DWORD* NewPart = FirstPart;
        if (IsNone ? (*NewPart == CT_bStringHash("CARBON FIBRE NONE")) : (*NewPart != CT_bStringHash("CARBON FIBRE NONE")))
            NewPart = LastPart;

        if (*(int*)_FEDatabase == 1
            && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, CARSLOTID_DOOR_CARBON, NewPart))
            PlayerCareerState_BuyCarPart((DWORD*)ThePlayerCareer, CARSLOTID_DOOR_CARBON, NewPart);

        CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, CARSLOTID_DOOR_CARBON, NewPart);
        PartSelectionScreen_SetupCarbonParts(screen, EDX_Unused, CARSLOTID_DOOR_CARBON);
        CarCustomizeManager_PlaySound((DWORD*)gCarCustomizeManager, NewPart);
        screen->Categories.field_2F = 1;
        ThumbnailScroller_SetVisibility(&screen->Categories, 1);
        FEngSetScript_Pkg(Pkg, CT_bStringHash("_EVENT_HANDLER_"), "MENUFADE", 1);
        return true;
    }

    return false;
}

void __fastcall PartSelectionScreen_NotificationMessage(PartSelectionScreen* screen, void* EDX_Unused, DWORD message, DWORD* fe_obj, DWORD param1, DWORD param2)
{
    ThumbnailNode* category = screen->Categories.CurrentNode;
    int CarSlotID = category ? (int)category->Item : -1;

    if (PartSelectionScreen_HandleCarbonDoors(screen, EDX_Unused, message))
        return;

    if ((message == CT_bStringHash("BUTTON_PRESSED") || message == CT_bStringHash("PAD_ACCEPT")) && 
        (dword_838990 == 0 && CarSlotID == CARSLOTID_FRONT_WHEEL))
    {
        if (SeparateRims)
        {
            DialogInterface_ShowThreeButtons(screen->PackageName, "GenericDialog_ThreeButton.fng",
                CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"),
                CT_bStringHash("CUSTOMIZE_REAR_WHEEL"),
                CT_bStringHash("CUSTOMIZE_ALL_WHEELS"),
                CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"),
                CT_bStringHash("CUSTOMIZE_REAR_WHEEL"),
                CT_bStringHash("CUSTOMIZE_ALL_WHEELS"),
                0xB4EDEB6D,
                1,
                2,
                CT_bStringHash("CUSTOMIZE_CHOOSE_FRONT_REAR_WHEEL"));
            return;
        }
        else goto CustomizeAllWheels;
        
    }
    else if (message == CT_bStringHash("CUSTOMIZE_FRONT_WHEEL"))
    {
        RimsToCustomize = 1;
        PartSelectionScreen_StartBrowsingWheels(screen);
        MakeFrontendSound(8, screen->SoundOwner);
    }
    else if (message == CT_bStringHash("CUSTOMIZE_REAR_WHEEL"))
    {
        RimsToCustomize = -1;
        PartSelectionScreen_StartBrowsingWheels(screen);
        MakeFrontendSound(8, screen->SoundOwner);
    }
    else if (message == CT_bStringHash("CUSTOMIZE_ALL_WHEELS"))
    {
    CustomizeAllWheels:
        RimsToCustomize = 0;
        PartSelectionScreen_StartBrowsingWheels(screen);
        MakeFrontendSound(8, screen->SoundOwner);
    }
    else if (message == CT_bStringHash("PAD_BUTTON1"))
    {
        if (CarSlotID == CARSLOTID_HEADLIGHT || CarSlotID == CARSLOTID_BRAKELIGHT)
        {
            *(bool*)_RenderFECarFlares = !*(bool*)_RenderFECarFlares;
        }
        
        goto Game;
    }
    else
    {
        Game:
        PartSelectionScreen_NotificationMessage_Game(screen, message, fe_obj, param1, param2);
    }
    /*
    if ((message != 0x51123592) && (message != CT_bStringHash("PAD_ACCEPT")) && (message != CT_bStringHash("BUTTON_PRESSED")))
    {
		PartSelectionScreen_NotificationMessage_Game(PartSelectionScreen, message, fe_obj, param1, param2);
        return;
	}

    // Sound
    if (*((BYTE*)v7 + 34) && (message == CT_bStringHash("BUTTON_PRESSED") || message == CT_bStringHash("PAD_ACCEPT"))) {
        if (byte_8381E1 != -1)
            EAXSound_PlayUISoundFX(*(DWORD**)_g_pEAXSound, byte_8381E1);
        return;
    }

    switch (message) {
    case CT_bStringHash("FEMSG_MOUSE_CHANGED"): {
        sub_538130(PartSelectionScreen + 69);

        switch (PartSelectionScreen[84]) {
        case -10:
            for (int i = 0; i < dword_7FA1A8; ++i)
                PartSelectionScreen_ScrollHorizontal(PartSelectionScreen, 1);
            break;
        case -1:
        case 1:
            PartSelectionScreen_ScrollHorizontal(PartSelectionScreen, PartSelectionScreen[84]);
            break;
        case 10:
            for (int j = 0; j < dword_7FA1A8; ++j)
                PartSelectionScreen_ScrollHorizontal(PartSelectionScreen, -1);
            break;
        default:
            break;
        }

        sub_538130(PartSelectionScreen + 91);

        float verticalInput = dword_8763EC;
        int verticalDir = 0;
        if (verticalInput > 0)
            verticalDir = -1;
        else if (verticalInput < 0)
            verticalDir = 1;

        switch (verticalDir) {
        case -10:
            for (int k = 0; k < dword_7FA1A8; ++k)
                PartSelectionScreen_ScrollVertical(PartSelectionScreen, 1);
            break;
        case -1:
        case 1:
            PartSelectionScreen_ScrollVertical(PartSelectionScreen, verticalDir);
            break;
        case 10:
            for (int m = 0; m < dword_7FA1A8; ++m)
                PartSelectionScreen_ScrollVertical(PartSelectionScreen, -1);
            break;
        default:
            break;
        }

        if (sub_52D090(*((float*)PartSelectionScreen + 120))) { // Mouse on OK button?
            FEngSendMessageToPackage(CT_bStringHash("BUTTON_PRESSED"), (const char*)PartSelectionScreen[1]);
        }
        break;
    }
                   // PAD_DOWN
    case CT_bStringHash("PAD_DOWN"):
        PartSelectionScreen_ScrollVertical(PartSelectionScreen, 1);
        break;

        // PAD_LEFT
    case CT_bStringHash("PAD_LEFT"):
        PartSelectionScreen_ScrollHorizontal(PartSelectionScreen, -1);
        break;

        // PAD_RIGHT
    case CT_bStringHash("PAD_RIGHT"):
        PartSelectionScreen_ScrollHorizontal(PartSelectionScreen, 1);
        break;

        // EXIT_COMPLETE
    case 0xD05FC3A3:
        *((BYTE*)PartSelectionScreen + 476) = 1;
        dword_83A9D8 = FEngMapJoyParamToJoyport(param1);
        ExitToRoamHelper((char const*)PartSelectionScreen[1]);
        break;

        // PAD_ACCEPT
    case CT_bStringHash("PAD_ACCEPT"):
    case CT_bStringHash("BUTTON_PRESSED"):
    {
        if ((DWORD*)PartSelectionScreen[20] == PartSelectionScreen + 20 || *((BYTE*)v7 + 34))
            return;

        if (!*((BYTE*)PartSelectionScreen + 468) && v7[3] == 29) // FRONT_WHEEL
        { 
            PartSelectionScreen_StartBrowsingWheels(PartSelectionScreen);
            MakeFrontendSound(8, PartSelectionScreen[12]);
            return;
        }

        if (*((BYTE*)PartSelectionScreen + 469))
        {
            switch (v7[3])
            {
            case 96:
            { // TRUNK_CARBON
                DWORD* TrunkCarbonPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 96);
                DWORD dialogText = (*((DWORD*)TrunkCarbonPart) == CT_bStringHash("CARBON FIBRE NONE"))
                    ? (*(int*)_FEDatabase == 1 && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, 96, TrunkCarbonPart) ? CT_bStringHash("CONFIRM_PURCHASE_CONVERT_TRUNK_TO_CARBON") : CT_bStringHash("CONFIRM_CONVERT_TRUNK_TO_CARBON")) // CONFIRM_PURCHASE_CONVERT_TRUNK_TO_CARBON // CONFIRM_CONVERT_TRUNK_TO_CARBON
                    : CT_bStringHash("CONFIRM_REVERT_TRUNK_FROM_CARBON");

                PartSelectionScreen_SetControlMask();
                DialogInterface_ShowTwoButtons(
                    (char const*)PartSelectionScreen[1],
                    "",
                    0xF770, // YES
                    0x61C, // NO
                    0x51123592, // btn1
                    0xB4623F67, // btn2
                    0xB4623F67, // default btn
                    1,
                    dialogText
                );
                dword_838970 = 0xB4623F67;
                *((BYTE*)PartSelectionScreen + 123) = 0;
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 44), 0);
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "DIM", 1);
                MakeFrontendSound(8, PartSelectionScreen[12]);
                return;
            }

            case 95:
            { // DOOR_CARBON
                DWORD* DoorCarbonPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 95);
                DWORD dialogText = (*((DWORD*)DoorCarbonPart) == CT_bStringHash("CARBON FIBRE NONE"))
                    ? (*(int*)_FEDatabase == 1 && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, 95, DoorCarbonPart) ? CT_bStringHash("CONFIRM_PURCHASE_CONVERT_TRUNK_TO_CARBON") : CT_bStringHash("CONFIRM_CONVERT_TRUNK_TO_CARBON")) // CONFIRM_PURCHASE_CONVERT_TRUNK_TO_CARBON // CONFIRM_CONVERT_TRUNK_TO_CARBON
                    : CT_bStringHash("CONFIRM_REVERT_TRUNK_FROM_CARBON");

                PartSelectionScreen_SetControlMask();
                DialogInterface_ShowTwoButtons(
                    (char const*)PartSelectionScreen[1],
                    "",
                    0xF770, // YES
                    0x61C, // NO
                    0x51123592, // btn1
                    0xB4623F67, // btn2
                    0xB4623F67, // default btn
                    1,
                    dialogText
                );
                dword_838970 = 0xB4623F67;
                *((BYTE*)PartSelectionScreen + 123) = 0;
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 44), 0);
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "DIM", 1);
                MakeFrontendSound(8, PartSelectionScreen[12]);
                return;
            }

            case 93:
            { // KIT_CARBON
                DWORD* WideBodyPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 6); // WIDE_BODY
                bool HasWideBody = WideBodyPart && ((*((BYTE*)WideBodyPart + 5) >> 5) != 0);
                bool AreVinylsCompatibleWithCF = true;

                for (int i = 0; i < 4; ++i) {
                    DWORD* InstalledVinyl = RideInfo_GetPart((RideInfo*)gTheRideInfo, i + 64); // VINYL_LAYER0-3
                    if (InstalledVinyl) {
                        BYTE VinylGroupIndex = *((BYTE*)InstalledVinyl + 5) & 0x1F;
                        if (HasWideBody) {
                            if (VinylGroupIndex != 20) // VINYL_GROUP_HOOD
                                AreVinylsCompatibleWithCF = false;
                        }
                        else {
                            switch (VinylGroupIndex) {
                            case 14: // VINYL_GROUP_FLAG
                            case 15: // VINYL_GROUP_FLAG_SET
                            case 21: // VINYL_GROUP_AFTER_MARKET
                            case 22: // VINYL_GROUP_MANUFACTURER
                            case 23: // VINYL_GROUP_BODY
                            case 24: // VINYL_GROUP_UNIQUE
                            case 25: // VINYL_GROUP_TOP_LAYER
                            case 26: // VINYL_GROUP_ART_FACTORY
                                AreVinylsCompatibleWithCF = false;
                                break;
                            }
                        }
                    }
                }

                DWORD* KitCarbonPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 93); // KIT_CARBON
                DWORD dialogText = (*((DWORD*)KitCarbonPart) == CT_bStringHash("CARBON FIBRE NONE"))
                    ? (AreVinylsCompatibleWithCF
                        ? (*(int*)_FEDatabase == 1 && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, 93, KitCarbonPart) ? CT_bStringHash("CONFIRM_PURCHASE_CONVERT_KIT_TO_CARBON") : CT_bStringHash("CONFIRM_CONVERT_KIT_TO_CARBON")) // CONFIRM_PURCHASE_CONVERT_KIT_TO_CARBON / CONFIRM_CONVERT_KIT_TO_CARBON
                        : CT_bStringHash("CUSTOMIZE_CONFIRM_VINYL_CARBON_KIT"))
                    : CT_bStringHash("CONFIRM_REVERT_KIT_FROM_CARBON");

                PartSelectionScreen_SetControlMask();
                DialogInterface_ShowTwoButtons(
                    (char const*)PartSelectionScreen[1],
                    "",
                    0xF770, // YES
                    0x61C, // NO
                    0x51123592, // btn1
                    0xB4623F67, // btn2
                    0xB4623F67, // default btn
                    1,
                    dialogText
                );
                dword_838970 = 0xB4623F67;
                *((BYTE*)PartSelectionScreen + 123) = 0;
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "DIM", 1);
                MakeFrontendSound(8, PartSelectionScreen[12]);
                return;
            }

            case 6: { // WIDE_BODY
                DWORD* KitCarbonPart = RideInfo_GetPart((RideInfo*)gTheRideInfo, 93); // KIT_CARBON
                bool hasKitCarbon = KitCarbonPart && ((*((BYTE*)KitCarbonPart + 5) >> 5) != 0);

                bool HasIncompatibleVinyls = false;
                for (int i = 0; i < 4; ++i) {
                    DWORD* InstalledVinyl = RideInfo_GetPart((RideInfo*)gTheRideInfo, i + 64); // VINYL_LAYER0-3
                    if (InstalledVinyl && (*((BYTE*)InstalledVinyl + 5) & 0x1F) != 20) // VINYL_GROUP_HOOD
                        HasIncompatibleVinyls = true;
                }

                if (hasKitCarbon && HasIncompatibleVinyls) {
                    PartSelectionScreen_SetControlMask();
                    DialogInterface_ShowOk("", (char const*)aGenericDialog_SMALL_fng, CT_bStringHash("CUSTOMIZE_CONFIRM_WIDEBODY_VINYL_CARBON"));
                    *((BYTE*)PartSelectionScreen + 123) = 0;
                    ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
                    *((BYTE*)PartSelectionScreen + 223) = 0;
                    ThumbnailScroller_SetVisibility((PartSelectionScreen + 44), 0);
                    FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADEOUT", 1);
                    MakeFrontendSound(8, PartSelectionScreen[12]);
                    PartSelectionScreen_StartBrowsingParts(PartSelectionScreen, EDX_Unused);
                    return;
                }
                break;
            }

            case 9:
            { // HOOD
                if (*((BYTE*)PartSelectionScreen + 473))
                    break;

                bool HasNoHoodVinyls = true;

                for (int i = 0; i < 4; ++i)
                {
                    DWORD* InstalledVinyl = RideInfo_GetPart((RideInfo*)gTheRideInfo, i + 64); // VINYL_LAYER0-3
                    if (InstalledVinyl && ((*((BYTE*)InstalledVinyl + 5) & 0x1F) == 0x14))
                    {
                        HasNoHoodVinyls = false;
                        break;
                    }
                }

                bool HasDecals = false;
                for (int j = 0; j < 8; ++j)
                {
                    DWORD* InstalledDecal = RideInfo_GetPart((RideInfo*)gTheRideInfo, j + 97); // DECAL_HOOD_TEX0-7
                    if (InstalledDecal)
                    {
                        HasDecals = true;
                        break;
                    }
                }

                if (!HasNoHoodVinyls)
                {
                    PartSelectionScreen_SetControlMask();
                    if (HasDecals)
                    {
                        DialogInterface_ShowOk("", (char const*)aGenericDialog_SMALL_fng, CT_bStringHash("CUSTOMIZE_CONFIRM_REMOVE_HOOD_DECALS_VINYLS"));
                        dword_838970 = 0xB4623F67;
                    }
                    else
                    {
                        DialogInterface_ShowOk("", (char const*)aGenericDialog_SMALL_fng, CT_bStringHash("CUSTOMIZE_CONFIRM_VINYL_CARBON_HOOD"));
                        dword_838970 = 0xB4623F67;
                    }
                }
                else if (HasDecals)
                {
                    PartSelectionScreen_SetControlMask();
                    DialogInterface_ShowOk("", (char const*)aGenericDialog_SMALL_fng, CT_bStringHash("CUSTOMIZE_CONFIRM_REMOVE_HOOD_DECALS"));
                    dword_838970 = 0xB4623F67;
                }
                else
                {
                    PartSelectionScreen_StartBrowsingParts(PartSelectionScreen, EDX_Unused);
                }

                *((BYTE*)PartSelectionScreen + 123) = 0;
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
                *((BYTE*)PartSelectionScreen + 223) = 0;
                ThumbnailScroller_SetVisibility((PartSelectionScreen + 44), 0);
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADEOUT", 1);
                MakeFrontendSound(8, PartSelectionScreen[12]);
                break;
            }

            default:
                break;
            }
        }
        else if (v7[3] == 94) // carbon parts
        {
            PartSelectionScreen_StartBrowsingCarbonParts(PartSelectionScreen);
            MakeFrontendSound(8, PartSelectionScreen[12]);
            return;
        }
        
        if (!*((BYTE*)PartSelectionScreen + 473))
        {
            PartSelectionScreen_StartBrowsingParts(PartSelectionScreen, EDX_Unused);
        }

        break;
    }

    // PAD_BACK
    case CT_bStringHash("PAD_BACK"):
    {
        if (*((BYTE*)PartSelectionScreen + 473)) {
            PartSelectionScreen_StopBrowsingParts(PartSelectionScreen, EDX_Unused, 1);
        }
        else if (dword_83898C || *((BYTE*)PartSelectionScreen + 471) || *((BYTE*)PartSelectionScreen + 469))
        {
            if (*((BYTE*)PartSelectionScreen + 468))
            {
                *((BYTE*)PartSelectionScreen + 468) = 0;
                *((BYTE*)PartSelectionScreen + 467) = 1;
            }
            else if (*((BYTE*)PartSelectionScreen + 469))
            {
                *((BYTE*)PartSelectionScreen + 469) = 0;
                *((BYTE*)PartSelectionScreen + 467) = 1;
            }
            else
            {
                *((BYTE*)PartSelectionScreen + 467) = 0;
            }

            *((BYTE*)PartSelectionScreen + 123) = 0;
            ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);

            if (!FEngIsScriptRunning_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), CT_bStringHash("FORWARD")))
            {
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "FORWARD", 1); // FORWARD
            }

            *((BYTE*)PartSelectionScreen + 466) = 0;
            *((BYTE*)PartSelectionScreen + 476) = 1;
            MakeFrontendSound(10, PartSelectionScreen[12]);
        }
        else
        {
            PartSelectionScreen_SetControlMask();
            DialogInterface_ShowTwoButtons(
                (char const*)PartSelectionScreen[1],
                "",
                0xF770, // YES
                0x61C, // NO
                0xD05FC3A3, // btn 1
                0x1FAB5998, // btn 2
                0x1FAB5998, // default
                1,
                CT_bStringHash("SHOP_EXIT_CONFIRMATION")
            );
            dword_838970 = 0xB4623F67;
            *((BYTE*)PartSelectionScreen + 466) = 0;
            *((BYTE*)PartSelectionScreen + 123) = 0;
            ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 0);
            FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADEOUT", 1);
        }
        break;
    }

    // EXIT_COMPLETE
    case CT_bStringHash("EXIT_COMPLETE"):
    {
        if (*((BYTE*)PartSelectionScreen + 474))
        {
            *((BYTE*)PartSelectionScreen + 474) = 0;
            break;
        }

        if (!dword_83898C && !*((BYTE*)PartSelectionScreen + 469) && !*((BYTE*)PartSelectionScreen + 471))
        {
            if (!*((BYTE*)PartSelectionScreen + 468) && !*((BYTE*)PartSelectionScreen + 467))
                break;
        }

        if (!*((BYTE*)PartSelectionScreen + 468))
        {
            if (*((BYTE*)PartSelectionScreen + 469))
            {
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "CALL", 1);
                *((BYTE*)PartSelectionScreen + 123) = 0;
                *((BYTE*)PartSelectionScreen + 223) = 0;
                *((BYTE*)PartSelectionScreen + 466) = 1;
                PartSelectionScreen_SetupCarbonParts(PartSelectionScreen, EDX_Unused, 9);
            }
            else if (*((BYTE*)PartSelectionScreen + 467))
            {
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADE", 1);
                *((BYTE*)PartSelectionScreen + 123) = 0;
                *((BYTE*)PartSelectionScreen + 223) = 0;
                *((BYTE*)PartSelectionScreen + 466) = 1;
                CarCustomizeManager_ResetPreviewToPaintSetup((DWORD*)gCarCustomizeManager);
                *((BYTE*)PartSelectionScreen + 476) = 0;
                *((BYTE*)PartSelectionScreen + 467) = 0;
                PartSelectionScreen_Setup(PartSelectionScreen);
            }
            else
            {
                CarCustomizeManager_ResetPreviewToPaintSetup((DWORD*)gCarCustomizeManager);
                FEngSetLastButton((const char*)PartSelectionScreen[1], -1);
                CustomizationScreenManager* manager = CustomizationScreenManager_Instance();
                CustomizationScreenManager_ChangeToPrevScreen(manager);
            }
        }
        else
        {
            CustomizationScreenManager* manager = CustomizationScreenManager_Instance();
            CustomizationScreenManager_ChangeToNextScreen(manager);
        }

        CarViewer_StopLookingAtParts(0, 1);
        break;
    }

    // PAD_UP
    case CT_bStringHash("PAD_UP"):
        PartSelectionScreen_ScrollVertical(PartSelectionScreen, -1);
        break;

        // INIT_COMPLETE
    case CT_bStringHash("INIT_COMPLETE"):
        PartSelectionScreen_UnsetControlMask();
        *((BYTE*)PartSelectionScreen + 475) = 1;
        *((BYTE*)PartSelectionScreen + 123) = 1;
        *((BYTE*)PartSelectionScreen + 223) = 1;

        if (!dword_838990)
            CareerSpeech_HandleFESpeechEvent((DWORD*)0x8635BC, 2);

        cFrontendDatabase_AllocBackupDB((DWORD*)_FEDatabase_0, 0);
        break;

    // BUY_AND_INSTALL_SELECTED_PART
    case 0x9F00F07:
    {
        PartSelectionScreen_UnsetControlMask();
        DWORD* selected = *(DWORD**)(PartSelectionScreen_GetSelectedPart(PartSelectionScreen) + 44);
        int slot = *(DWORD*)(PartSelectionScreen[22] + 12);

        PlayerCareerState_BuyCarPart((DWORD*)ThePlayerCareer, slot, selected);
        CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, slot, selected);
        FEPrintf((const char*)PartSelectionScreen[1], CT_bStringHash("PLAYER_CASH"), "%$d", *(int*)PlayerCash);

        *((BYTE*)PartSelectionScreen + 123) = 1;
        ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 1);
        PartSelectionScreen_StopBrowsingParts(PartSelectionScreen, EDX_Unused, 0);
        break;
    }

    // CONFIRM_AND_INSTALL
    case 0x51123592:
    {
        PartSelectionScreen_UnsetControlMask();

        if (*((BYTE*)PartSelectionScreen + 469))
        {
            DWORD* CategoryNode = (DWORD*)PartSelectionScreen[22];
            int slot = CategoryNode[3];
            if (slot == 96 || slot == 95 || slot == 93) // TRUNK_CARBON, DOOR_CARBON, KIT_CARBON
            {
                DWORD* l_head = (DWORD*)&l_head; // Initialize bList
                DWORD* l_tail = (DWORD*)&l_head;
                //v71 = 0;
                int partid = GetCarPartFromSlot(slot);

                DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
                int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

                DWORD* TheCarPart = CarPartDatabase_NewGetFirstCarPart(
                    (DWORD*)_CarPartDB,
                    CarTypeID,
                    slot,
                    0,
                    -1);

                for (; TheCarPart;
                    TheCarPart = CarPartDatabase_NewGetNextCarPart(
                        (DWORD*)_CarPartDB,
                        TheCarPart,
                        CarTypeID,
                        slot,
                        0,
                        -1))
                {
                    if (*((BYTE*)TheCarPart + 4) == partid && CarCustomizeManager_IsPartAvailable((DWORD*)gCarCustomizeManager, slot, TheCarPart))
                    {
                        DWORD* APartNode = (DWORD*)j__malloc(0x10u);
                        if (APartNode)
                        {
                            APartNode[2] = (DWORD)TheCarPart;
                            APartNode[3] = 0;
                        }
                        else
                        {
                            APartNode = 0;
                        }
                        DWORD* last = l_tail;
                        *l_tail = (DWORD)APartNode;
                        l_tail = APartNode;
                        APartNode[1] = (DWORD)last;
                        *APartNode = (DWORD)&l_head;
                    }
                }
                if (*(DWORD*)RideInfo_GetPart((RideInfo*)gTheRideInfo, slot) == CT_bStringHash("CARBON FIBRE NONE"))
                {
                    TheCarPart = (DWORD*)l_head[2];
                    if (*(DWORD*)TheCarPart == CT_bStringHash("CARBON FIBRE NONE"))
                        TheCarPart = (DWORD*)l_tail[2];
                }
                else
                {
                    TheCarPart = (DWORD*)l_head[2];
                    if (*(DWORD*)TheCarPart != CT_bStringHash("CARBON FIBRE NONE"))
                        TheCarPart = (DWORD*)l_tail[2];
                }
                if (*(int*)_FEDatabase == 1 && !CarCustomizeManager_IsPartPurchased((DWORD*)gCarCustomizeManager, slot, TheCarPart))
                {
                    PlayerCareerState_BuyCarPart((DWORD*)ThePlayerCareer, slot, TheCarPart);
                }
                CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, slot, TheCarPart);
                PartSelectionScreen_SetupCarbonParts(PartSelectionScreen, EDX_Unused, slot);
                CarCustomizeManager_PlaySound((DWORD*)gCarCustomizeManager, (DWORD*)TheCarPart);
                *((BYTE*)PartSelectionScreen + 123) = 1;
                ThumbnailScroller_SetVisibility(PartSelectionScreen + 19, 1);
                FEngSetScript_Pkg((const char*)PartSelectionScreen[1], 0x47FF4E7Cu, "MENUFADE", 1);
                //v71 = -1;
                sub_4DEF30((DWORD*)&l_head); // Clean up bList
                return;
            }
        }

        DWORD* SelectedPart = PartSelectionScreen_GetSelectedPart(PartSelectionScreen);

        if (SelectedPart)
        {
            DWORD* TheCarPart = (DWORD*)SelectedPart[11];

            if (*((BYTE*)PartSelectionScreen + 471))
            {

                CarCustomizeManager_AddVinylToPaintSetup(
                    (DWORD*)gCarCustomizeManager,
                    *(int*)_CurrCarSlotID,
                    TheCarPart
                );

                if (TheCarPart && CarPart_GetAppliedAttributeUParam(TheCarPart, CT_bStringHash("REMAP"), 0))
                {
                    *(DWORD**)0x839BB8 = TheCarPart;
                    dword_8389A0 = 1;
                    CustomizationScreenManager* manager = CustomizationScreenManager_Instance();
                    CustomizationScreenManager_ChangeToNextScreen(manager);
                }
                else
                {
                    CustomizationScreenManager* manager = CustomizationScreenManager_Instance();
                    CustomizationScreenManager_ChangeToPrevScreen(manager);
                }
                break;
            }

            CarCustomizeManager_InstallPart((DWORD*)gCarCustomizeManager, *(int*)(PartSelectionScreen[22] + 12), TheCarPart);
            CarCustomizeManager_PlaySound((DWORD*)gCarCustomizeManager, TheCarPart);
        }
        
        *((BYTE*)PartSelectionScreen + 123) = 1;
        ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 1);
        FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADE", 1);
        break;
    }
    // Message: Set some internal toggle
    case 0x34F8A1DE:
        *((BYTE*)PartSelectionScreen + 223) = 1;
        break;

        // Message: Back button / cancel dialog confirmed
    case 0x1FAB5998: // No button
    case 0x34DC1BEC: // OK button??
    {
        PartSelectionScreen_SetControlMask();

        *((BYTE*)PartSelectionScreen + 123) = 1;
        ThumbnailScroller_SetVisibility((PartSelectionScreen + 19), 1);
        *((BYTE*)PartSelectionScreen + 466) = 1;

        if (*((BYTE*)PartSelectionScreen + 473))
        {
            *((BYTE*)PartSelectionScreen + 223) = 1;
            ThumbnailScroller_SetVisibility((PartSelectionScreen + 44), 1);
            FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "UNDIM", 1);
        }
        else
        {
            FEngSetScript_Pkg((const char*)PartSelectionScreen[1], CT_bStringHash("_EVENT_HANDLER_"), "MENUFADE", 1);
        }
        break;
    }

    default:
        break;
    }
    */
}
