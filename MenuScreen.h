#pragma once

struct MenuScreen
{
	void* vtbl;
	const char* PackageName;
	bool mPlaySound;
	BYTE _pad009[0x3];
	int field_0C;
	bool field_10;
	bool field_11;
	BYTE _pad012[0x2];
	ScreenConstructorData ConstructData;
	unsigned int uiHelpHash;
	bool field_2C;
	BYTE _pad02D[0x3];
	int SoundOwner;
	FEObject* field_34;
	FEObject* field_38;
	FEObject* field_3C;
	FEObject* field_40;
	int field_44;
	int field_48;
};
static_assert(sizeof(MenuScreen) == 0x4C, "MenuScreen size");
static_assert(offsetof(MenuScreen, vtbl) == 0x0, "MenuScreen::vtbl");
static_assert(offsetof(MenuScreen, PackageName) == 0x4, "MenuScreen::PackageName");
static_assert(offsetof(MenuScreen, mPlaySound) == 0x8, "MenuScreen::mPlaySound");
static_assert(offsetof(MenuScreen, field_0C) == 0xC, "MenuScreen::field_0C");
static_assert(offsetof(MenuScreen, field_10) == 0x10, "MenuScreen::field_10");
static_assert(offsetof(MenuScreen, field_11) == 0x11, "MenuScreen::field_11");
static_assert(offsetof(MenuScreen, ConstructData) == 0x14, "MenuScreen::ConstructData");
static_assert(offsetof(MenuScreen, uiHelpHash) == 0x28, "MenuScreen::uiHelpHash");
static_assert(offsetof(MenuScreen, field_2C) == 0x2C, "MenuScreen::field_2C");
static_assert(offsetof(MenuScreen, SoundOwner) == 0x30, "MenuScreen::SoundOwner");
static_assert(offsetof(MenuScreen, field_34) == 0x34, "MenuScreen::field_34");
static_assert(offsetof(MenuScreen, field_38) == 0x38, "MenuScreen::field_38");
static_assert(offsetof(MenuScreen, field_3C) == 0x3C, "MenuScreen::field_3C");
static_assert(offsetof(MenuScreen, field_40) == 0x40, "MenuScreen::field_40");
static_assert(offsetof(MenuScreen, field_44) == 0x44, "MenuScreen::field_44");
static_assert(offsetof(MenuScreen, field_48) == 0x48, "MenuScreen::field_48");

struct IconScrollerMenu : MenuScreen
{
	IconScroller Options;
	FEObject* pOptionName;
	FEObject* pOptionDesc;
	int field_13C;
	int field_140;
	int field_144;
	int field_148;
	bool field_14C;
	BYTE _pad14D[0x3];
};
static_assert(sizeof(IconScrollerMenu) == 0x150, "IconScrollerMenu size");
static_assert(offsetof(IconScrollerMenu, Options) == 0x4C, "IconScrollerMenu::Options");
static_assert(offsetof(IconScrollerMenu, pOptionName) == 0x134, "IconScrollerMenu::pOptionName");
static_assert(offsetof(IconScrollerMenu, pOptionDesc) == 0x138, "IconScrollerMenu::pOptionDesc");
static_assert(offsetof(IconScrollerMenu, field_13C) == 0x13C, "IconScrollerMenu::field_13C");
static_assert(offsetof(IconScrollerMenu, field_140) == 0x140, "IconScrollerMenu::field_140");
static_assert(offsetof(IconScrollerMenu, field_144) == 0x144, "IconScrollerMenu::field_144");
static_assert(offsetof(IconScrollerMenu, field_148) == 0x148, "IconScrollerMenu::field_148");
static_assert(offsetof(IconScrollerMenu, field_14C) == 0x14C, "IconScrollerMenu::field_14C");

