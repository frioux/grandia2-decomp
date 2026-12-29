#include "common.h"
#include "field_debug.h"
#include "slots.h"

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
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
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
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            x = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
            v[0].colour = x;
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
        }
    }
}

typedef struct {
    u8 pad0[0xA8];
    s32 cursor;
    s32 value;
} DebugOptions;

typedef struct {
    u8 pad0[0x20];
    u16 unk20;
    u8 pad22[0x660 - 0x22];
    s32 unk660;
    s32 unk664;
} SaveOptions;

extern DebugOptions gMenuState;
extern u16 gMenuPage;
extern SaveOptions *gSaveData;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuScreenAdjusting;
extern s32 gMenuOptionValues[8];
extern s32 gMenuOptionOldSoundMode;

void MsgPlaySound(s32 sound);
void MenuDrawOptionHelp(s32 row);
void MenuOptionSet(s32 row, s32 value);
void MenuDrawScreenAdjustGrid(void);

void MenuOptionsPageInput(void) {
    s32 cursor = gMenuState.cursor;
    s32 value = gMenuState.value;
    s32 i;

    if (gMenuScreenAdjusting) {
        if (gFieldPad->pressed & PAD_RIGHT) {
            gSaveData->unk660++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gSaveData->unk660--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gSaveData->unk664++;
        }
        if (gFieldPad->pressed & PAD_UP) {
            gSaveData->unk664--;
        }
        if (gSaveData->unk660 < -0xF) {
            gSaveData->unk660 = -0xF;
        }
        if (gSaveData->unk660 > 0xF) {
            gSaveData->unk660 = 0xF;
        }
        if (gSaveData->unk664 < -0xF) {
            gSaveData->unk664 = -0xF;
        }
        if (gSaveData->unk664 > 0xF) {
            gSaveData->unk664 = 0xF;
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
        cursor = 3;
    }
    if (cursor >= 4) {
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
    if ((gFieldPad->pressed & PAD_A) && cursor == 3) {
        if (value == 1) {
            gMenuScreenAdjusting = value;
        }
        if (value == 0) {
            gSaveData->unk660 = 0;
            gSaveData->unk664 = 0;
        }
    }
    if (gFieldPad->pressed & PAD_B) {
        MsgPlaySound(3);
        gMenuPage = 0xFFFF;
        if (gMenuOptionOldSoundMode != gMenuOptionValues[2]) {
            (*(void (**)(u8 *, s32, s32))memsetSlot)(gFieldWorkBuffer, 0, 0x4000);
            syCfgInit(gFieldWorkBuffer);
            if (gMenuOptionValues[2] == 0) {
                syCfgSetSoundMode(0);
                func_0025F630(0x4F525453);
            } else {
                syCfgSetSoundMode(1);
                func_0025F630(0x4F4E4F4D);
            }
            syCfgExit();
        }
        **(s32 **)0x10400C &= ~1;
        **(s32 **)0x10400C |= gMenuOptionValues[1];
        for (i = 0; i < 8; i++) {
            if (gMenuOptionValues[i] != 0) {
                gSaveData->unk20 |= 1 << i;
            } else {
                gSaveData->unk20 &= ~(1 << i);
            }
        }
    }
    gMenuState.cursor = cursor;
    gMenuState.value = value;
}
