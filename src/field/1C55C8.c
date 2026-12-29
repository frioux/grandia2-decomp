#include "common.h"
#include "slots.h"

extern void ShopDrawMemberCards();
extern void ShopDrawTotals();
extern void ShopDrawMenuChoices(s32);
extern void ShopDrawSellList(void *, s32);
extern s32 gShopSellMenuLine;
extern void ShopDrawConfirm(s32);
extern s32 ShopDrawPriceLine();
extern s32 gShopCursor;

void ShopDrawSellPage(s32 arg0) {
    u8 sp[32];
    s32 temp_s1;
    temp_s1 = gShopSellMenuLine;
    ShopDrawTotals();
    ShopDrawMemberCards();
    if (arg0 != 0) {
        ShopDrawSellList(sp, 1);
    } else {
        ShopDrawSellList(sp, 0);
    }
    ShopDrawMenuChoices(temp_s1);
}

s32 ShopDrawSellConfirmPage(void) {
    u8 sp[32];
    unsigned int temp_s0;
    u8 *new_var;
    s32 temp_s1;
    new_var = (u8 *) (&gShopCursor);
    temp_s1 = new_var + 0x20;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) (&gShopCursor)) + 0x28));
    ShopDrawTotals();
    ShopDrawMemberCards();
    ShopDrawSellList(sp, 1);
    ShopDrawMenuChoices(temp_s0);
    ShopDrawConfirm(temp_s1);
    return ShopDrawPriceLine();
}

typedef struct {
    u16 flags;
    u16 unk2;
    u32 money;
    u8 pad8[0x1C];
    s8 count[0x654];
} Pack1C5698;

typedef struct {
    u8 pad0[0x40];
    s32 price;
    u8 pad44[0xC];
} Item1C5698;

extern Pack1C5698 *gSaveData;
extern Item1C5698 *gItemTable;
extern s32 *gMenuItemLists;
extern Pack1C5698 *gMenuPartyChanges;

/* buy a number of a shop's item, or only ask how many the party has */
s32 ShopBuy(s32 shop, s32 slot, s32 ask, s32 number) {
    Pack1C5698 copy;
    Pack1C5698 *pack = gSaveData;
    Item1C5698 *items = gItemTable;
    u32 cost;
    s32 index;

    (*(s32 (**)(Pack1C5698 *, Pack1C5698 *, s32))memcpySlot)(&copy, pack, sizeof(Pack1C5698));
    index = (shop << 8) + slot;
    items += gMenuItemLists[index];
    cost = items->price * number;
    if (pack->money < cost || copy.count[gMenuItemLists[index]] + number >= 100) {
        return -1;
    }
    if (ask == 0) {
        gMenuPartyChanges->money -= cost;
        pack->count[gMenuItemLists[index]] += number;
        gMenuPartyChanges->flags |= 0x80;
    }
    return pack->count[gMenuItemLists[index]];
}