struct UIWidgetMenu : MenuScreen
{
	bList Options;
	FEWidget* pCurrentOption;
	BYTE _pad058[0x14];
	FEScrollBar ScrollBar;
	const char* OptionObjectPrefixes[12];
	BYTE _pad0F4[0x8];
	bVector2 vStatTopLeft;
	bVector2 field_104;
	bVector2 vStatSize;
	bVector2 vStatMaxDataSize;
	bVector2 vStatDataPos;
	BYTE _pad124[0x28];
};
static_assert(sizeof(UIWidgetMenu) == 0x14C, "UIWidgetMenu size");
static_assert(offsetof(UIWidgetMenu, Options) == 0x4C, "UIWidgetMenu::Options");
static_assert(offsetof(UIWidgetMenu, pCurrentOption) == 0x54, "UIWidgetMenu::pCurrentOption");
static_assert(offsetof(UIWidgetMenu, ScrollBar) == 0x6C, "UIWidgetMenu::ScrollBar");
static_assert(offsetof(UIWidgetMenu, vStatTopLeft) == 0xFC, "UIWidgetMenu::vStatTopLeft");
static_assert(offsetof(UIWidgetMenu, vStatDataPos) == 0x11C, "UIWidgetMenu::vStatDataPos");

struct PartSelectionScreen : MenuScreen
{
	ThumbnailScroller Categories;
	ThumbnailScroller Parts;
	FEScrollBar ScrollBar;
	FEScrollBar SideScrollBar;
	int NumCategories;
	int NumParts;
	int field_1CC;
	bool field_1D0;
	bool field_1D1;
	bool field_1D2;
	BYTE _pad1D3[0x2];
	bool InCarbonFibreMenu;
	BYTE _pad1D6[0x1];
	bool InVinylMenu;
	BYTE _pad1D8[0x8];
	FEObject* pMiniMaster;
};
static_assert(sizeof(PartSelectionScreen) == 0x1E4, "PartSelectionScreen size");
static_assert(offsetof(PartSelectionScreen, Categories) == 0x4C, "PartSelectionScreen::Categories");
static_assert(offsetof(PartSelectionScreen, Parts) == 0xB0, "PartSelectionScreen::Parts");
static_assert(offsetof(PartSelectionScreen, ScrollBar) == 0x114, "PartSelectionScreen::ScrollBar");
static_assert(offsetof(PartSelectionScreen, SideScrollBar) == 0x16C, "PartSelectionScreen::SideScrollBar");
static_assert(offsetof(PartSelectionScreen, NumCategories) == 0x1C4, "PartSelectionScreen::NumCategories");
static_assert(offsetof(PartSelectionScreen, NumParts) == 0x1C8, "PartSelectionScreen::NumParts");
static_assert(offsetof(PartSelectionScreen, field_1CC) == 0x1CC, "PartSelectionScreen::field_1CC");
static_assert(offsetof(PartSelectionScreen, field_1D0) == 0x1D0, "PartSelectionScreen::field_1D0");
static_assert(offsetof(PartSelectionScreen, field_1D1) == 0x1D1, "PartSelectionScreen::field_1D1");
static_assert(offsetof(PartSelectionScreen, field_1D2) == 0x1D2, "PartSelectionScreen::field_1D2");
static_assert(offsetof(PartSelectionScreen, InCarbonFibreMenu) == 0x1D5, "PartSelectionScreen::InCarbonFibreMenu");
static_assert(offsetof(PartSelectionScreen, InVinylMenu) == 0x1D7, "PartSelectionScreen::InVinylMenu");
static_assert(offsetof(PartSelectionScreen, pMiniMaster) == 0x1E0, "PartSelectionScreen::pMiniMaster");

