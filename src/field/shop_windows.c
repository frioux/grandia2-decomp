/* Shop: the windows of each page and the member cards' models. */
#include "common.h"
#include "field_draw.h"
#include "field_shop.h"

typedef struct {
    u8 unk0[0x44];
    f32 x;
} Frame;

extern MovingWindow *gMovingWindows;
extern MenuWindow gShopWindowPlaces[];
extern Frame gShopCardFrame;

static inline void SetWindow(MenuWindow *window, s32 width, s32 height, f32 x, f32 y) {
    window->width = width;
    window->height = height;
    window->x = x;
    window->y = y;
}

/* finishes the windows' last slide, then starts one of the screen's slides */
void ShopWindowsPreset(u32 preset) {
    MovingWindow *panel = gMovingWindows;
    s32 i;

    for (i = 0; i < 6; i++, panel++) {
        while (panel->frames != 0) {
            panel->window.x += panel->dx;
            panel->window.y += panel->dy;
            panel->frames--;
        }
    }
    panel = gMovingWindows;
    switch (preset) {
    case 0:
        for (i = 0; i < 6; i++, panel++) {
            SetWindow(&panel->window, gShopWindowPlaces[i].width, gShopWindowPlaces[i].height, gShopWindowPlaces[i].x, gShopWindowPlaces[i].y);
            panel->window.state = 3;
            panel->window.alpha = 1.0f;
            if (i == 5) {
                panel->window.pri = -33.0f;
            } else {
                panel->window.pri = -32.0f;
            }
            panel->dx = 0.0f;
            panel->dy = 0.0f;
            panel->frames = 0;
        }
        break;
    case 16:
        for (i = 0; i < 3; i++, panel++) {
            panel->frames = 8;
            if (i == 0) {
                panel->dx = 15.0f;
            } else if (i == 1) {
                panel->dx = -15.0f;
            } else {
                panel->dx = 0.0f;
            }
            if (i == 2) {
                panel->dy = -15.0f;
            } else {
                panel->dy = 0.0f;
            }
        }
        break;
    case 17:
        for (i = 0; i < 3; i++, panel++) {
            panel->frames = 8;
            if (i == 0) {
                panel->dx = -15.0f;
            } else if (i == 1) {
                panel->dx = 15.0f;
            } else {
                panel->dx = 0.0f;
            }
            if (i == 2) {
                panel->dy = 15.0f;
            } else {
                panel->dy = 0.0f;
            }
        }
        break;
    case 32:
        panel += 3;
        panel->dx = 15.0f;
        panel->dy = 0.0f;
        panel->frames = 8;
        break;
    case 33:
        panel += 3;
        panel->dx = -15.0f;
        panel->dy = 0.0f;
        panel->frames = 8;
        break;
    case 48:
        for (i = 0; i < 6; i++, panel++) {
            panel->frames = 8;
            panel->dx = 0.0f;
            if (i < 2) {
                panel->dy = -32.0f;
            } else {
                panel->dy = -24.0f;
            }
        }
        break;
    case 49:
        for (i = 0; i < 6; i++, panel++) {
            panel->frames = 8;
            panel->dx = 0.0f;
            if (i < 2) {
                panel->dy = 32.0f;
            } else {
                panel->dy = 24.0f;
            }
        }
        break;
    case 50:
        for (i = 0; i < 6; i++, panel++) {
            panel->frames = 8;
            if (i == 3) {
                panel->dx = -15.0f;
            } else {
                panel->dx = 0.0f;
            }
            if (i < 2) {
                panel->dy = 32.0f;
            } else {
                panel->dy = 24.0f;
            }
        }
        break;
    }
}

/* the same for the four cards: finishes the last slide, then starts one */
void ShopCardsPreset(u32 preset) {
    ShopCard *card = gShopCards;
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

/* moves the sliding cards on a frame */
void ShopCardsStep(void) {
    ShopCard *card = gShopCards;
    s32 i;

    for (i = 0; i < 4; i++, card++) {
        if (card->frames != 0) {
            card->frames--;
            card->x += card->dx;
            card->y += card->dy;
        }
    }
}
