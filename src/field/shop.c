/* The shops: opening and closing one, its input, its lists and its text. */
#include "common.h"
#include "field_draw.h"
#include "field_shop.h"
#include "field_item.h"
#include "field_member.h"
#include "field_pad.h"
#include "field_save.h"
#include "slots.h"
#include "field_text.h"

#define njSetTexturePath (*(void (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)
#define njSetTextureNameFn (*(void (**)(TexName *, void *, u32, u32))njSetTextureNameSlot)
#define sysMemset ((void *(*)(void *, s32, s32))*(s32 *)memsetSlot)

typedef struct {
    void *addr;
    u32 attr;
    u32 data;
} TexName;

struct NJS_TEXLIST {
    TexName *textures;
    u32 count;
};

/* the file of the shop the player is in: the names of its lists, or what each stocks */
typedef struct {
    u8 unk0[0x2];
    u8 lists;
    u8 unk3;
    u8 names[5][0x20];
} ShopNames;


extern void *FieldHeapAlloc(s32 size);
extern void TextFill(void *file, s32 offset, s32 size);
extern void MenuFreeTextures(s32 arg);
extern s32 MenuLoadTexture(NJS_TEXLIST *list);
extern void MenuLoadFaceTextures(s32 arg);
extern void MenuBuildPartyOrder(void);
extern void MenuBackgroundInit(s32 arg);
extern void ShopWindowsPreset(u32 preset);
extern void ShopCardsPreset(u32 preset);
extern u8 gFieldShopOpen; /* 1 opening, 2 open, 3 closing */
extern volatile s32 gMenuFrame;
extern NJS_TEXLIST gMenuTextTexList;
extern s32 *gMenuItemLists; /* five lists of 0x100 item numbers */
extern u8 *gShopWorkBlock;
extern u8 *gTextWork;
extern u8 *gTextTexInfo;
extern s8 gShopOpenStep;
extern TexName gMenuTextTexNames[];
extern u8 *gMenuPartyChanges;
extern u8 *gMovingWindows;
extern void MenuSetupStatusLabels();
extern void MenuScreenFade(s32);
extern void MenuApplyPartyChanges(s32);
extern void FieldHeapFree();
extern s32 gShopScreen;
extern s32 gShopListTop;
extern s32 gShopBoughtText;
extern s32 gShopCannotUseText;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern void TextDrawSjisProportional(s32 text, void *list, s32 line, s32 flags);
extern void MenuDrawItemName(s32 item, s32 page);
extern void MenuDrawItemDescription(s32 item, s32 page);
extern void MenuTutorialFilterInput(void);
extern void ShopDrawItemNames(s32 first, s32 group);
extern s32 ShopBuy(s32 shop, s32 slot, s32 ask, s32 number);
extern s32 ShopSell(s32 id, s32 all, s32 check);
extern s32 ItemCanMemberUse(s32 who, s32 item);
extern s32 MemberEquip(SaveMember *member, s8 slot, s32 item, s32 mode);
extern void MsgPlaySound(s32 id);
extern void FadeGet(f32 *a, f32 *b);
extern void FldMoveCmdGlobalUpdate(void);
extern void ScreenFadeDrawAll(void);
extern void ShopDrawTopPage(void);
extern void ShopDrawBuyPage(s32 arg0);
extern void ShopDrawBuyAmountPage(void);
extern void ShopDrawBuyEquipPage(void);
extern void ShopDrawSellPage(s32 arg0);
extern void ShopDrawSellConfirmPage(void);
extern void MenuBackgroundDraw(void);
extern ItemRecord *gItemTable;
extern s32 gMenuStrings[];
extern s32 gShopSellTexts[];
extern s32 gShopSellConfirmTexts[];
extern u8 *gShopData;
extern void TextDrawSjis(s32 file, void *list, s32 page, s32 size);

void ShopBuildSellLists(void);
void ShopSetupText(s32 screen);

u8 ShopIsOpen(void) {
    return gFieldShopOpen;
}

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
        gMenuItemLists = (s32 *) p;
        p += 0x1400;
        gMenuPartyChanges = p;
        p += 0xE0;
        gMovingWindows = p;
        p += 0x140;
        gShopCards = (ShopCard *) p;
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

/* applies what was bought and worn, and frees the shop */
void ShopClose(void) {
    MenuApplyPartyChanges(1);
    MenuLoadFaceTextures(0);
    MenuScreenFade(0);
    MenuFreeTextures(1);
    MenuSetupStatusLabels();
    gShopScreen = -1;
    gFieldShopOpen = 0;
    FieldHeapFree(gShopWorkBlock);
}