struct ChoosePaintScreen : IconScrollerMenu
{
	FEObject* field_150;
	FEObject* field_154;
	bTList<PaintDatum> PaintDatums;
	bList field_160;
	PaintDatum* Highlighted;
	FEObject* pPaintText;
	FEObject* pHighlightImage;
	unsigned int PaintBrandHash;
	int NumHorDatums;
	int NumDatums;
	float SwatchSpacingX;
	float SwatchSpacingY;
	bool field_188;
	bool field_189;
	BYTE _pad18A[0x2];
	bool UseInstalledBrand;
	BYTE _pad18D[0x3];
};
static_assert(sizeof(ChoosePaintScreen) == 0x190, "ChoosePaintScreen size");
static_assert(offsetof(ChoosePaintScreen, field_150) == 0x150, "ChoosePaintScreen::field_150");
static_assert(offsetof(ChoosePaintScreen, field_154) == 0x154, "ChoosePaintScreen::field_154");
static_assert(offsetof(ChoosePaintScreen, PaintDatums) == 0x158, "ChoosePaintScreen::PaintDatums");
static_assert(offsetof(ChoosePaintScreen, field_160) == 0x160, "ChoosePaintScreen::field_160");
static_assert(offsetof(ChoosePaintScreen, Highlighted) == 0x168, "ChoosePaintScreen::Highlighted");
static_assert(offsetof(ChoosePaintScreen, pPaintText) == 0x16C, "ChoosePaintScreen::pPaintText");
static_assert(offsetof(ChoosePaintScreen, pHighlightImage) == 0x170, "ChoosePaintScreen::pHighlightImage");
static_assert(offsetof(ChoosePaintScreen, PaintBrandHash) == 0x174, "ChoosePaintScreen::PaintBrandHash");
static_assert(offsetof(ChoosePaintScreen, NumHorDatums) == 0x178, "ChoosePaintScreen::NumHorDatums");
static_assert(offsetof(ChoosePaintScreen, NumDatums) == 0x17C, "ChoosePaintScreen::NumDatums");
static_assert(offsetof(ChoosePaintScreen, SwatchSpacingX) == 0x180, "ChoosePaintScreen::SwatchSpacingX");
static_assert(offsetof(ChoosePaintScreen, SwatchSpacingY) == 0x184, "ChoosePaintScreen::SwatchSpacingY");
static_assert(offsetof(ChoosePaintScreen, field_188) == 0x188, "ChoosePaintScreen::field_188");
static_assert(offsetof(ChoosePaintScreen, field_189) == 0x189, "ChoosePaintScreen::field_189");
static_assert(offsetof(ChoosePaintScreen, UseInstalledBrand) == 0x18C, "ChoosePaintScreen::UseInstalledBrand");

struct ChooseDecalCategory : IconScrollerMenu
{
	int field_150;
	int LayoutID;
	int field_158[3];
	bool field_164[3];
	BYTE _pad167[0x1];
	int field_168;
	const char* OverlayPackage;
	BYTE _pad170[0x8];
};
static_assert(sizeof(ChooseDecalCategory) == 0x178, "ChooseDecalCategory size");
static_assert(offsetof(ChooseDecalCategory, field_150) == 0x150, "ChooseDecalCategory::field_150");
static_assert(offsetof(ChooseDecalCategory, LayoutID) == 0x154, "ChooseDecalCategory::LayoutID");
static_assert(offsetof(ChooseDecalCategory, field_158) == 0x158, "ChooseDecalCategory::field_158[3]");
static_assert(offsetof(ChooseDecalCategory, field_164) == 0x164, "ChooseDecalCategory::field_164[3]");
static_assert(offsetof(ChooseDecalCategory, field_168) == 0x168, "ChooseDecalCategory::field_168");
static_assert(offsetof(ChooseDecalCategory, OverlayPackage) == 0x16C, "ChooseDecalCategory::OverlayPackage");

