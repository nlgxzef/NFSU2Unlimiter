#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall ChooseSpinnerBrand_NotificationMessage(ChooseSpinnerBrand* screen, void* EDX_Unused, DWORD MessageHash, DWORD* fe_obj, DWORD param1, DWORD param2)
{
	ChooseSpinnerBrand_NotificationMessage_Game(screen, MessageHash, fe_obj, param1, param2);
	if (MessageHash == CT_bStringHash("PAD_LEFT") || MessageHash == CT_bStringHash("PAD_RIGHT"))
	SetDetailsPaneVisibility(screen->PackageName, 0);
}

void __fastcall ChooseSpinnerBrand_RefreshHeader(ChooseSpinnerBrand* screen, void* EDX_Unused)
{
	ChooseSpinnerBrand_RefreshHeader_Game(screen);

	RefreshDetailsPane(screen->PackageName, &screen->Parts);
}

void __fastcall ChooseSpinnerBrand_StartBrowsingRims(ChooseSpinnerBrand* screen, void* EDX_Unused)
{
	ChooseSpinnerBrand_StartBrowsingRims_Game(screen);

	SetDetailsPaneVisibility(screen->PackageName, 1);
}

void __fastcall ChooseSpinnerBrand_StopBrowsingRims(ChooseSpinnerBrand* screen, void* EDX_Unused, bool ass)
{
	ChooseSpinnerBrand_StopBrowsingRims_Game(screen, ass);

	SetDetailsPaneVisibility(screen->PackageName, 0);
}