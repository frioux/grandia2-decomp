#ifndef FIELD_SHOP_H
#define FIELD_SHOP_H

#include "common.h"

/* where the player is in the shop screen, at 0x246BC8 */
typedef struct {
    s32 line;
    s32 busy; /* no description of the chosen item while set */
    s32 unk8;
    s32 unkC;
    s32 category; /* buying: the list shown, 5 for none */
    s32 selected;
    s32 multiple; /* costs five times the price */
    s32 who; /* the member shown when buying equipment */
    s32 sellCategory;
    s32 sellSelected;
    s32 stack; /* selling all of a stack */
} ShopState;

extern ShopState gShopCursor;
extern s32 gMenuItemListCounts[5]; /* how many items each list holds */

/* the card of a party member shown along the bottom of the shop */
typedef struct {
    s8 state;
    s8 index;
    s8 frames; /* of the slide under way */
    u8 unk3[0x5];
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
} ShopCard;

extern ShopCard *gShopCards; /* four */

/* what each of a shop's lists stocks, in the shop's file */
typedef struct {
    u8 unk0[0xC];
    u16 stock[16][16];
} ShopStock;

#endif