struct ChooseDecalScreen : MenuScreen
{
	int CarSlotID;
	ThumbnailScroller Parts;
	FEScrollBar ScrollBar;
	int NumParts;
	bool field_110;
	bool field_111;
	bool field_112;
	BYTE _pad113[0x1];
	int field_114;
	int field_118;
};
static_assert(sizeof(ChooseDecalScreen) == 0x11C, "ChooseDecalScreen size");
static_assert(offsetof(ChooseDecalScreen, CarSlotID) == 0x4C, "ChooseDecalScreen::CarSlotID");
static_assert(offsetof(ChooseDecalScreen, Parts) == 0x50, "ChooseDecalScreen::Parts");
static_assert(offsetof(ChooseDecalScreen, ScrollBar) == 0xB4, "ChooseDecalScreen::ScrollBar");
static_assert(offsetof(ChooseDecalScreen, NumParts) == 0x10C, "ChooseDecalScreen::NumParts");
static_assert(offsetof(ChooseDecalScreen, field_110) == 0x110, "ChooseDecalScreen::field_110");
static_assert(offsetof(ChooseDecalScreen, field_111) == 0x111, "ChooseDecalScreen::field_111");
static_assert(offsetof(ChooseDecalScreen, field_112) == 0x112, "ChooseDecalScreen::field_112");
static_assert(offsetof(ChooseDecalScreen, field_114) == 0x114, "ChooseDecalScreen::field_114");
static_assert(offsetof(ChooseDecalScreen, field_118) == 0x118, "ChooseDecalScreen::field_118");

struct PartsBrowserScreen : MenuScreen
{
	int StartTime;
	ThumbnailScroller Parts;
	FEScrollBar ScrollBar;
	int NumParts;
	IconOption* Category;
	bool IsLeaving;
	bool field_115;
	bool field_116;
	BYTE _pad117[0x1];
	int field_118;
	int field_11C;
};
static_assert(sizeof(PartsBrowserScreen) == 0x120, "PartsBrowserScreen size");
static_assert(offsetof(PartsBrowserScreen, StartTime) == 0x4C, "PartsBrowserScreen::StartTime");
static_assert(offsetof(PartsBrowserScreen, Parts) == 0x50, "PartsBrowserScreen::Parts");
static_assert(offsetof(PartsBrowserScreen, ScrollBar) == 0xB4, "PartsBrowserScreen::ScrollBar");
static_assert(offsetof(PartsBrowserScreen, NumParts) == 0x10C, "PartsBrowserScreen::NumParts");
static_assert(offsetof(PartsBrowserScreen, Category) == 0x110, "PartsBrowserScreen::Category");
static_assert(offsetof(PartsBrowserScreen, IsLeaving) == 0x114, "PartsBrowserScreen::IsLeaving");
static_assert(offsetof(PartsBrowserScreen, field_115) == 0x115, "PartsBrowserScreen::field_115");
static_assert(offsetof(PartsBrowserScreen, field_116) == 0x116, "PartsBrowserScreen::field_116");
static_assert(offsetof(PartsBrowserScreen, field_118) == 0x118, "PartsBrowserScreen::field_118");
static_assert(offsetof(PartsBrowserScreen, field_11C) == 0x11C, "PartsBrowserScreen::field_11C");

struct IcePartsBrowser : PartsBrowserScreen
{
	FEObject* pMiniMaster;
};
static_assert(sizeof(IcePartsBrowser) == 0x124, "IcePartsBrowser size");
static_assert(offsetof(IcePartsBrowser, pMiniMaster) == 0x120, "IcePartsBrowser::pMiniMaster");

struct NeonPartsBrowser : PartsBrowserScreen
{
};
static_assert(sizeof(NeonPartsBrowser) == 0x120, "NeonPartsBrowser size");

struct CustomHUD_Browser : IcePartsBrowser
{
	int field_124;
	bool field_128;
	bool field_129;
	bool field_12A;
	BYTE _pad12B[0x1];
};
static_assert(sizeof(CustomHUD_Browser) == 0x12C, "CustomHUD_Browser size");
static_assert(offsetof(CustomHUD_Browser, field_124) == 0x124, "CustomHUD_Browser::field_124");
static_assert(offsetof(CustomHUD_Browser, field_128) == 0x128, "CustomHUD_Browser::field_128");
static_assert(offsetof(CustomHUD_Browser, field_129) == 0x129, "CustomHUD_Browser::field_129");
static_assert(offsetof(CustomHUD_Browser, field_12A) == 0x12A, "CustomHUD_Browser::field_12A");

