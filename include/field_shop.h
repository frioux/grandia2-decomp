#ifndef FIELD_SHOP_H
#define FIELD_SHOP_H

/* where the player is in the shop screen, at 0x246BC8 */
typedef struct {
    s32 line;
    s32 busy; /* no description of the chosen item while set */
    s32 unk8;
    s32 unkC;
    s32 category; /* buying: the list shown, 5 for none */
    s32 selected;
    s32 multiple; /* costs five times the price */
    s32 unk1C;
    s32 sellCategory;
    s32 sellSelected;
    s32 stack; /* selling all of a stack */
} ShopState;

extern ShopState gShopCursor;
extern s32 gMenuItemListCounts[5]; /* how many items each list holds */

#endif
