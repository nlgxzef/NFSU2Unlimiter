#include "stdio.h"
#include "InGameFunctions.h"

bool HasNeon(DWORD* Part)
{
	if (!Part) return false;
    if (CarPart_GetAppliedAttributeUParam(Part, CT_bStringHash("NEON"), 0)) return true;

    return (((CarPart*)Part)->GroupNumber_UpgradeLevel >> 5) > 2u;
}

void __fastcall CustomizeNeonMenu_DoSpecialScroll(CustomizeNeonMenu* menu, void* EDX_Unused, IceSelectionThing* option, bool on)
{
    if (option)
    {
        GetAndDoFEPartAnim(option->SlotID, on, 1.0f);
    }
}

void __fastcall CustomizeNeonMenu_NotificationMessage(CustomizeNeonMenu* menu, void* EDX_Unused, DWORD message, DWORD *fe_obj, DWORD param1, DWORD param2)
{
    IceSelectionThing* option = (IceSelectionThing*)menu->Options.pCurrentNode;

    if (message == CT_bStringHash("PAD_BACK") && !menu->InBrowser)
    {
        char const* BrowserPackage = option ? option->BrowserPackageName : 0;
        if (BrowserPackage && FEngIsPackagePushed(BrowserPackage)) return;
    }

    if (!menu->InBrowser)
        IconScrollerMenu_NotificationMessage(menu, message, fe_obj, param1, param2);

    if (message > CT_bStringHash("PAD_BACK"))
    {
        switch (message)
        {
        case 0x9FBBD1D4:
            menu->Options.bReactToInput = 1;
            break;
        case 0xC98356BA:
            if (menu->ExitReady)
            {
                BYTE v10 = menu->ExitToPrev;
                menu->ExitReady = 0;
                if (v10)
                {
                    FEngSetLastButton(menu->PackageName, 0);
                    CarViewer_StopLookingAtParts(0, 1);
                    CustomizationScreenManager_ChangeToPrevScreen(CustomizationScreenManager_Instance());
                }
                else
                {
                    CustomizationScreenManager_ChangeToNextScreen(CustomizationScreenManager_Instance());
                }
            }
            break;
        case CT_bStringHash("EXIT_COMPLETE"):
            menu->ExitReady = 1;
            break;
        }
    }
    else if (message == CT_bStringHash("PAD_BACK"))
    {
        if (menu->InBrowser)
        {
            CustomizeNeonMenu_StopBrowsingParts(menu);
            //dword_838998 = 7;
        }
        else if (!FEngIsScriptRunning_Pkg(menu->PackageName, CT_bStringHash("_EVENT_HANDLER_"), CT_bStringHash("FORWARD")))
        {
            menu->ExitToPrev = 1;
            CustomizeNeonMenu_DoSpecialScroll(menu, EDX_Unused, option, 0);
            FEngSendMessageToPackage(0x81F0B71A, menu->BrowserPackage);
            FEngSetScript_Pkg_Hsh(menu->PackageName, CT_bStringHash("_EVENT_HANDLER_"), CT_bStringHash("FORWARD"), 1);
        }
    }
    else
    {
        if (message != CT_bStringHash("BUTTON_PRESSED"))
        {
            if (message == 0x34DC1BEC)
            {
                if (menu->InBrowser)
                    menu->Options.bReactToInput = 0;
            }
            else if (message == 0x8ACAA8DF)
            {
                FEngSetVisible_Pkg((char*)menu->PackageName, CT_bStringHash("U2_ICON_HIGHLIGHT"));
                menu->InBrowser = 0;
                CustomizeNeonMenu_DoSpecialScroll(menu, EDX_Unused, option, 0);
                menu->Options.bReactToInput = 1;
                CarViewer_StopLookingAtParts(0, 1);
                IconScrollerMenu_StopDim(menu);
                FEngSetControlMask((char*)menu->PackageName, 255);
            }
            return;
        }
        if (option->Locked)
            return;
        DWORD *Part = RideInfo_GetPart((RideInfo*)gTheRideInfo, CARSLOTID_ENGINE);
        if (option->SlotID == CARSLOTID_NEON_ENGINE && !HasNeon(Part))
        {
            DialogInterface_ShowOk(menu->PackageName, "GenericDialog_SMALL.fng", CT_bStringHash("CUSTOMIZE_CONFIRM_NEED_TO_UPGRADE_ENGINE"));
            dword_838970 = 0x34DC1BEC;
            return;
        }
        Part = RideInfo_GetPart((RideInfo*)gTheRideInfo, CARSLOTID_TRUNK_AUDIO);
        if (option->SlotID == CARSLOTID_NEON_TRUNK && !HasNeon(Part))
        {
            DialogInterface_ShowOk(menu->PackageName, "GenericDialog_SMALL.fng", CT_bStringHash("CUSTOMIZE_CONFIRM_NEED_TO_UPGRADE_TRUNK_AUDIO"));
            dword_838970 = 0x34DC1BEC;
            return;
        }
        if (!option->Locked)
        {
            if (menu->InBrowser)
            {
                char const *v9 = menu->BrowserPackage;
                if (v9)
                    FEngSendMessageToPackage(CT_bStringHash("BUTTON_PRESSED"), v9);
            }
            else
            {
                CustomizeNeonMenu_StartBrowsingParts(menu);
                //dword_838998 = 9;
            }
        }
    }
}

