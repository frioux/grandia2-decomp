#include "common.h"
#include "field_draw.h"

typedef struct {
    s8 state;
    s8 index;
    s8 frames;
    u8 unk3[5];
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
} Card;

typedef struct {
    u8 unk0[0x44];
    f32 x;
} Frame;
extern Card *gShopCards;
extern Frame gShopCardFrame;

/* the same for the four cards: finishes the last slide, then starts one */
void ShopCardsPreset(u32 preset) {
    Card *card = gShopCards;
    f32 left;
    s32 i;

    for (i = 0; i < 4; card++, i++) {
        while (card->frames != 0) {
            card->x += card->dx;
            card->y += card->dy;
            card->frames--;
        }
    }
    card = gShopCards;
    switch (preset) {
    case 0:
        for (i = 0; i < 4; i++, card++) {
            card->index = i;
            card->state = 1;
            card->frames = 0;
            left = gShopCardFrame.x + 24.0f;
            card->y = 480.0f;
            card->x = left + i * 144;
        }
        break;
    case 16:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dx = 0.0f;
            card->dy = -15.0f;
        }
        break;
    case 17:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dx = 0.0f;
            card->dy = 15.0f;
        }
        break;
    case 32:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dy = 0.0f;
            card->dx = 12.0f - i * 3.0f;
        }
        break;
    case 33:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dy = 0.0f;
            card->dx = -(12.0f - i * 3.0f);
        }
        break;
    case 48:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dx = 0.0f;
            card->dy = -24.0f;
        }
        break;
    case 49:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dx = 0.0f;
            card->dy = 24.0f;
        }
        break;
    case 50:
        for (i = 0; i < 4; i++, card++) {
            card->frames = 8;
            card->dx = -(12.0f - i * 3.0f);
            card->dy = 24.0f;
        }
        break;
    }
}
