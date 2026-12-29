#include "common.h"
#include "field_draw.h"
#include "field_shop.h"
#include "slots.h"

typedef struct {
    void *addr;
    u32 attr;
    u32 data;
} TexName;

struct NJS_TEXLIST {
    TexName *textures;
    u32 count;
};

#define njSetTexturePath (*(void (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)
#define njSetTextureNameFn (*(void (**)(TexName *, void *, u32, u32))njSetTextureNameSlot)
#define sysMemset (*(void *(**)(void *, s32, s32))memsetSlot)

extern void *FieldHeapAlloc(s32 size);
extern void TextFill(void *file, s32 offset, s32 size);
extern void MenuFreeTextures(s32 arg);
extern s32 MenuLoadTexture(NJS_TEXLIST *list);
extern void MenuLoadFaceTextures(s32 arg);
extern void MenuBuildPartyOrder(void);
extern void MenuBackgroundInit(s32 arg);
extern void ShopWindowsPreset(u32 preset);
extern void ShopCardsPreset(u32 preset);
extern u8 *gTextWork;
extern u8 *gTextTexInfo;
extern s32 gMenuFrame;
extern s8 gShopOpenStep;
extern NJS_TEXLIST gMenuTextTexList;
extern TexName gMenuTextTexNames[];
extern u8 *gMenuPartyChanges;
extern u8 *gMovingWindows;
extern u8 *gShopCards;
extern u8 *gMenuItemLists;
extern u8 *gShopWorkBlock;

/* the steps of opening the shop, one a frame; true when it is open */
s32 ShopOpenStep(void) {
    s32 i;
    u8 *p;

    switch (gShopOpenStep) {
    case 2:
        MenuFreeTextures(0x10);
        gMenuFrame = 0;
        MenuBuildPartyOrder();
        TextFill(gTextWork, 0, 0x20000);
        for (i = 0; i < 2; i++) {
            njSetTexturePath(gTextTexInfo + i * 0x2C, gTextWork, 0x8902, 0x200, 0x20);
            njSetTextureNameFn(&gMenuTextTexNames[i], gTextTexInfo + i * 0x2C, 0x89100000 + i, 0x40800000);
        }
        for (i = 0; i < 10; i++) {
            njSetTexturePath(gTextTexInfo + (i + 2) * 0x2C, gTextWork, 0x8902, 0x100, 0x20);
            njSetTextureNameFn(&gMenuTextTexNames[i + 2], gTextTexInfo + (i + 2) * 0x2C, 0x89100002 + i, 0x40800000);
        }
        for (i = 0; i < 9; i++) {
            njSetTexturePath(gTextTexInfo + (i + 12) * 0x2C, gTextWork, 0x8902, 0x80, 0x20);
            njSetTextureNameFn(&gMenuTextTexNames[i + 12], gTextTexInfo + (i + 12) * 0x2C, 0x8910000C + i, 0x40800000);
        }
        for (i = 0; i < 7; i++) {
            njSetTexturePath(gTextTexInfo + (i + 21) * 0x2C, gTextWork, 0x8902, 0x40, 0x20);
            njSetTextureNameFn(&gMenuTextTexNames[i + 21], gTextTexInfo + (i + 21) * 0x2C, 0x89100015 + i, 0x40800000);
        }
        gMenuTextTexList.textures = gMenuTextTexNames;
        gMenuTextTexList.count = 0x1C;
        MenuLoadTexture(&gMenuTextTexList);
        gShopOpenStep += 1;
        break;
    case 3:
        MenuBackgroundInit(1);
        MenuLoadFaceTextures(1);
        gShopOpenStep++;
        break;
    case 4:
        gShopWorkBlock = FieldHeapAlloc(0x1680);
        sysMemset(gShopWorkBlock, 0, 0x1680);
        sysMemset(&gShopCursor, 0, 0x30);
        p = gShopWorkBlock;
        gMenuItemLists = p;
        p += 0x1400;
        gMenuPartyChanges = p;
        p += 0xE0;
        gMovingWindows = p;
        p += 0x140;
        gShopCards = p;
        gShopOpenStep++;
        break;
    case 5:
        ShopCardsPreset(0);
        ShopWindowsPreset(0);
    case 0:
    case 1:
        gShopOpenStep++;
        break;
    }
    if (gShopOpenStep == 6) {
        gShopOpenStep = 0;
        return 1;
    }
    return 0;
}
