/* Shop: drawing the sell pages, and buying and selling. */
#include "common.h"
#include "slots.h"
#include "field_item.h"
#include "field_menu.h"
#include "field_save.h"
#include "field_shop.h"

extern void ShopDrawMemberCards();
extern void ShopDrawTotals();
extern void ShopDrawMenuChoices(s32);
extern void ShopDrawSellList(void *, s32);
extern s32 gShopSellMenuLine;
extern void ShopDrawConfirm(s32);
extern s32 ShopDrawPriceLine();
extern s32 *gMenuItemLists; /* five lists of 0x100 item numbers */
extern ItemRecord *gItemTable;

/* the sell page; with `chosen`, with a kind of item picked */
void ShopDrawSellPage(s32 chosen) {
    u8 sp[32];
    s32 line = gShopSellMenuLine;

    ShopDrawTotals();
    ShopDrawMemberCards();
    if (chosen != 0) {
        ShopDrawSellList(sp, 1);
    } else {
        ShopDrawSellList(sp, 0);
    }
    ShopDrawMenuChoices(line);
}

s32 ShopDrawSellConfirmPage(void) {
    u8 sp[32];
    s32 category = gShopCursor.sellCategory;
    s32 stack = gShopCursor.stack;

    ShopDrawTotals();
    ShopDrawMemberCards();
    ShopDrawSellList(sp, 1);
    ShopDrawMenuChoices(category);
    ShopDrawConfirm(stack);
    return ShopDrawPriceLine();
}

/* buy a number of a shop's item, or only ask how many the party has */
s32 ShopBuy(s32 shop, s32 slot, s32 ask, s32 number) {
    SaveStatus copy;
    SaveStatus *pack = gSaveData;
    ItemRecord *items = gItemTable;
    u32 cost;
    s32 index;

    (*(s32 (**)(SaveStatus *, SaveStatus *, s32))memcpySlot)(&copy, pack, sizeof(SaveStatus));
    index = (shop << 8) + slot;
    items += gMenuItemLists[index];
    cost = items->gold * number;
    if (pack->gold < cost || copy.itemCount[gMenuItemLists[index]] + number >= 100) {
        return -1;
    }
    if (ask == 0) {
        gMenuPartyChanges->gold -= cost;
        pack->itemCount[gMenuItemLists[index]] += number;
        gMenuPartyChanges->flags |= 0x80;
    }
    return pack->itemCount[gMenuItemLists[index]];
}

/* sells one of an item, or with `stack` all that are held; `ask` only checks
 * that the money can be taken */
s32 ShopSell(s32 id, s32 ask, s32 stack) {
    SaveStatus *pack = gSaveData;
    ItemRecord *item = gItemTable;
    s32 money;

    if (id == 0) {
        return -1;
    }
    item += id;
    money = pack->gold;
    if (money > 9999998) {
        return -1;
    }
    if (money + ((u32) item->gold >> 1) > 9999999) {
        return -1;
    }
    if (pack->itemCount[id] == 0) {
        return -1;
    }
    if (stack != 0) {
        if (((u32) item->gold >> 1) * pack->itemCount[id] + money > 9999999) {
            return -1;
        }
    }
    if (ask == 0) {
        if (stack != 0) {
            gMenuPartyChanges->gold += ((u32) item->gold * pack->itemCount[id]) >> 1;
            pack->itemCount[id] = 0;
        } else {
            gMenuPartyChanges->gold += (u32) item->gold >> 1;
            pack->itemCount[id]--;
        }
        gMenuPartyChanges->flags |= 0x80;
    }
    return 0;
}
