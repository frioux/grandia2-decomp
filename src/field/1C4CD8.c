#include "common.h"

extern void ShopDrawMemberCards();
extern void ShopDrawTotals();
extern void ShopDrawMenuChoices(s32);
extern void ShopDrawBuyList(void *, s32);
extern s32 gShopBuyMenuLine;
extern void ShopDrawConfirm(s32);
extern s32 ShopDrawPriceLine();
extern s32 gShopCursor;

void ShopDrawBuyPage(s32 arg0) {
    u8 sp[32];
    s32 temp_s0;
    temp_s0 = gShopBuyMenuLine;
    ShopDrawTotals();
    ShopDrawMenuChoices(temp_s0);
    ShopDrawMemberCards();
    if (arg0 != 0) {
        ShopDrawBuyList(sp, 1);
        return;
    }
    ShopDrawBuyList(sp, 0);
}

s32 ShopDrawBuyAmountPage(void) {
    s32 *new_var;
    u8 sp[32];
    s32 temp_s0;
    s32 temp_s1;
    new_var = &gShopCursor;
    temp_s1 = ((u8 *) new_var) + 0x10;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) new_var) + 0x18));
    ShopDrawTotals();
    ShopDrawMemberCards();
    ShopDrawBuyList(sp, 1);
    ShopDrawMenuChoices(temp_s0);
    if (((!temp_s1) && (!temp_s1)) && (!temp_s1)) {
    }
    ShopDrawConfirm(temp_s1);
    return ShopDrawPriceLine();
}
