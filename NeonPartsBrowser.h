#pragma once

#include "stdio.h"
#include "InGameFunctions.h"

void __fastcall NeonPartsBrowser_RefreshHeader(NeonPartsBrowser* browser, void* EDX_Unused)
{
	NeonPartsBrowser_RefreshHeader_Game(browser);

	RefreshDetailsPane(browser->PackageName, &browser->Parts);
}