#include "common.h"

typedef struct  {
    u8 unk0[4];
    f32 height;
    f32 x;
    f32 y;
    f32 alpha;
} Panel;
typedef struct  {
    s32 state;
    s32 timer;
    s32 hintState;
    s32 hintTimer;
    u8 unk10[0xC];
    s32 open;
    s32 openTimer;
    s32 rows;
    u8 unk28[0x14];
    f32 fade[4];
    Panel panel;
    u8 unk60[0x18];
    Panel hint;
} Menu;
extern Menu *menuTactics;

void MenuTacticsAnimUpdate(void) {
    Menu *menu = menuTactics;
    Panel *panel;
    Panel *hint;
    f32 rise;
    f32 base;
    s32 i;
    if (menu == 0) {
        return;
    }
    panel = &menu->panel;
    switch (menu->state) {
        case 0:
            menu->state = 1;
            menu->timer = 0;
        case 1:
            if ((++menu->timer) < 0x10) {
            rise = (1.0f - ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(menu->timer << 10)) * 64.0f;
            panel->alpha = menu->timer * 0.0625f;
            panel->y = 144.0f - rise;
        } else {
            panel->y = 144.0f;
            panel->alpha = 1.0f;
            menu->state = 0x10;
        }
            break;
        case 0x20:
            menu->timer = 0;
            menu->state = 0x21;
        case 0x21:
            if ((++menu->timer) >= 4) {
            menu->state = 0xFF;
        }
            break;
    }
    switch (menu->open) {
        case 1:
            if ((++menu->openTimer) < 0x10) {
            base = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(menu->openTimer << 10);
            panel->height = (((-((menu->rows * 36.0f) + 6.0f)) * base) + 90.0f) + ((menu->rows * 36.0f) + 6.0f);
        } else {
            menu->open = 0;
            panel->height = 90.0f;
        }
            break;
        case 2:
            if ((++menu->openTimer) < 0x10) {
            panel->height = (((menu->rows * 36.0f) + 6.0f) * ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(menu->openTimer << 10)) + 90.0f;
        } else {
            menu->open = 3;
            panel->height = ((menu->rows * 36.0f) + 6.0f) + 90.0f;
        }
            break;
    }
    for (i = 0; i < menu->rows; i++) {
        if ((((((panel->y + 8.0f) + 84.0f) - panel->y) + (i * 36.0f)) + 32.0f) <= panel->height) {
            if (menu->fade[i] < 1.0f) {
                menu->fade[i] += 0.0625f;
                if (menu->fade[i] > 1.0f) {
                    menu->fade[i] = 1.0f;
                }
            }
        } else {
            menu->fade[i] = 0.0f;
        }
    }
    if (menu->hintState != 0xFF) {
        hint = &menu->hint;
        switch (menu->hintState) {
            case 0:
                menu->hintState = 1;
                menu->hintTimer = 0;
            case 1:
                if ((++menu->hintTimer) < 0x10) {
                rise = ((1.0f - ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(menu->hintTimer << 10)) * 64.0f) + 328.0f;
                hint->alpha = menu->hintTimer * 0.0625f;
                hint->x = rise;
            } else {
                menu->hintState++;
                hint->x = 328.0f;
                hint->alpha = 1.0f;
            }
                break;
            case 0x20:
                menu->hintTimer = 8;
                menu->hintState = 0x21;
            case 0x21:
                if ((--menu->hintTimer) <= 0) {
                hint->alpha = 0.0f;
                menu->hintState = 0xFF;
            } else {
                hint->alpha = menu->hintTimer * 0.125f;
            }
                break;
        }
    }
}
