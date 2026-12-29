#include "common.h"
#include "slots.h"

extern void FadeGet(f32 *a, f32 *b);
extern void FldMoveCmdGlobalUpdate(void);
extern void ScreenFadeDrawAll(void);
extern s32 ShopOpenStep(void);
extern void MenuScreenFade(s32 flag);
extern void ShopClose(void);
extern void MenuApplyPartyChanges(s32 arg);
extern void ShopInput(void);
extern void ShopSetupText(s32 screen);
extern void ShopCardsPreset(u32 preset);
extern void ShopWindowsPreset(u32 preset);
extern void ShopDrawTopPage(void);
extern void ShopDrawBuyPage(s32 arg0);
extern void ShopDrawBuyAmountPage(void);
extern void ShopDrawBuyEquipPage(void);
extern void ShopDrawSellPage(s32 arg0);
extern void ShopDrawSellConfirmPage(void);
extern void MenuBackgroundDraw(void);
extern volatile s32 gMenuFrame;
extern u8 gFieldShopOpen;
extern s32 gShopScreen;

/* one frame of the shop: the steps of opening it, then the screen it is on */
s32 ShopUpdate(void) {
    f32 a;
    f32 b;

    ((void (**)(s32))njTextureFilterModeSlot)[0](0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    gMenuFrame++;
    FadeGet(&a, &b);
    if (gFieldShopOpen != 1) {
        FldMoveCmdGlobalUpdate();
        ScreenFadeDrawAll();
    }
    FadeGet(&a, &b);
    if (gFieldShopOpen == 1) {
        if (b == 1.0f && ShopOpenStep() == 1) {
            MenuScreenFade(0);
            gFieldShopOpen = 2;
        }
        return 0;
    }
    if (gFieldShopOpen == 3 && b == 1.0f) {
        ShopClose();
        return 1;
    }
    if (gFieldShopOpen == 2) {
        if (gShopScreen != -1) {
            MenuApplyPartyChanges(0);
        }
        if (b == 0.0f) {
            ShopInput();
        }
    }
    switch (gShopScreen) {
    case -1:
        gShopScreen = 0xA000;
        ShopSetupText(0xA000);
        ShopCardsPreset(0x10);
        ShopWindowsPreset(0x10);
        return 1;
    case 0xA000:
        ShopDrawTopPage();
        break;
    case 0xA100:
        ShopDrawBuyPage(0);
        break;
    case 0xA110:
        ShopDrawBuyPage(1);
        break;
    case 0xA120:
        ShopDrawBuyAmountPage();
        break;
    case 0xA130:
        ShopDrawBuyEquipPage();
        break;
    case 0xA200:
        ShopDrawSellPage(0);
        break;
    case 0xA210:
        ShopDrawSellPage(1);
        break;
    case 0xA220:
        ShopDrawSellConfirmPage();
        break;
    }
    MenuBackgroundDraw();
    return 1;
}
