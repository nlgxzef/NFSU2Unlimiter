#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall CustomHUD_Browser_RefreshHeader(CustomHUD_Browser* browser, void* EDX_Unused)
{
	char const* PackageName = browser->PackageName;

	if (!browser->Parts.NodeList.IsEmpty())
	{
		PartNode* CurrSelPart = (PartNode*)browser->Parts.CurrentNode;
		if (CurrSelPart)
		{ 
			DWORD* part = (DWORD*)CurrSelPart->ThePart;

			if (CarPart_HasAppliedAttribute(part, CT_bStringHash("LANGUAGEHASH")))
			{ 
				FEngSetLanguageHash(PackageName, CT_bStringHash("PART_NAME"), CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("LANGUAGEHASH"), 0));
			}
			else
			{
				FEPrintf(PackageName, CT_bStringHash("PART_NAME"), CarPart_GetName(part));
			}

			g_displayHUDattributes[0] = CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("HUDINDEX"), 0);
			g_displayHUDprefix = bStringHash2("_", CarPart_GetAppliedAttributeUParam(part, CT_bStringHash("TEXTURE_NAME"), CT_bStringHash("3RDPERSON")));

			int CurrNodeIndex = ThumbnailScroller_GetCurrenNodeIndex(&browser->Parts);
			FEScrollBar_Update(&browser->ScrollBar, 1, browser->NumParts, CurrNodeIndex);

			CarPart_Print(part);

			if (*(int*)_FEDatabase != 1 || *(int*)0x83898C == 1)
			{
				FEngSetInvisible_Pkg(PackageName, CT_bStringHash("PRICE"));
			}
			else
			{
				int CarPartCost = PlayerCareerState_GetCarPartCost_Game((DWORD*)ThePlayerCareer, PartsBrowser_GetCarSlotID(browser), part);
				FEPrintf_ObjName(PackageName, "Cash", "%$d", CarPartCost);
			}
		}
	}
}