/* The tactics menu: opening, input, unfolding and drawing (include/btl_tactics.h). */
#include "common.h"
#include "btl_options.h"
#include "btl_tactics.h"
#include "btl_actor.h"
#include "slots.h"

#define Alpha (*(void (**)(s32))njSetQuadTextureColorSlot)

typedef struct {
    u8 unk0[0x10];
    u32 pressed;
} Pad;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Scale;

typedef struct {
    u8 unk0[0x20];
} Sprite;

typedef struct {
    u8 unk0[0x14];
    f32 y;
} Screen;

extern Actor btlUnits[];
extern void *BattleAlloc(s32);
extern Pad btlPads;
extern void BattleFree(void *);
extern s32 SePlay(s32, s32);
extern Screen btlIpGauge;
extern s32 btlPhase;
extern s32 btlCameraShotView;
extern u8 btlFxTexList[];
extern void *btlMenuTexList;
extern void *btlMenuTextures;
extern Sprite menuTacticsSprites[];
extern Sprite menuAutoCamSprites[];
extern Sprite menuTacticsFaceSprites[];
extern void BtlSpriteDraw(Scale *, Sprite *, f32, f32, f32);
extern void WindowDraw(Panel *);
extern void BtlMenuDrawCursorFrame(f32, f32, f32, f32, f32, f32);

void MenuTacticsInit(void) {
    menuTactics = 0;
}

void MenuTacticsOpen(void) {
    TacticsMenu *menu;
    Panel *panel;
    s32 count;
    s32 i;

    menuTactics = BattleAlloc(0xA4);
    menu = menuTactics;
    menu->state = 0;
    menu->listState = 0xFF;
    menu->row = 1;
    for (count = 0; count < 4; count++) {
        menu->values[count] = btlUnits[count].sheet.tactics;
    }
    for (count = 0; count < 4 && btlUnits[count].life != 0; count++) {
    }
    menu->rows = count;
    menu->values[4] = btlSaveStatus.tactics & 0xF;
    menu->fade[0] = menu->fade[1] = menu->fade[2] = menu->fade[3] = 0.0f;
    panel = &menu->panel;
    if (menu->values[4] == 0) {
        for (i = 0; i < menu->rows; i++) {
            menu->fade[i] = 1.0f;
        }
        menu->open = 3;
        panel->height = menu->rows * 36.0f + 6.0f + 90.0f;
    } else {
        menu->open = 0;
        panel->height = 90.0f;
    }
    panel->width = 240.0f;
    panel->x = 40.0f;
    panel->y = 144.0f;
    panel->z = -2.0f;
    panel->kind = 0;
    panel->alpha = 0.0f;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    panel = &menu->list;
    panel->width = 272.0f;
    panel->height = 144.0f;
    panel->x = 328.0f;
    panel->y = 160.0f;
    panel->z = -1.8f;
    panel->kind = 5;
    panel->alpha = 0.0f;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
}

