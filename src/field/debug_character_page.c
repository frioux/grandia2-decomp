/*
 * Drawing the map's walls, and the debug character page.
 */
#include "common.h"
#include "field_border.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[4];
    s32 flags; /* 4: do not use the scale */
    f32 pos[3];
    u8 pad14[0xC];
    f32 scale[3];
    u8 pad2C[6];
    u16 attr;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
} Model;

typedef struct {
    u8 pad0[8];
    s16 winFlag;
} Motion;

typedef struct {
    u8 pad0[2];
    s16 id;
    u16 status;
    u16 cstatus;
    u16 attr;
    u16 attr2;
    Model *model;
    u8 pad10[4];
    f32 speed;
    f32 vector[3];
    s32 direction;
    u8 pad28[0x1C];
    s8 cond;
    s8 ai;
    u8 pad46[4];
    s16 scriptId;
    u8 *parts; /* 0x2C: the model pointers, then every 0x10 */
} Character;

extern s32 gDebugShowMapWalls;
extern s32 gDebugChrCursor; /* row */
extern f32 gDebugChrScale[]; /* scale */
extern s32 gDebugChrCursorLine; /* cursor line */
extern s32 gDebugChrIndex; /* character shown */

extern s32 MapWallGetCount(void);
extern s32 MapWallGet(s32);
extern s32 ChrTenantGetCount(void);
extern Character *ChrTenantGetChecked(s32);

/* draws the map walls, when the debug menu has them switched on */
void DebugDrawMapWalls(void) {
    s32 count;
    s32 i;

    if (gDebugShowMapWalls != 0) {
        count = MapWallGetCount();
        for (i = 0; i < count; i++) {
            s32 *entry = (s32 *)MapWallGet(i);

            if (entry[0] == 1) {
                DebugDrawWallStrip((BorderLine *)(entry + 1), 0x88404040, 200.0f);
            } else if (entry[0] == 2) {
                DebugDrawWallCylinder((BorderCircle *)(entry + 1), 0x88404040, 200.0f);
            }
        }
    }
}

/* "CHARACTER": shows one character and scales all of them */
void DebugCharacterPage(void) {
    s32 count;
    s32 changed = 0;
    s32 pressed;
    Character *character;
    Model *model;
    Motion *motion;
    s32 i;
    s32 k;

    count = ChrTenantGetCount();
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugChrCursor -= 1;
        }
        if ((pressed = gFieldPad->pressed) & PAD_DOWN) {
            gDebugChrCursor += 1;
        }
        if (gDebugChrCursor >= 2) {
            gDebugChrCursor = 0;
        }
        if (gDebugChrCursor < 0) {
            gDebugChrCursor = 1;
        }
        switch (gDebugChrCursor) {
        case 0:
            gDebugChrCursorLine = 0;
            if (pressed & PAD_LEFT) {
                gDebugChrIndex -= 1;
            }
            if (pressed & PAD_RIGHT) {
                gDebugChrIndex += 1;
            }
            if (gDebugChrIndex >= count) {
                gDebugChrIndex = count - 1;
            }
            if (gDebugChrIndex < 0) {
                gDebugChrIndex = 0;
            }
            break;
        case 1:
            gDebugChrCursorLine = 0x11;
            if (pressed & PAD_LEFT) {
                changed = 1;
                gDebugChrScale[0] -= 0.1f;
            }
            if (pressed & PAD_RIGHT) {
                changed = 1;
                gDebugChrScale[0] += 0.1f;
            }
            break;
        }
    }
    if (changed) {
        for (i = 0; (character = ChrTenantGetChecked(i)) != NULL; i++) {
            if (character->attr & 0x10) {
                Model *body = character->model;

                body->scale[0] = gDebugChrScale[0];
                body->flags &= ~4;
                body->scale[1] = gDebugChrScale[0];
                body->scale[2] = gDebugChrScale[0];
                if (character->parts != NULL) {
                    for (k = 0; k < 3; k++) {
                        model = *(Model **)(character->parts + 0x2C + k * 0x10);
                        if (model != NULL) {
                            model->scale[0] = gDebugChrScale[0];
                            model->flags &= ~4;
                            model->scale[1] = gDebugChrScale[0];
                            model->scale[2] = gDebugChrScale[0];
                        }
                    }
                }
            }
        }
    }
    character = ChrTenantGetChecked(gDebugChrIndex);
    motion = (Motion *)character->parts;
    njPrint(0xA0002, STR_0023EF18);
    njPrintC((gDebugChrCursorLine + 5) | 0x10000, STR_0023EF28);
    njPrint(0xA0003, STR_0023EF30, count);
    njPrint(0x20005, STR_0023EF40, gDebugChrIndex);
    if (character != NULL) {
        njPrint(0x20006, STR_0023EF50, character->id);
        njPrint(0x20007, STR_0023EF60, character->status);
        njPrint(0xC0007, STR_0023EF70, character->cstatus);
        njPrint(0x20008, STR_0023EF80, character->attr);
        njPrint(0xF0008, STR_0023EF90, character->attr2);
        njPrint(0x20009, STR_0023EFA0, character->scriptId);
        njPrint(0x2000A, STR_0023EFB0, character->speed);
        model = character->model;
        njPrint(0x2000B, STR_0023EFC0, model->pos[0], model->pos[1], model->pos[2]);
        njPrint(0x2000C, STR_0023EFE0, character->vector[0], character->vector[1], character->vector[2]);
        njPrint(0x2000D, STR_0023F000, (f32)(character->direction * 360.0 / 65536.0));
        njPrint(0x2000E, STR_0023F010, character->cond);
        njPrint(0x2000F, STR_0023F020, character->ai);
        njPrint(0x20011, STR_0023F030);
        njPrint(0x20012, STR_0023F040, model->motion);
        njPrint(0x20013, STR_0023F050, model->frame);
        njPrint(0x20014, STR_0023F060, model->attr);
        if (motion != NULL) {
            njPrint(0x20015, STR_0023F070, motion->winFlag);
        }
        njPrint(0x20016, STR_0023F080, gDebugChrScale[0]);
        if (character->parts != NULL) {
            for (i = 0; i < 4; i++) {
                njPrint((i + 0x17) | 0x20000, STR_0023F090, i, *(u8 *)((s32)character->parts + (i << 4) + 0x19));
            }
        }
    }
}
