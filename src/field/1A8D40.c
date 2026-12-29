#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_menu_state.h"
#include "field_save.h"

/* the options, by the row of the page */
#define OPTION_SOUND 2 /* 0 stereo, 1 mono */
#define OPTION_SCREEN 3
#define OPTION_COUNT 4

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Corner;

/* Draws the grid. The colour passes through `x` in the second loop: nothing
 * reads it, and the disc's code needs it. */
void MenuDrawScreenAdjustGrid(void) {
    Corner v[4];
    s32 i;
    f32 x;
    v[0].z = (v[1].z = (v[2].z = (v[3].z = 1.0f)));
    v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
    v[0].y = (v[1].y = 0.0f);
    v[2].y = (v[3].y = 480.0f);
    for (i = 1; i < 0x14; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].x = x;
        v[2].x = x;
        if (!(i & 1)) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].x = (v[3].x = x);
        if (((i == 5) || (i == 10)) || (i == 15)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].x = (v[3].x = v[0].x + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
        }
    }
    v[0].x = (v[1].x = 0.0f);
    v[2].x = (v[3].x = 640.0f);
    for (i = 1; i < 0xF; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].y = x;
        v[2].y = x;
        if (i & 1) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].y = (v[3].y = x);
        if ((i == 5) || (i == 10)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].y = (v[3].y = v[0].y + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
            x = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
            v[0].colour = x;
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
        }
    }
}

extern u16 gMenuPage;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuScreenAdjusting;
extern s32 gMenuOptionValues[8];
extern s32 gMenuOptionOldSoundMode;

void MsgPlaySound(s32 sound);
void MenuDrawOptionHelp(s32 row);
void MenuOptionSet(s32 row, s32 value);
void MenuDrawScreenAdjustGrid(void);

/* cursor handling of the options page; leaving it applies and saves the options */
void MenuOptionsPageInput(void) {
    s32 cursor = gMenuState.options.cursor;
    s32 value = gMenuState.options.value;
    s32 i;

    if (gMenuScreenAdjusting) {
        if (gFieldPad->pressed & PAD_RIGHT) {
            gSaveData->screenX++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gSaveData->screenX--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gSaveData->screenY++;
        }
        if (gFieldPad->pressed & PAD_UP) {
            gSaveData->screenY--;
        }
        if (gSaveData->screenX < -0xF) {
            gSaveData->screenX = -0xF;
        }
        if (gSaveData->screenX > 0xF) {
            gSaveData->screenX = 0xF;
        }
        if (gSaveData->screenY < -0xF) {
            gSaveData->screenY = -0xF;
        }
        if (gSaveData->screenY > 0xF) {
            gSaveData->screenY = 0xF;
        }
        if (gFieldPad->pressed & PAD_A) {
            gMenuScreenAdjusting = 0;
        }
        if (gFieldPad->pressed & PAD_B) {
            gMenuScreenAdjusting = 0;
        }
        MenuDrawScreenAdjustGrid();
        return;
    }
    if (gFieldPad->pressed & PAD_DOWN) {
        cursor++;
    } else if (gFieldPad->pressed & PAD_UP) {
        cursor--;
    } else if (gFieldPad->pressed & PAD_RIGHT) {
        value = 1;
    } else if (gFieldPad->pressed & PAD_LEFT) {
        value = 0;
    }
    if (cursor < 0) {
        cursor = OPTION_COUNT - 1;
    }
    if (cursor >= OPTION_COUNT) {
        cursor = 0;
    }
    if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
        MsgPlaySound(1);
        MenuDrawOptionHelp(cursor);
        value = gMenuOptionValues[cursor];
    }
    if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
        MsgPlaySound(1);
        MenuOptionSet(cursor, value);
    }
    if ((gFieldPad->pressed & PAD_A) && cursor == OPTION_SCREEN) {
        if (value == 1) {
            gMenuScreenAdjusting = value;
        }
        if (value == 0) {
            gSaveData->screenX = 0;
            gSaveData->screenY = 0;
        }
    }
    if (gFieldPad->pressed & PAD_B) {
        MsgPlaySound(3);
        gMenuPage = 0xFFFF;
        if (gMenuOptionOldSoundMode != gMenuOptionValues[OPTION_SOUND]) {
            (*(void (**)(u8 *, s32, s32))memsetSlot)(gFieldWorkBuffer, 0, 0x4000);
            syCfgInit(gFieldWorkBuffer);
            if (gMenuOptionValues[OPTION_SOUND] == 0) {
                syCfgSetSoundMode(0);
                sdSetOutputMode(0x4F525453);
            } else {
                syCfgSetSoundMode(1);
                sdSetOutputMode(0x4F4E4F4D);
            }
            syCfgExit();
        }
        **(s32 **)0x10400C &= ~1;
        **(s32 **)0x10400C |= gMenuOptionValues[1];
        for (i = 0; i < 8; i++) {
            if (gMenuOptionValues[i] != 0) {
                gSaveData->options |= 1 << i;
            } else {
                gSaveData->options &= ~(1 << i);
            }
        }
    }
    gMenuState.options.cursor = cursor;
    gMenuState.options.value = value;
}