s32 MenuTacticsUpdate(void) {
    TacticsMenu *menu = menuTactics;
    s32 i;

    if (menu->state == 0xFF) {
        if (menu->result == 1) {
            for (i = 0; i < 4; i++) {
                btlUnits[i].sheet.tactics = menu->values[i];
            }
            btlSaveStatus.tactics = menu->values[4];
            for (i = 0; i < 5; i++) {
                if (menu->values[i] != 0) {
                    break;
                }
            }
            if (i < 5) {
                btlSaveStatus.tactics |= 0x10;
            }
        }
        BattleFree(menu);
        menuTactics = 0;
        return menu->result;
    }
    if ((u32)(menu->state - 0x10) < 0x10) {
        if (menu->listState < 0x20) {
            if (btlPads.pressed & 0x10) {
                SePlay(1, 0);
                if (--menu->cursor < 0) {
                    menu->cursor = 3;
                } else if (menu->cursor == 3) {
                    menu->cursor = 7;
                }
            } else if (btlPads.pressed & 0x20) {
                SePlay(1, 0);
                if (++menu->cursor >= 8) {
                    menu->cursor = 4;
                } else if (menu->cursor == 4) {
                    menu->cursor = 0;
                }
            } else if (btlPads.pressed & 0x40) {
                SePlay(1, 0);
                if ((menu->cursor -= 4) < 0) {
                    menu->cursor += 8;
                }
            } else if (btlPads.pressed & 0x80) {
                SePlay(1, 0);
                if ((menu->cursor += 4) >= 8) {
                    menu->cursor -= 8;
                }
            }
            if (btlPads.pressed & 4) {
                SePlay(2, 0);
                if (menu->row >= 2) {
                    menu->values[menu->row - 2] = menu->cursor;
                } else {
                    if (menu->values[4] == 0) {
                        if (menu->cursor != 0) {
                            menu->openTime = 0;
                            menu->open = 1;
                        }
                    } else if (menu->cursor == 0) {
                        menu->openTime = 0;
                        menu->open = 2;
                    }
                    menu->values[4] = menu->cursor;
                }
                menu->listState = 0x20;
            } else if (btlPads.pressed & 2) {
                SePlay(3, 0);
                menu->listState = 0x20;
            }
        } else {
            if (btlPads.pressed & 0x10) {
                SePlay(1, 0);
                if (--menu->row < 0) {
                    if (menu->values[4] == 0) {
                        menu->row = menu->rows + 1;
                    } else {
                        menu->row = 1;
                    }
                }
            } else if (btlPads.pressed & 0x20) {
                SePlay(1, 0);
                menu->row++;
                if (menu->values[4] == 0) {
                    if (menu->rows + 1 < menu->row) {
                        menu->row = 0;
                    }
                } else if (menu->row >= 2) {
                    menu->row = 0;
                }
            }
            if (btlPads.pressed & 4) {
                SePlay(2, 0);
                if (menu->row == 0) {
                    menu->result = 1;
                    menu->state = 0x20;
                } else {
                    menu->listState = 0;
                    if (menu->row >= 2) {
                        menu->cursor = menu->values[menu->row - 2];
                    } else {
                        menu->cursor = menu->values[4];
                    }
                }
            } else if (btlPads.pressed & 2) {
                SePlay(3, 0);
                menu->result = -1;
                menu->state = 0x20;
            }
        }
    }
    return 0;
}