struct RimBrowserScreen : IconScrollerMenu
{
	ThumbnailScroller Parts;
	FEScrollBar ScrollBar;
	int field_20C;
	int NumParts;
	bool field_214;
	BYTE _pad215[0x3];
};
static_assert(sizeof(RimBrowserScreen) == 0x218, "RimBrowserScreen size");
static_assert(offsetof(RimBrowserScreen, Parts) == 0x150, "RimBrowserScreen::Parts");
static_assert(offsetof(RimBrowserScreen, ScrollBar) == 0x1B4, "RimBrowserScreen::ScrollBar");
static_assert(offsetof(RimBrowserScreen, field_20C) == 0x20C, "RimBrowserScreen::field_20C");
static_assert(offsetof(RimBrowserScreen, NumParts) == 0x210, "RimBrowserScreen::NumParts");
static_assert(offsetof(RimBrowserScreen, field_214) == 0x214, "RimBrowserScreen::field_214");

struct RimsBrowser : RimBrowserScreen
{
};
static_assert(sizeof(RimsBrowser) == 0x218, "RimsBrowser size");

struct ChooseSpinnerBrand : RimBrowserScreen
{
};
static_assert(sizeof(ChooseSpinnerBrand) == 0x218, "ChooseSpinnerBrand size");

struct ChooseRimBrand : IconScrollerMenu
{
};
static_assert(sizeof(ChooseRimBrand) == 0x150, "ChooseRimBrand size");

struct IceSelectionScreen : IconScrollerMenu
{
	int StartTime;
	int field_154;
	int field_158;
	bool field_15C;
	BYTE _pad15D[0x3];
	int field_160;
	int field_164;
	bool field_168;
	bool field_169;
	bool field_16A;
	BYTE _pad16B[0x1];
};
static_assert(sizeof(IceSelectionScreen) == 0x16C, "IceSelectionScreen size");
static_assert(offsetof(IceSelectionScreen, StartTime) == 0x150, "IceSelectionScreen::StartTime");
static_assert(offsetof(IceSelectionScreen, field_154) == 0x154, "IceSelectionScreen::field_154");
static_assert(offsetof(IceSelectionScreen, field_158) == 0x158, "IceSelectionScreen::field_158");
static_assert(offsetof(IceSelectionScreen, field_15C) == 0x15C, "IceSelectionScreen::field_15C");
static_assert(offsetof(IceSelectionScreen, field_160) == 0x160, "IceSelectionScreen::field_160");
static_assert(offsetof(IceSelectionScreen, field_164) == 0x164, "IceSelectionScreen::field_164");
static_assert(offsetof(IceSelectionScreen, field_168) == 0x168, "IceSelectionScreen::field_168");
static_assert(offsetof(IceSelectionScreen, field_169) == 0x169, "IceSelectionScreen::field_169");
static_assert(offsetof(IceSelectionScreen, field_16A) == 0x16A, "IceSelectionScreen::field_16A");

struct CustomizeNeonMenu : IconScrollerMenu
{
	int StartTime;
	int field_154;
	bool field_158;
	bool InBrowser;
	bool ExitReady;
	bool ExitToPrev;
	const char* BrowserPackage;
	int field_160;
};
static_assert(sizeof(CustomizeNeonMenu) == 0x164, "CustomizeNeonMenu size");
static_assert(offsetof(CustomizeNeonMenu, StartTime) == 0x150, "CustomizeNeonMenu::StartTime");
static_assert(offsetof(CustomizeNeonMenu, field_154) == 0x154, "CustomizeNeonMenu::field_154");
static_assert(offsetof(CustomizeNeonMenu, field_158) == 0x158, "CustomizeNeonMenu::field_158");
static_assert(offsetof(CustomizeNeonMenu, InBrowser) == 0x159, "CustomizeNeonMenu::InBrowser");
static_assert(offsetof(CustomizeNeonMenu, ExitReady) == 0x15A, "CustomizeNeonMenu::ExitReady");
static_assert(offsetof(CustomizeNeonMenu, ExitToPrev) == 0x15B, "CustomizeNeonMenu::ExitToPrev");
static_assert(offsetof(CustomizeNeonMenu, BrowserPackage) == 0x15C, "CustomizeNeonMenu::BrowserPackage");
static_assert(offsetof(CustomizeNeonMenu, field_160) == 0x160, "CustomizeNeonMenu::field_160");

