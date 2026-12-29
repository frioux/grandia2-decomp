#include "common.h"

extern void MenuFreeTextures(s32);
extern void MenuSetupStatusLabels();
extern void MenuLoadFaceTextures(s32);
extern void func_001A3E50(s32);
extern void MenuApplyPartyChanges(s32);
extern void FieldHeapFree();
extern s8 gFieldShopOpen;
extern s32 gShopScreen;
extern s32 gShopWorkBlock[];

void ShopClose(void) {
    MenuApplyPartyChanges(1);
    MenuLoadFaceTextures(0);
    func_001A3E50(0);
    MenuFreeTextures(1);
    MenuSetupStatusLabels();
    gShopScreen = -1;
    gFieldShopOpen = 0;
    FieldHeapFree(gShopWorkBlock[0]);
}
