/* Score 140: the shop's buying and selling, a state machine. Same size; only
 * the order of two argument moves in one call differs. */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 press;
} Pad;

typedef struct {
    u8 pad0[0x6C];
} Member;

typedef struct {
    s32 tab;
    s32 asked;
    s32 unk8;
    s32 unkC;
    s32 group;
    s32 item;
    s32 yes;
    s32 who;
    s32 sellGroup;
    s32 sellItem;
    s32 sellYes;
} Shop;

extern Shop gShopCursor;
extern s32 gMenuItemListCounts[];
extern s32 *gMenuItemLists;
extern s32 gShopListTop;
extern s32 D_00238970;
extern s32 D_00238974;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u8 gMenuTextTexList[];
extern s32 gShopScreen;
extern Member *gMembers;
extern Pad *gFieldPad;
extern u8 gFieldShopOpen;
extern void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
extern void func_001A3E50(s32 flag);
extern void MenuDrawItemName(s32 item, s32 page);
extern void MenuDrawItemDescription(s32 item, s32 page);
extern void MenuTutorialFilterInput(void);
extern void ShopBuildSellLists(void);
extern void ShopSetupText(s32 screen);
extern void ShopWindowsPreset(u32 preset);
extern void ShopCardsPreset(u32 preset);
extern void ShopDrawItemNames(s32 first, s32 group);
extern s32 ShopBuy(s32 shop, s32 slot, s32 ask, s32 number);
extern s32 ShopSell(s32 id, s32 all, s32 check);
extern s32 ItemCanMemberUse(s32 who, s32 item);
extern s32 MemberEquip(Member *member, s8 slot, s32 item, s32 mode);
extern void MsgPlaySound(s32 id);