struct ChooseCustomizeCategory : IconScrollerMenu
{
	BYTE _pad150[0x20];
};
static_assert(sizeof(ChooseCustomizeCategory) == 0x170, "ChooseCustomizeCategory size");

struct ChoosePaintShopCategory : IconScrollerMenu
{
};
static_assert(sizeof(ChoosePaintShopCategory) == 0x150, "ChoosePaintShopCategory size");

struct ChoosePerfCategory : IconScrollerMenu
{
	bool field_150;
	bool field_151;
	bool field_152;
	BYTE _pad153[0x1];
};
static_assert(sizeof(ChoosePerfCategory) == 0x154, "ChoosePerfCategory size");
static_assert(offsetof(ChoosePerfCategory, field_150) == 0x150, "ChoosePerfCategory::field_150");
static_assert(offsetof(ChoosePerfCategory, field_151) == 0x151, "ChoosePerfCategory::field_151");
static_assert(offsetof(ChoosePerfCategory, field_152) == 0x152, "ChoosePerfCategory::field_152");

struct ChoosePerformancePackages : IconScrollerMenu
{
	bList field_150;
	BYTE _pad158[0x4];
	int field_15C;
	bool field_160;
	bool field_161;
	bool field_162;
	bool field_163;
	BYTE _pad164[0xEC];
};
static_assert(sizeof(ChoosePerformancePackages) == 0x250, "ChoosePerformancePackages size");
static_assert(offsetof(ChoosePerformancePackages, field_150) == 0x150, "ChoosePerformancePackages::field_150");
static_assert(offsetof(ChoosePerformancePackages, field_15C) == 0x15C, "ChoosePerformancePackages::field_15C");
static_assert(offsetof(ChoosePerformancePackages, field_160) == 0x160, "ChoosePerformancePackages::field_160");
static_assert(offsetof(ChoosePerformancePackages, field_161) == 0x161, "ChoosePerformancePackages::field_161");
static_assert(offsetof(ChoosePerformancePackages, field_162) == 0x162, "ChoosePerformancePackages::field_162");
static_assert(offsetof(ChoosePerformancePackages, field_163) == 0x163, "ChoosePerformancePackages::field_163");

struct BuyPerformanceParts : UIWidgetMenu
{
	BYTE _pad14C[0x99];
	bool field_1E5;
	BYTE _pad1E6[0x2];
};
static_assert(sizeof(BuyPerformanceParts) == 0x1E8, "BuyPerformanceParts size");
static_assert(offsetof(BuyPerformanceParts, field_1E5) == 0x1E5, "BuyPerformanceParts::field_1E5");

struct GarageMainScreen : MenuScreen
{
	FrontEndRenderingCar* RenderingCars[2];
	int CurrentCar;
	BYTE _pad058[0x228];
};
static_assert(sizeof(GarageMainScreen) == 0x280, "GarageMainScreen size");
static_assert(offsetof(GarageMainScreen, RenderingCars) == 0x4C, "GarageMainScreen::RenderingCars[2]");
static_assert(offsetof(GarageMainScreen, CurrentCar) == 0x54, "GarageMainScreen::CurrentCar");

inline void MenuScreen_RefreshHeader(MenuScreen* screen)
{
	((void(__thiscall*)(MenuScreen*))((void**)screen->vtbl)[4])(screen);
}

inline void IconScrollerMenu_AddOption(IconScrollerMenu* menu, IconOption* option)
{
	((void(__thiscall*)(IconScrollerMenu*, IconOption*))((void**)menu->vtbl)[6])(menu, option);
}