void MenuTacticsAnimUpdate(void) {
    TacticsMenu *menu = menuTactics;
    Panel *panel;
    Panel *hint;
    f32 rise;
    f32 base;
    s32 i;
    if (menu == 0) {
        return;
    }
    panel = &menu->panel;
    switch ((s32)menu->state) {
        case 0:
            menu->state = 1;
            menu->time = 0;
        case 1:
            if ((++menu->time) < 0x10) {
            rise = (1.0f - njSin(menu->time << 10)) * 64.0f;
            panel->alpha = menu->time * 0.0625f;
            panel->y = 144.0f - rise;
        } else {
            panel->y = 144.0f;
            panel->alpha = 1.0f;
            menu->state = 0x10;
        }
            break;
        case 0x20:
            menu->time = 0;
            menu->state = 0x21;
        case 0x21:
            if ((++menu->time) >= 4) {
            menu->state = 0xFF;
        }
            break;
    }
    switch (menu->open) {
        case 1:
            if ((++menu->openTime) < 0x10) {
            base = njSin(menu->openTime << 10);
            panel->height = (((-((menu->rows * 36.0f) + 6.0f)) * base) + 90.0f) + ((menu->rows * 36.0f) + 6.0f);
        } else {
            menu->open = 0;
            panel->height = 90.0f;
        }
            break;
        case 2:
            if ((++menu->openTime) < 0x10) {
            panel->height = (((menu->rows * 36.0f) + 6.0f) * njSin(menu->openTime << 10)) + 90.0f;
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
    if (menu->listState != 0xFF) {
        hint = &menu->list;
        switch (menu->listState) {
            case 0:
                menu->listState = 1;
                menu->listTime = 0;
            case 1:
                if ((++menu->listTime) < 0x10) {
                rise = ((1.0f - njSin(menu->listTime << 10)) * 64.0f) + 328.0f;
                hint->alpha = menu->listTime * 0.0625f;
                hint->x = rise;
            } else {
                menu->listState++;
                hint->x = 328.0f;
                hint->alpha = 1.0f;
            }
                break;
            case 0x20:
                menu->listTime = 8;
                menu->listState = 0x21;
            case 0x21:
                if ((--menu->listTime) <= 0) {
                hint->alpha = 0.0f;
                menu->listState = 0xFF;
            } else {
                hint->alpha = menu->listTime * 0.125f;
            }
                break;
        }
    }
}

void MenuTacticsDraw(void) {
    TacticsMenu *menu = menuTactics;
    Scale scale;
    Scale other;
    Scale big;

    if ((btlSaveStatus.tactics & 0x10) && btlPhase == 0x80) {
        if (btlSaveStatus.tactics & 0xF) {
            njSetTexture(btlFxTexList);
            njQuadTextureStart(1);
            njSetQuadTexture(4, 0xFFFFFFFF);
            scale.sy = 1.0f;
            scale.sx = 1.0f;
            scale.unk8 = 0;
            scale.unkC = 0;
            BtlSpriteDraw(&scale, &menuAutoCamSprites[btlCameraShotView], 208.0f, btlIpGauge.y + 416.0f, 5.0f / 13.0f);
            njSetTexture(btlMenuTextures);
            njSetQuadTexture(2, 0xFFFFFFFF);
            BtlSpriteDraw(&scale, &menuTacticsSprites[btlSaveStatus.tactics & 0xF], 64.0f, btlIpGauge.y + 416.0f, 5.0f / 13.0f);
            njQuadTextureEnd();
        } else {
            Actor *unit = btlUnits;
            s32 i;

            for (i = 0; i < 4; i++, unit++) {
                if (unit->life >= 0x40 && unit->sheet.tactics == 0) {
                    break;
                }
            }
            if (i >= 4) {
                njSetTexture(btlFxTexList);
                njQuadTextureStart(1);
                njSetQuadTexture(4, 0xFFFFFFFF);
                other.sy = 1.0f;
                other.sx = 1.0f;
                other.unk8 = 0;
                other.unkC = 0;
                BtlSpriteDraw(&other, &menuAutoCamSprites[btlCameraShotView], 208.0f, btlIpGauge.y + 416.0f, 5.0f / 13.0f);
                njQuadTextureEnd();
            }
        }
    }
    if (menu != 0 && (s32)menu->state < 0x20) {
        WindowDraw(&menu->panel);
        {
            Panel *box = &menu->panel;
            s32 color = 0xFFFFFF;
            s32 i;

            njQuadTextureStart(1);
            njSetTexture(btlMenuTextures);
            color &= 0xFFFFFF;
            color |= (s32)(box->alpha * 255.0f) << 24;
            njSetQuadTexture(2, color);
            scale.sy = 1.0f;
            scale.sx = 1.0f;
            scale.unk8 = 0;
            scale.unkC = 0;
            BtlSpriteDraw(&scale, &menuTacticsSprites[10], box->x + 16.0f + 40.0f, box->y + 8.0f + 0.0f, 25.0f / 49.0f);
            if (menu->listState < 0x20 && menu->row != 1) {
                color &= 0xFFFFFF;
                color |= (s32)(box->alpha * 128.0f) << 24;
                Alpha(color);
            }
            BtlSpriteDraw(&scale, &menuTacticsSprites[9], box->x + 16.0f + 0.0f, box->y + 8.0f + 42.0f, 25.0f / 49.0f);
            BtlSpriteDraw(
                &scale, &menuTacticsSprites[menu->values[4]], box->x + 16.0f + 80.0f, box->y + 8.0f + 42.0f, 25.0f / 49.0f);
            for (i = 0; i < 4; i++) {
                if (menu->fade[i] > 0.0f) {
                    if (menu->listState < 0x20 && menu->row != i + 2) {
                        color &= 0xFFFFFF;
                        color |= (s32)(box->alpha * 128.0f * menu->fade[i]) << 24;
                    } else {
                        color &= 0xFFFFFF;
                        color |= (s32)(box->alpha * 255.0f * menu->fade[i]) << 24;
                    }
                    njSetTexture(btlMenuTextures);
                    njSetQuadTexture(2, color);
                    BtlSpriteDraw(&scale, &menuTacticsSprites[menu->values[i]], box->x + 16.0f + 80.0f,
                        box->y + 8.0f + 84.0f + i * 36.0f, 25.0f / 49.0f);
                    njSetTexture(btlMenuTexList);
                    njSetQuadTexture(i, color);
                    BtlSpriteDraw(&scale, &menuTacticsFaceSprites[((MemberData *)btlUnits[i].data)->character], box->x + 16.0f + 0.0f,
                        box->y + 8.0f + 84.0f + i * 36.0f, 0.505050505f);
                }
            }
            njQuadTextureEnd();
        }
        if (menu->list.alpha <= 0.0f) {
            Panel *panel = &menu->panel;

            if (menu->row == 0) {
                BtlMenuDrawCursorFrame(panel->x + 16.0f + 40.0f + 64.0f, panel->y + 8.0f + 0.0f + 16.0f, 64.0f, 16.0f,
                    panel->alpha, -1.76f);
            } else if (menu->row == 1) {
                BtlMenuDrawCursorFrame(panel->x + 16.0f + 80.0f + 64.0f, panel->y + 8.0f + 42.0f + 16.0f, 64.0f, 16.0f,
                    panel->alpha, -1.76f);
            } else {
                BtlMenuDrawCursorFrame(panel->x + 16.0f + 80.0f + 64.0f,
                    panel->y + 8.0f + 84.0f + (menu->row - 2) * 36.0f + 16.0f, 64.0f, 16.0f, panel->alpha, -1.76f);
            }
        } else {
            Panel *box;
            Panel *list;

            list = &menu->list;
            WindowDraw(list);
            njSetTexture(btlMenuTextures);
            njQuadTextureStart(1);
            njSetQuadTexture(2, 0xFFFFFF | ((s32)(menuTactics->list.alpha * 255.0f) << 24));
            box = &menuTactics->list;
            big.sy = 1.0f;
            big.sx = 1.0f;
            big.unk8 = 0;
            big.unkC = 0;
            BtlSpriteDraw(&big, &menuTacticsSprites[0], box->x + 4.0f, box->y + 4.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[1], box->x + 4.0f, box->y + 4.0f + 36.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[2], box->x + 4.0f, box->y + 4.0f + 72.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[3], box->x + 4.0f, box->y + 4.0f + 108.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[4], box->x + 4.0f + 136.0f, box->y + 4.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[5], box->x + 4.0f + 136.0f, box->y + 4.0f + 36.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[6], box->x + 4.0f + 136.0f, box->y + 4.0f + 72.0f, 0.561797752f);
            BtlSpriteDraw(&big, &menuTacticsSprites[7], box->x + 4.0f + 136.0f, box->y + 4.0f + 108.0f, 0.561797752f);
            njQuadTextureEnd();
            if (menu->cursor < 4) {
                BtlMenuDrawCursorFrame(list->x + 4.0f + 64.0f, list->y + 4.0f + menu->cursor * 36.0f + 16.0f, 64.0f, 16.0f,
                    list->alpha, -1.76f);
            } else {
                BtlMenuDrawCursorFrame(list->x + 4.0f + 136.0f + 64.0f, list->y + 4.0f + (menu->cursor - 4) * 36.0f + 16.0f, 64.0f,
                    16.0f, list->alpha, -1.76f);
            }
        }
    }
}