void ShopInput(void) {
    s32 tab;
    s32 asked;
    s32 yes;
    s32 who;
    s32 sellYes;
    s32 group;
    s32 item;
    s32 wear;
    s32 sellGroup;
    s32 sellItem;
    s32 id;
    Member *member;
    tab = gShopCursor.tab;
    asked = gShopCursor.asked;
    who = gShopCursor.who;
    id = gMenuMembers[gShopCursor.who];
    member = gMembers;
    member += id;
    group = gShopCursor.group;
    item = gShopCursor.item;
    yes = gShopCursor.yes;
    sellGroup = gShopCursor.sellGroup;
    sellItem = gShopCursor.sellItem;
    sellYes = gShopCursor.sellYes;
    MenuTutorialFilterInput();
    switch (gShopScreen) {
        case 0xA000:
            if (gFieldPad->press & 4) {
            gShopListTop = 0;
            sellItem = 0;
            item = 0;
            switch (tab) {
                case 0:
                    MsgPlaySound(2);
                    item = 0;
                    gShopScreen = 0xA100;
                    break;
                case 1:
                    MsgPlaySound(2);
                    gShopScreen = 0xA200;
                    break;
                case 2:
                    MsgPlaySound(2);
                    gFieldShopOpen = 3;
                    func_001A3E50(1);
                    ShopCardsPreset(0x11);
                    ShopWindowsPreset(0x11);
                    break;
            }
            if ((gShopScreen != 0xA000) || (gFieldShopOpen != 3)) {
                ShopSetupText(gShopScreen);
            }
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gFieldShopOpen = 3;
            func_001A3E50(1);
            ShopCardsPreset(0x11);
            ShopWindowsPreset(0x11);
        } else {
            if (gFieldPad->press & 0x20) {
                tab++;
            }
            if (gFieldPad->press & 0x10) {
                tab--;
            }
            if (tab < 0) {
                tab = 2;
            }
            if (tab >= 3) {
                tab = 0;
            }
            if (gFieldPad->press & 0x30) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA100:
            if (gFieldPad->press & 4) {
            if (group == 5) {
                MsgPlaySound(3);
                gShopScreen = 0xA000;
                ShopSetupText(0xA000);
            } else
                if (gMenuItemListCounts[group] != 0) {
                MsgPlaySound(2);
                gShopScreen = 0xA110;
                ShopSetupText(0xA110);
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA000;
            ShopSetupText(0xA000);
        } else
            if (gFieldPad->press & 0x30) {
            MsgPlaySound(1);
            if (gFieldPad->press & 0x20) {
                group++;
                while ((gMenuItemListCounts[group] == 0) && (group < 5)) {
                    group++;
                }
                gShopListTop = 0;
                if (group >= 6) {
                    group = 0;
                }
                item = 0;
                ShopDrawItemNames(0, group);
            } else
                if (gFieldPad->press & 0x10) {
                group--;
                while ((gMenuItemListCounts[group] == 0) && (group >= 0)) {
                    group--;
                }
                gShopListTop = 0;
                if (group < 0) {
                    group = 5;
                }
                item = 0;
                ShopDrawItemNames(0, group);
            }
        }
            break;
        case 0xA110:
            if (gFieldPad->press & 4) {
            s32 r = ShopBuy(group, item, 1, 1);
            yes = 0;
            if (r != (-1)) {
                MsgPlaySound(2);
                gShopScreen = 0xA120;
                ShopSetupText(0xA120);
                ShopCardsPreset(0x20);
                ShopWindowsPreset(0x20);
            } else {
                MsgPlaySound(4);
            }
            gFieldPad->press = 0;
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA100;
            ShopSetupText(0xA100);
            gFieldPad->press = 0;
        } else
            if (gFieldPad->press & 0x20) {
            item++;
        } else
            if (gFieldPad->press & 0x10) {
            item--;
        } else
            if (gFieldPad->press & 0x80) {
            if (gMenuItemListCounts[group] >= 7) {
                gShopListTop = 6;
                item = 6;
                ShopDrawItemNames(6, group);
            }
        } else
            if (gFieldPad->press & 0x40) {
            gShopListTop = 0;
            ShopDrawItemNames(0, group);
            do {
                item = 0;
            }
            while (0);
}
            if (item < 0) {
            item = 0;
        }
            if (item >= gMenuItemListCounts[group]) {
            item = gMenuItemListCounts[group] - 1;
        }
            if (item >= (gShopListTop + 6)) {
            gShopListTop = item - 5;
            ShopDrawItemNames(item - 5, group);
        }
            if (item < gShopListTop) {
            gShopListTop = item;
            ShopDrawItemNames(item, group);
        }
            if (gFieldPad->press & 0xF0) {
            if (item != gShopCursor.item) {
                MsgPlaySound(1);
                MenuDrawItemName(gMenuItemLists[(group << 8) + item], 9);
                MenuDrawItemDescription(gMenuItemLists[(group << 8) + item], 0);
            } else {
                MsgPlaySound(4);
            }
        }
            break;
        case 0xA120:
            if (asked != 0) {
            if (gFieldPad->press & 6) {
                MsgPlaySound(2);
                asked = 0;
                gShopScreen = 0xA110;
                yes = 0;
                ShopSetupText(0xA110);
                ShopCardsPreset(0x21);
                ShopWindowsPreset(0x21);
            }
        } else
            if (gFieldPad->press & 4) {
            if (((u32) group) < 2) {
                if (yes != 0) {
                    if (ShopBuy(group, item, 0, 1) != (-1)) {
                        asked = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, group);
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
                if (yes != 0) {
                    if (ShopBuy(group, item, 0, 5) != (-1)) {
                        asked = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, group);
                    } else {
                        MsgPlaySound(4);
                    }
                } else {
                    if (ShopBuy(group, item, 0, 1) != (-1)) {
                        asked = 1;
                        MsgPlaySound(0xB);
                        ShopDrawItemNames(gShopListTop, group);
                    } else {
                        MsgPlaySound(4);
                    }
                }
            }
            if (asked != 0) {
                TextDrawSjisProportional(D_00238970, gMenuTextTexList, 0xA, 0x100);
            }
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            yes = 0;
            gShopScreen = 0xA110;
            ShopSetupText(0xA110);
            ShopCardsPreset(0x21);
            ShopWindowsPreset(0x21);
        } else
            if (gFieldPad->press & 0x30) {
            yes ^= 1;
            MsgPlaySound(1);
        }
            break;
        case 0xA130:
            if (asked != 0) {
            if (gFieldPad->press & 6) {
                MsgPlaySound(2);
                asked = 0;
                gShopScreen = 0xA110;
                ShopSetupText(0xA110);
                ShopCardsPreset(0x32);
                ShopWindowsPreset(0x32);
            }
        } else
            if (gFieldPad->press & 4) {
            if (ItemCanMemberUse(id, gMenuItemLists[(group << 8) + item]) != 0) {
                if (ShopBuy(group, item, 0, 1) != (-1)) {
                    asked = 1;
                    MsgPlaySound(0xB);
                    ShopDrawItemNames(gShopListTop, group);
                    MemberEquip(member, -1, *((s16 *) (&gMenuItemLists[(group << 8) + item])), 1);
                    TextDrawSjisProportional(D_00238970, gMenuTextTexList, 0xA, 0x100);
                } else {
                    MsgPlaySound(4);
                }
            } else {
                TextDrawSjisProportional(D_00238974, gMenuTextTexList, 0xA, 0x100);
                asked = 2;
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA120;
            ShopSetupText(0xA120);
            ShopCardsPreset(0x31);
            ShopWindowsPreset(0x31);
        } else {
            if (gFieldPad->press & 0x40) {
                who--;
            }
            if (gFieldPad->press & 0x80) {
                who++;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (gFieldPad->press & 0xC0) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA200:
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA000;
            ShopSetupText(0xA000);
        } else
            if (gFieldPad->press & 4) {
            if (sellGroup != 5)
                if (gMenuItemListCounts[sellGroup] != 0) {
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
            if (gFieldPad->press & 0x20) {
                sellGroup++;
                gShopListTop = 0;
                if (sellGroup >= 6) {
                    sellGroup = 0;
                }
                sellItem = 0;
                ShopDrawItemNames(0, sellGroup);
            } else
                if (gFieldPad->press & 0x10) {
                sellGroup--;
                gShopListTop = 0;
                if (sellGroup < 0) {
                    sellGroup = 5;
                }
                sellItem = 0;
                ShopDrawItemNames(0, sellGroup);
            }
            if (gFieldPad->press & 0x30) {
                MsgPlaySound(1);
            }
        }
            break;
        case 0xA210:
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            gShopScreen = 0xA200;
            ShopSetupText(0xA200);
        } else
            if (gFieldPad->press & 4) {
            if (ShopSell(gMenuItemLists[(sellGroup << 8) + sellItem], 1, 0) != (-1)) {
                gShopScreen = 0xA220;
                ShopSetupText(0xA220);
                MsgPlaySound(2);
                ShopCardsPreset(0x20);
                ShopWindowsPreset(0x20);
            } else {
                MsgPlaySound(4);
            }
        } else {
            if (gFieldPad->press & 0x20) {
                sellItem++;
            }
            if (gFieldPad->press & 0x10) {
                sellItem--;
            }
        }
            if (sellItem < 0) {
            sellItem = 0;
        }
            if (sellItem >= gMenuItemListCounts[sellGroup]) {
            sellItem = gMenuItemListCounts[sellGroup] - 1;
        }
            if (sellItem >= (gShopListTop + 6)) {
            gShopListTop++;
            ShopDrawItemNames(gShopListTop, sellGroup);
        }
            if (sellItem < gShopListTop) {
            gShopListTop--;
            ShopDrawItemNames(gShopListTop, sellGroup);
        }
            if (gFieldPad->press & 0x80) {
sellItem += 6;
if (gMenuItemListCounts[sellGroup] < 7) {
sellItem = 0;
} else if (sellItem >= (gMenuItemListCounts[sellGroup] - 6)) {
sellItem = gMenuItemListCounts[sellGroup] - 6;
}
            gShopListTop = sellItem;
            ShopDrawItemNames(sellItem, sellGroup);
        }
            if (gFieldPad->press & 0x40) {
            sellItem -= 6;
            if (sellItem < 0) {
                sellItem = 0;
            }
            gShopListTop = sellItem;
            ShopDrawItemNames(sellItem, sellGroup);
        }
            if (gFieldPad->press & 0xF0) {
            if (sellItem != gShopCursor.sellItem) {
                MsgPlaySound(1);
                MenuDrawItemName(gMenuItemLists[(sellGroup << 8) + sellItem], 9);
                MenuDrawItemDescription(gMenuItemLists[(sellGroup << 8) + sellItem], 0);
            } else {
                MsgPlaySound(4);
            }
        }
            break;
        case 0xA220:
            if (asked != 0) {
            if (gFieldPad->press & 6) {
                MsgPlaySound(2);
                asked = 0;
                if (sellItem >= gMenuItemListCounts[sellGroup]) {
                    if (gMenuItemListCounts[sellGroup] == 0) {
                        do {
                            sellGroup++;
                            if (sellGroup >= 6) {
                                sellGroup = 0;
                            }
                        }
                        while (gMenuItemListCounts[sellGroup] == 0);
                        gShopScreen = 0xA200;
                        sellItem = 0;
                        ShopSetupText(0xA200);
                        gShopListTop = 0;
                        ShopDrawItemNames(0, sellGroup);
                        ShopCardsPreset(0x21);
                        ShopWindowsPreset(0x21);
                    }
                } else {
                    gShopScreen = 0xA210;
                    ShopCardsPreset(0x21);
                    sellYes = 0;
                    ShopWindowsPreset(0x21);
                }
            }
        } else
            if (gFieldPad->press & 4) {
            s32 r;
            if (sellYes == 0) {
                r = ShopSell(gMenuItemLists[(sellGroup << 8) + sellItem], 0, 0);
            } else {
                r = ShopSell(gMenuItemLists[(sellGroup << 8) + sellItem], 0, 1);
            }
            if (r != (-1)) {
                TextDrawSjisProportional(D_00238970, gMenuTextTexList, 0xA, 0x100);
                asked = 1;
                ShopBuildSellLists();
                MsgPlaySound(0xB);
            } else {
                MsgPlaySound(4);
            }
            if (sellItem < 0) {
                sellItem = 0;
            }
            if (sellItem >= gMenuItemListCounts[sellGroup]) {
                if (gMenuItemListCounts[sellGroup] == 0) {
                    break;
                }
                sellItem = gMenuItemListCounts[sellGroup] - 1;
            }
            if ((gShopListTop + 6) < sellItem) {
                gShopListTop++;
                ShopDrawItemNames(gShopListTop, sellGroup);
            }
            if (sellItem < gShopListTop) {
                gShopListTop--;
                ShopDrawItemNames(gShopListTop, sellGroup);
            }
            if (gMenuItemListCounts[sellGroup] < (gShopListTop + 6)) {
                if (gShopListTop != 0) {
                    gShopListTop--;
                }
                ShopDrawItemNames(gShopListTop, sellGroup);
            }
            ShopDrawItemNames(gShopListTop, sellGroup);
            MenuDrawItemName(gMenuItemLists[(sellGroup << 8) + sellItem], 9);
            MenuDrawItemDescription(gMenuItemLists[(sellGroup << 8) + sellItem], 0);
        } else
            if (gFieldPad->press & 2) {
            MsgPlaySound(3);
            sellYes = 0;
            gShopScreen = 0xA210;
            ShopSetupText(0xA210);
            ShopCardsPreset(0x21);
            ShopWindowsPreset(0x21);
        } else
            if (gFieldPad->press & 0x30) {
            MsgPlaySound(1);
            sellYes ^= 1;
        }
            break;
    }
    gShopCursor.tab = tab;
    gShopCursor.asked = asked;
    gShopCursor.group = group;
    gShopCursor.item = item;
    gShopCursor.yes = yes;
    gShopCursor.who = who;
    gShopCursor.sellGroup = sellGroup;
    gShopCursor.sellItem = sellItem;
    gShopCursor.sellYes = sellYes;
}