void __fastcall CustomizeNeonMenu_Setup(CustomizeNeonMenu* menu, void* EDX_Unused)
{
    char const* CustomizeNeonMenuPackage = menu->PackageName;

    menu->uiHelpHash = CT_bStringHash("HELP_CARSPECIALTIES_NEON_SELECT");

    // Read Part Options for the car
    DWORD FECarConfig = *(DWORD*)_FECarConfigRef;
    int CarTypeID = (*(int(__thiscall**)(int))(*(DWORD*)FECarConfig + 4))(FECarConfig);

    if (CarConfigs[CarTypeID].Specialties.UnderglowNeon) 
        CustomizeNeonMenu_AddSelection(menu, 
            CARSLOTID_NEON, 
            CarConfigs[CarTypeID].Icons.SpecialtiesUnderglowNeon, 
            CarConfigs[CarTypeID].Names.SpecialtiesUnderglowNeon, 
            -1);

    if (CarConfigs[CarTypeID].Specialties.EngineNeon) 
        CustomizeNeonMenu_AddSelection(menu, 
            CARSLOTID_NEON_ENGINE, 
            CarConfigs[CarTypeID].Icons.SpecialtiesEngineNeon, 
            CarConfigs[CarTypeID].Names.SpecialtiesEngineNeon, 
            -1);

    if (CarConfigs[CarTypeID].Specialties.CabinNeon)
    {
        CustomizeNeonMenu_AddSelection(menu, 
            CARSLOTID_CABIN_NEON_FRAME,
            CarConfigs[CarTypeID].Icons.SpecialtiesCabinNeonLayout, 
            CarConfigs[CarTypeID].Names.SpecialtiesCabinNeonLayout, 
            -1);
        CustomizeNeonMenu_AddSelection(menu, 
            CARSLOTID_NEON_CABIN, 
            CarConfigs[CarTypeID].Icons.SpecialtiesCabinNeon, 
            CarConfigs[CarTypeID].Names.SpecialtiesCabinNeon, 
            -1);
    }

    if (CarConfigs[CarTypeID].Specialties.TrunkNeon) 
        CustomizeNeonMenu_AddSelection(menu, 
            CARSLOTID_NEON_TRUNK, 
            CarConfigs[CarTypeID].Icons.SpecialtiesTrunkNeon, 
            CarConfigs[CarTypeID].Names.SpecialtiesTrunkNeon, 
            -1);

    DWORD LastButton = FEngGetLastButton(CustomizeNeonMenuPackage);
    IconPanel_SetInitialPos(&menu->Options, LastButton);
    FEngSetInvisible_Pkg(CustomizeNeonMenuPackage, 0x5978FC5F);
    FEngSetLanguageHash(CustomizeNeonMenuPackage, CT_bStringHash("HEADER_TEXT"), CT_bStringHash("CUSTOMIZE_TITLE_INTERIORS_SHOP"));
}