/* the pad on whichever screen is up; 0xA1xx buy, 0xA2xx sell */
void ShopInput(void) {
    s32 line;
    s32 busy;
    s32 multiple;
    s32 who;
    s32 stack;
    s32 category;
    s32 selected;
    s32 wear;
    s32 sellCategory;
    s32 sellSelected;
    s32 id;
    SaveMember *member;
    line = gShopCursor.line;
    busy = gShopCursor.busy;
    who = gShopCursor.who;
    id = gMenuMembers[gShopCursor.who];
    member = gMembers;
    member += id;
    category = gShopCursor.category;
    selected = gShopCursor.selected;
    multiple = gShopCursor.multiple;
    sellCategory = gShopCursor.sellCategory;
    sellSelected = gShopCursor.sellSelected;
    stack = gShopCursor.stack;
    MenuTutorialFilterInput();
    switch (gShopScreen) {
        case 0xA000:
            if (gFieldPad->pressed & 4) {
            gShopListTop = 0;
            sellSelected = 0;
            selected = 0;
            switch (line) {
                case 0:
                    MsgPlaySound(2);
                    selected = 0;
                    gShopScreen = 0xA100;
                    break;
                case 1:
                    MsgPlaySound(2);
                    gShopScreen = 0xA200;
                    break;
                case 2:
                    MsgPlaySound(2);
                    gFieldShopOpen = 3;
                    MenuScreenFade(1);
                    ShopCardsPreset(0x11);
                    ShopWindowsPreset(0x11);
                    break;
            }
            if ((gShopScreen != 0xA000) || (gFieldShopOpen == 3)) {
                ShopSetupText(gShopScreen);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gFieldShopOpen = 3;
            MenuScreenFade(1);
            ShopCardsPreset(0x11);
            ShopWindowsPreset(0x11);
        } else {
            if (gFieldPad->pressed & 0x20) {
                line++;
            }
            if (gFieldPad->pressed & 0x10) {
                line--;
            }
            if (line < 0) {
                line = 2;
            }
            if (line >= 3) {
                line = 0;
            }
            if (gFieldPad->pressed & 0x30) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA100:
            if (gFieldPad->pressed & 4) {
            if (category == 5) {
                MsgPlaySound(3);
                gShopScreen = 0xA000;
                ShopSetupText(0xA000);
            } else
                if (gMenuItemListCounts[category] != 0) {
                MsgPlaySound(2);
                gShopScreen = 0xA110;
                ShopSetupText(0xA110);
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA000;
            ShopSetupText(0xA000);
        } else
            if (gFieldPad->pressed & 0x30) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & 0x20) {
                category++;
                while ((gMenuItemListCounts[category] == 0) && (category < 5)) {
                    category++;
                }
                gShopListTop = 0;
                if (category >= 6) {
                    category = 0;
                }
                selected = 0;
                ShopDrawItemNames(0, category);
            } else
                if (gFieldPad->pressed & 0x10) {
                category--;
                while ((gMenuItemListCounts[category] == 0) && (category >= 0)) {
                    category--;
                }
                gShopListTop = 0;
                if (category < 0) {
                    category = 5;
                }
                do {
                    selected = 0; /* matching quirk */
                } while (0);
                ShopDrawItemNames(0, category);
            }
        }
            break;
        case 0xA110:
            if (gFieldPad->pressed & 4) {
            s32 r = ShopBuy(category, selected, 1, 1);
            multiple = 0;
            if (r != (-1)) {
                MsgPlaySound(2);
                gShopScreen = 0xA120;
                ShopSetupText(0xA120);
                ShopCardsPreset(0x20);
                ShopWindowsPreset(0x20);
            } else {
                MsgPlaySound(4);
            }
            gFieldPad->pressed = 0;
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA100;
            ShopSetupText(0xA100);
            gFieldPad->pressed = 0;
        } else
            if (gFieldPad->pressed & 0x20) {
            selected++;
        } else
            if (gFieldPad->pressed & 0x10) {
            selected--;
        } else
            if (gFieldPad->pressed & 0x80) {
            if (gMenuItemListCounts[category] >= 7) {
                gShopListTop = 6;
                selected = 6;
                ShopDrawItemNames(6, category);
            }
        } else
            if (gFieldPad->pressed & 0x40) {
            gShopListTop = 0;
            selected = 0;
            ShopDrawItemNames(0, category);
}
            if (selected < 0) {
            selected = 0;
        }
            if (selected >= gMenuItemListCounts[category]) {
            selected = gMenuItemListCounts[category] - 1;
        }
            if (selected >= (gShopListTop + 6)) {
            gShopListTop = selected - 5;
            ShopDrawItemNames(selected - 5, category);
        }
            if (selected < gShopListTop) {
            gShopListTop = selected;
            ShopDrawItemNames(selected, category);
        }
            if (gFieldPad->pressed & 0xF0) {
            if (selected != gShopCursor.selected) {
                MsgPlaySound(1);
                MenuDrawItemName(gMenuItemLists[(category << 8) + selected], 9);
                MenuDrawItemDescription(gMenuItemLists[(category << 8) + selected], 0);
            } else {
                MsgPlaySound(4);
            }
        }
            break;
        case 0xA120:
            if (busy != 0) {
            if (gFieldPad->pressed & 6) {
                MsgPlaySound(2);
                busy = 0;
                gShopScreen = 0xA110;
                multiple = 0;
                ShopSetupText(0xA110);
                ShopCardsPreset(0x21);
                ShopWindowsPreset(0x21);
            }
        } else
            if (gFieldPad->pressed & 4) {
            if (((u32) category) < 2) {
                if (multiple != 0) {
                    if (ShopBuy(category, selected, 0, 1) != (-1)) {
                        busy = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, category);
                    } else {
                        MsgPlaySound(4);
                    }
                } else {
                    MsgPlaySound(2);
                    gShopScreen = 0xA130;
                    ShopSetupText(0xA130);
                    ShopCardsPreset(0x30);
                    ShopWindowsPreset(0x30);
                }
            } else {
                if (multiple != 0) {
                    if (ShopBuy(category, selected, 0, 5) != (-1)) {
                        busy = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, category);
                    } else {
                        MsgPlaySound(4);
                    }
                } else {
                    if (ShopBuy(category, selected, 0, 1) != (-1)) {
                        busy = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, category);
                    } else {
                        MsgPlaySound(4);
                    }
                }
            }
            if (busy != 0) {
                TextDrawSjisProportional(gShopBoughtText, &gMenuTextTexList, 0xA, 0x100);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            multiple = 0;
            gShopScreen = 0xA110;
            ShopSetupText(0xA110);
            ShopCardsPreset(0x21);
            ShopWindowsPreset(0x21);
        } else
            if (gFieldPad->pressed & 0x30) {
            multiple ^= 1;
            MsgPlaySound(1);
        }
            break;
        case 0xA130:
            if (busy != 0) {
            if (gFieldPad->pressed & 6) {
                MsgPlaySound(2);
                busy = 0;
                gShopScreen = 0xA110;
                ShopSetupText(0xA110);
                ShopCardsPreset(0x32);
                ShopWindowsPreset(0x32);
            }
        } else
            if (gFieldPad->pressed & 4) {
            if (ItemCanMemberUse(id, gMenuItemLists[(category << 8) + selected]) != 0) {
                if (ShopBuy(category, selected, 0, 1) != (-1)) {
                    busy = 1;
                    MsgPlaySound(0xB);
                    ShopDrawItemNames(gShopListTop, category);
                    MemberEquip(member, -1, *((s16 *) (&gMenuItemLists[(category << 8) + selected])), 1);
                    TextDrawSjisProportional(gShopBoughtText, &gMenuTextTexList, 0xA, 0x100);
                } else {
                    MsgPlaySound(4);
                }
            } else {
                TextDrawSjisProportional(gShopCannotUseText, &gMenuTextTexList, 0xA, 0x100);
                busy = 2;
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA120;
            ShopSetupText(0xA120);
            ShopCardsPreset(0x31);
            ShopWindowsPreset(0x31);
        } else {
            if (gFieldPad->pressed & 0x40) {
                who--;
            }
            if (gFieldPad->pressed & 0x80) {
                who++;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (gFieldPad->pressed & 0xC0) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA200:
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA000;
            ShopSetupText(0xA000);
        } else
            if (gFieldPad->pressed & 4) {
            if (sellCategory != 5)
                if (gMenuItemListCounts[sellCategory] != 0) {
                MsgPlaySound(2);
                gShopScreen = 0xA210;
            } else {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(3);
                gShopScreen = 0xA000;
            }
            ShopSetupText(gShopScreen);
        } else {
            if (gFieldPad->pressed & 0x20) {
                sellCategory++;
                gShopListTop = 0;
                if (sellCategory >= 6) {
                    sellCategory = 0;
                }
                sellSelected = 0;
                ShopDrawItemNames(0, sellCategory);
            } else
                if (gFieldPad->pressed & 0x10) {
                sellCategory--;
                gShopListTop = 0;
                if (sellCategory < 0) {
                    sellCategory = 5;
                }
                sellSelected = 0;
                ShopDrawItemNames(0, sellCategory);
            }
            if (gFieldPad->pressed & 0x30) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA210:
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA200;
            ShopSetupText(0xA200);
        } else
            if (gFieldPad->pressed & 4) {
            if (ShopSell(gMenuItemLists[(sellCategory << 8) + sellSelected], 1, 0) != (-1)) {
                gShopScreen = 0xA220;
                ShopSetupText(0xA220);
                MsgPlaySound(2);
                ShopCardsPreset(0x20);
                ShopWindowsPreset(0x20);
            } else {
                MsgPlaySound(4);
            }
        } else {
            if (gFieldPad->pressed & 0x20) {
                sellSelected++;
            }
            if (gFieldPad->pressed & 0x10) {
                sellSelected--;
            }
        }
            if (sellSelected < 0) {
            sellSelected = 0;
        }
            if (sellSelected >= gMenuItemListCounts[sellCategory]) {
            sellSelected = gMenuItemListCounts[sellCategory] - 1;
        }
            if (sellSelected >= (gShopListTop + 6)) {
            gShopListTop++;
            ShopDrawItemNames(gShopListTop, sellCategory);
        }
            if (sellSelected < gShopListTop) {
            gShopListTop--;
            ShopDrawItemNames(gShopListTop, sellCategory);
        }
            if (gFieldPad->pressed & 0x80) {
sellSelected += 6;
if (gMenuItemListCounts[sellCategory] < 7) {
sellSelected = 0;
} else if (sellSelected >= (gMenuItemListCounts[sellCategory] - 6)) {
sellSelected = gMenuItemListCounts[sellCategory] - 6;
}
            gShopListTop = sellSelected;
            ShopDrawItemNames(sellSelected, sellCategory);
        }
            if (gFieldPad->pressed & 0x40) {
            sellSelected -= 6;
            if (sellSelected < 0) {
                sellSelected = 0;
            }
            gShopListTop = sellSelected;
            ShopDrawItemNames(sellSelected, sellCategory);
        }
            if (gFieldPad->pressed & 0xF0) {
            if (sellSelected != gShopCursor.sellSelected) {
                MsgPlaySound(1);
                MenuDrawItemName(gMenuItemLists[(sellCategory << 8) + sellSelected], 9);
                MenuDrawItemDescription(gMenuItemLists[(sellCategory << 8) + sellSelected], 0);
            } else {
                MsgPlaySound(4);
            }
        }
            break;
        case 0xA220:
            if (busy != 0) {
            if (gFieldPad->pressed & 6) {
                MsgPlaySound(2);
                busy = 0;
                if (sellSelected >= gMenuItemListCounts[sellCategory]) {
                    if (gMenuItemListCounts[sellCategory] == 0) {
                        do {
                            sellCategory++;
                            if (sellCategory >= 6) {
                                sellCategory = 0;
                            }
                        }
                        while (gMenuItemListCounts[sellCategory] == 0);
                        gShopScreen = 0xA200;
                        sellSelected = 0;
                        ShopSetupText(0xA200);
                        gShopListTop = 0;
                        ShopDrawItemNames(0, sellCategory);
                        ShopCardsPreset(0x21);
                        ShopWindowsPreset(0x21);
                    }
                } else {
                    gShopScreen = 0xA210;
                    ShopCardsPreset(0x21);
                    stack = 0;
                    ShopWindowsPreset(0x21);
                }
            }
        } else
            if (gFieldPad->pressed & 4) {
            s32 r;
            if (stack == 0) {
                r = ShopSell(gMenuItemLists[(sellCategory << 8) + sellSelected], 0, 0);
            } else {
                r = ShopSell(gMenuItemLists[(sellCategory << 8) + sellSelected], 0, 1);
            }
            if (r != (-1)) {
                TextDrawSjisProportional(gShopBoughtText, &gMenuTextTexList, 0xA, 0x100);
                busy = 1;
                ShopBuildSellLists();
                MsgPlaySound(0xB);
            } else {
                MsgPlaySound(4);
            }
            if (sellSelected < 0) {
                sellSelected = 0;
            }
            if (sellSelected >= gMenuItemListCounts[sellCategory]) {
                if (gMenuItemListCounts[sellCategory] == 0) {
                    break;
                }
                sellSelected = gMenuItemListCounts[sellCategory] - 1;
            }
            if ((gShopListTop + 6) < sellSelected) {
                gShopListTop++;
                ShopDrawItemNames(gShopListTop, sellCategory);
            }
            if (sellSelected < gShopListTop) {
                gShopListTop--;
                ShopDrawItemNames(gShopListTop, sellCategory);
            }
            if (gMenuItemListCounts[sellCategory] < (gShopListTop + 6)) {
                if (gShopListTop != 0) {
                    gShopListTop--;
                }
                ShopDrawItemNames(gShopListTop, sellCategory);
            }
            ShopDrawItemNames(gShopListTop, sellCategory);
            MenuDrawItemName(gMenuItemLists[(sellCategory << 8) + sellSelected], 9);
            MenuDrawItemDescription(gMenuItemLists[(sellCategory << 8) + sellSelected], 0);
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            stack = 0;
            gShopScreen = 0xA210;
            ShopSetupText(0xA210);
            ShopCardsPreset(0x21);
            ShopWindowsPreset(0x21);
        } else
            if (gFieldPad->pressed & 0x30) {
            MsgPlaySound(1);
            stack ^= 1;
        }
            break;
    }
    gShopCursor.line = line;
    gShopCursor.busy = busy;
    gShopCursor.category = category;
    gShopCursor.selected = selected;
    gShopCursor.multiple = multiple;
    gShopCursor.who = who;
    gShopCursor.sellCategory = sellCategory;
    gShopCursor.sellSelected = sellSelected;
    gShopCursor.stack = stack;
}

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

/* sorts the items held into the five lists of the screen */
void ShopBuildSellLists(void) {
    SaveStatus *save;
    ItemRecord *item;
    s8 *count;
    s32 i;

    save = gSaveData;
    item = gItemTable;
    gMenuItemListCounts[4] = 0;
    gMenuItemListCounts[3] = 0;
    gMenuItemListCounts[2] = 0;
    gMenuItemListCounts[1] = 0;
    gMenuItemListCounts[0] = 0;
    sysMemset(gMenuItemLists, 0, 0x1400);
    count = save->itemCount;
    for (i = 0; i < 0x320; i++, item++) {
        if (count[i] != 0 && item->gold != 0 && i >= 0x65) {
            if (i < 0xC9) {
                gMenuItemLists[gMenuItemListCounts[0]++] = i;
            } else if (i < 0x12D) {
                gMenuItemLists[0x100 + gMenuItemListCounts[1]++] = i;
            } else if (i < 0x1F5) {
                gMenuItemLists[0x200 + gMenuItemListCounts[2]++] = i;
            } else if (i < 0x2BD) {
                gMenuItemLists[0x300 + gMenuItemListCounts[3]++] = i;
            } else if (item->type == 8) {
                gMenuItemLists[0x400 + gMenuItemListCounts[4]++] = i;
            }
        }
    }
}

/* draws into textures the words the screen the shop is opening needs */
void ShopSetupText(s32 screen) {
    TextRender render;
    s32 category = gShopCursor.category;
    s32 selected = gShopCursor.selected;
    s32 sellCategory = gShopCursor.sellCategory;
    s32 sellSelected = gShopCursor.sellSelected;
    u8 *shop = gShopData;
    s32 i;
    s32 j;

    TextDrawSjisProportional(gMenuStrings[1], &gMenuTextTexList, 0xD, 0x80);
    TextDrawSjisProportional(gMenuStrings[3], &gMenuTextTexList, 2, 0x100);
    TextDrawSjisProportional(gMenuStrings[4], &gMenuTextTexList, 0x1B, 0x40);
    switch (screen) {
    case 0xA000:
        TextDrawSjisProportional(gMenuStrings[0], &gMenuTextTexList, 0xC, 0x80);
        for (i = 0; i < 3; i++) {
            TextDrawSjisProportional(gMenuStrings[5 + i], &gMenuTextTexList, 0xF + i, 0x80);
        }
        TextDrawSjisProportional(gMenuStrings[8], &gMenuTextTexList, 0, 0x200);
        break;
    case 0xA100:
        TextDrawSjisProportional(gMenuStrings[5], &gMenuTextTexList, 0xC, 0x80);
        gShopCursor.multiple = 0;
        gMenuItemListCounts[0] = 0;
        gMenuItemListCounts[4] = 0;
        gMenuItemListCounts[3] = 0;
        gMenuItemListCounts[2] = 0;
        gMenuItemListCounts[1] = 0;
        sysMemset(gMenuItemLists, 0, 0x1400);
        for (i = 0; i < ((ShopNames *)shop)->lists; i++) {
            for (j = 0; j < 12; j++) {
                if (((ShopStock *)shop)->stock[i][j] != 0) {
                    switch (i) {
                    case 0:
                        gMenuItemLists[gMenuItemListCounts[0]++] = ((ShopStock *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 1:
                        gMenuItemLists[0x100 + gMenuItemListCounts[1]++] = ((ShopStock *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 2:
                        gMenuItemLists[0x200 + gMenuItemListCounts[2]++] = ((ShopStock *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 3:
                        gMenuItemLists[0x300 + gMenuItemListCounts[3]++] = ((ShopStock *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 4:
                        gMenuItemLists[0x400 + gMenuItemListCounts[4]++] = ((ShopStock *)shop)->stock[i][j] & 0x7FF;
                        break;
                    }
                }
            }
        }
        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            TextRenderSjisString(&render, 8);
        }
        TextDrawSjisProportional(gMenuStrings[9], &gMenuTextTexList, 0x14, 0x80);
        TextDrawSjisProportional(gMenuStrings[10], &gMenuTextTexList, 0, 0x200);
        ShopDrawItemNames(gShopListTop, category);
        break;
    case 0xA110:
        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            TextRenderSjisString(&render, 8);
        }
        ShopDrawItemNames(gShopListTop, category);
        MenuDrawItemName(gMenuItemLists[(category << 8) + selected], 9);
        MenuDrawItemDescription(gMenuItemLists[(category << 8) + selected], 0);
        break;
    case 0xA115:
    case 0xA120: {
        s32 first = (u32)category < 2;

        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            TextRenderSjisString(&render, 8);
        }
        if (first) {
            TextDrawSjisProportional(gMenuStrings[11], &gMenuTextTexList, 0x19, 0x40);
            TextDrawSjisProportional(gMenuStrings[5], &gMenuTextTexList, 0x1A, 0x40);
        } else {
            TextDrawSjisProportional(gMenuStrings[5], &gMenuTextTexList, 0x19, 0x40);
            TextDrawSjisProportional(gMenuStrings[18], &gMenuTextTexList, 0x1A, 0x40);
        }
        TextDrawSjisProportional(gMenuStrings[5], &gMenuTextTexList, 0xC, 0x80);
        break;
    }
    case 0xA130:
        TextDrawSjisProportional(gMenuStrings[11], &gMenuTextTexList, 0xC, 0x80);
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(gMenuStrings[12 + i], &gMenuTextTexList, 0xF + i, 0x80);
        }
        TextDrawSjisProportional(gMenuStrings[16], &gMenuTextTexList, 1, 0x200);
        TextDrawSjisProportional(gMenuStrings[17], &gMenuTextTexList, 0x15, 0x40);
        TextDrawSjisProportional(gMenuStrings[19], &gMenuTextTexList, 0xB, 0x100);
        break;
    case 0xA200:
        TextDrawSjisProportional(gMenuStrings[6], &gMenuTextTexList, 0xC, 0x80);
        ShopBuildSellLists();
        for (i = 0; i < 6; i++) {
            if (i == 0) {
                TextDrawSjis(gShopSellTexts[0], &gMenuTextTexList, 0xF, 0x80);
            } else {
                TextDrawSjisProportional(gShopSellTexts[i], &gMenuTextTexList, 0xF + i, 0x80);
            }
        }
        TextDrawSjisProportional(gShopSellTexts[6], &gMenuTextTexList, 0, 0x200);
        ShopDrawItemNames(gShopListTop, sellCategory);
        break;
    case 0xA210:
        ShopDrawItemNames(gShopListTop, sellCategory);
        MenuDrawItemName(gMenuItemLists[(sellCategory << 8) + sellSelected], 9);
        MenuDrawItemDescription(gMenuItemLists[(sellCategory << 8) + sellSelected], 0);
        break;
    case 0xA220:
        TextDrawSjisProportional(gShopSellConfirmTexts[0], &gMenuTextTexList, 0x19, 0x40);
        TextDrawSjisProportional(gShopSellConfirmTexts[1], &gMenuTextTexList, 0x1A, 0x40);
        break;
    }
}
