#include "common.h"
#include "field_border.h"
#include "field_debug.h"

extern s32 gDebugShowMapWalls;
extern s32 MapWallGetCount(void);
extern s32 MapWallGet(s32);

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

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 rotation[3];
    u8 pad14[0xC];
    f32 scale[3];
    u8 pad2C[6];
    u16 unk32;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 unk40;
} Model;

typedef struct {
    u8 pad0[8];
    s16 unk8;
} Motion;

typedef struct {
    u8 pad0[2];
    s16 id;
    u16 unk4;
    u16 unk6;
    u16 flags;
    u16 unkA;
    Model *model;
    u8 pad10[4];
    f32 unk14;
    f32 position[3];
    s32 angle;
    u8 pad28[0x1C];
    s8 unk44;
    s8 unk45;
    u8 pad46[4];
    s16 unk4A;
    u8 *parts; /* 0x2C: the model pointers, then every 0x10 */
} Character;

extern s32 gDebugChrCursor; /* row */
extern f32 gDebugChrScale[]; /* scale */
extern s32 gDebugChrCursorLine; /* cursor line */
extern s32 gDebugChrIndex; /* character shown */
extern s32 ChrTenantGetCount(void);
extern Character *ChrTenantGetChecked(s32);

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
        if ((pressed = gFieldPad->pressed) & 0x20) {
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
            if (character->flags & 0x10) {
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
        njPrint(0x20007, STR_0023EF60, character->unk4);
        njPrint(0xC0007, STR_0023EF70, character->unk6);
        njPrint(0x20008, STR_0023EF80, character->flags);
        njPrint(0xF0008, STR_0023EF90, character->unkA);
        njPrint(0x20009, STR_0023EFA0, character->unk4A);
        njPrint(0x2000A, STR_0023EFB0, character->unk14);
        model = character->model;
        njPrint(0x2000B, STR_0023EFC0, model->rotation[0], model->rotation[1], model->rotation[2]);
        njPrint(0x2000C, STR_0023EFE0, character->position[0], character->position[1], character->position[2]);
        njPrint(0x2000D, STR_0023F000, (f32)(character->angle * 360.0 / 65536.0));
        njPrint(0x2000E, STR_0023F010, character->unk44);
        njPrint(0x2000F, STR_0023F020, character->unk45);
        njPrint(0x20011, STR_0023F030);
        njPrint(0x20012, STR_0023F040, model->unk38);
        njPrint(0x20013, STR_0023F050, model->unk40);
        njPrint(0x20014, STR_0023F060, model->unk32);
        if (motion != NULL) {
            njPrint(0x20015, STR_0023F070, motion->unk8);
        }
        njPrint(0x20016, STR_0023F080, gDebugChrScale[0]);
        if (character->parts != NULL) {
            for (i = 0; i < 4; i++) {
                njPrint((i + 0x17) | 0x20000, STR_0023F090, i, *(u8 *)((s32)character->parts + (i << 4) + 0x19));
            }
        }
    }
}
