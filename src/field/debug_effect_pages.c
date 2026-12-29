/*
 * Debug pages for the encounter effect, character movement, rain and the lens
 * flare.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "ninja.h"
#include "field_pad.h"
#include "field_party.h"

typedef struct {
    f32 x, y, z;
    union { /* a union, or the stores come out in another order */
        f32 value;
        char byte;
    } w;
} Vertex;

/* where to send a character or party member, in how many frames and facing which way */
typedef struct  {
    s16 id;
    s16 pos[3];
    s16 frames;
    s16 angle;
} Move;

typedef struct  {
    u8 pad0[8];
    f32 position[3];
} Model;

typedef struct  {
    u8 pad0[0xC];
    Model *model;
    u8 pad10[0x14];
    s32 angle;
} Character;

typedef struct {
    f32 value[16];
} RainSetup;

typedef struct {
    s32 value[6];
} RainCounts;

typedef struct {
    f32 x, y;
    u8 pad8[0x18];
} RainState;

typedef struct {
    f32 value[4];
} FlareSetup;

typedef struct {
    f32 value[2];
} FlareSize;

typedef struct {
    s16 value[4];
} FlareColor;

extern s16 gDebugEncountDone; /* result of the last step */
extern u16 gDebugEncountFrames; /* frames */
extern s32 gFieldBattleTransitionKind; /* effect */
extern char gDebugNumberFormat[];
extern s16 gDebugMoveCursorLine;
extern s16 gDebugMoveTarget;
extern Move gDebugMoveChr;
extern Move gDebugMoveParty;
extern char gDebugEditCursorMark[];
extern s16 gDebugRainCursor; /* cursor row */
extern char gDebugRainStartText[];
extern char gDebugRainStopText[];
extern s16 gDebugFlareCursor; /* cursor row */
extern s16 gDebugFlareIndex; /* flare */

extern void FldMoveCmdFadeLevel(s32, f32);
extern s32 FieldBattleTransitionTick(void);
extern s32 FieldGetState(void);
extern Character *ChrTenantFindById(s32);
extern s32 FldObjMoveTo(Character *, f32 *, s32, f32);
extern s32 FldObjMoveToDirect(FieldActor *, f32 *, s32, f32);
extern void FldRainStart(RainSetup *);
extern void FldRainFree(void);
extern void FldRainGetSetup(RainSetup *, RainState *);
extern void FldRainSetSetup(RainSetup *, s32);
extern void FldRainGetFlags(RainCounts *);
extern void FldRainSetFlags(RainCounts *, s32);
extern void FldLensFlareGet(u16 *, u16 *, FlareSetup *, FlareSize *);
extern s16 FldLensFlareGetLevel(void);
extern void FldLensFlareSetLevel(s16);
extern void FldLensFlareSetMask(s16);
extern void FldLensFlareSetOn(s16);
extern void FldLensFlareSet(FlareSetup *);
extern void FldLensFlareSetOffset(FlareSize *);
extern void FldLensFlareGetColor(s16, FlareColor *);
extern void FldLensFlareSetColor(s16, FlareColor *);

extern void DrawScreenBlack(void);

/* "EncountEffect": plays the effects that lead into a battle */
void DebugEncountEffectPage(void) {
    s32 frames;

    njPrint(0xA0002, STR_0023F540);
    if (FieldGetState() == 2) {
        njPrint(0x30004, gDebugNumberFormat, gFieldBattleTransitionKind);
        if (gDebugEncountDone == 0) {
            gDebugEncountDone = FieldBattleTransitionTick();
            frames = gDebugEncountFrames + 1;
            gDebugEncountFrames = frames;
            njPrint(0x30005, STR_0023F550, (s16)frames);
            if (gFieldBattleTransitionKind >= 4) {
                DrawScreenBlack();
            }
            if (gDebugEncountDone == 1) {
                FldMoveCmdFadeLevel(0, 0.0f);
            }
        } else if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_LEFT) {
                gFieldBattleTransitionKind -= 1;
                if (gFieldBattleTransitionKind < 0) {
                    gFieldBattleTransitionKind = 0;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gFieldBattleTransitionKind += 1;
                if (gFieldBattleTransitionKind >= 12) {
                    gFieldBattleTransitionKind = 11;
                }
            }
            if (gFieldPad->pressed & PAD_B) {
                gDebugEncountDone = 0;
                gDebugEncountFrames = 0;
            }
        }
        njPrintC(0x30006, STR_0023F560);
        njPrintC(0x40007, STR_0023F568);
        njPrintC(0x40008, STR_0023F570);
        njPrintC(0x40009, STR_0023F578);
        switch (gFieldBattleTransitionKind) {
        case 0:
            njPrintC(0xB0007, STR_0023F580);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 1:
            njPrintC(0xB0007, STR_0023F5A0);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 2:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F5B8);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 3:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F5D8);
            njPrintC(0xB0009, STR_0023F598);
            break;
        default:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F5F0);
            break;
        }
    }
}

/* a black quad over the whole 640x480 screen */
void DrawScreenBlack(void) {
    Vertex v[4];

    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.1f;
    v[0].w.value = 0.0f;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 0.1f;
    v[1].w.value = 0.0f;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 0.1f;
    v[2].w.value = 0.0f;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 0.1f;
    v[3].w.value = 0.0f;
    njDrawPolygon(v, 4, 0);
}

/* the move page: draws the target point and walks a character or party member to it */
void DebugCharacterMovePage(void) {
    FieldActor *object;
    Character *character;
    Move *move;
    s32 found;
    njPrint(0xA0002, STR_0023F5F8);
    if (FieldGetState() != 2) {
        return;
    }
    if (gDebugMoveTarget == 0) {
        move = &gDebugMoveChr;
        njPrint(0x30005, STR_0023F608);
        character = ChrTenantFindById(move->id);
        found = character != NULL;
    } else {
        move = &gDebugMoveParty;
        njPrint(0x30005, STR_0023F620);
        object = PartyGetMemberById(move->id);
        found = object != NULL;
    }
    njPrint(0x30006, STR_0023F638, move->id);
    njPrint(0x30007, STR_0023F648, move->pos[0]);
    njPrint(0x30008, STR_0023F658, move->pos[1]);
    njPrint(0x30009, STR_0023F668, move->pos[2]);
    njPrint(0x3000A, STR_0023F678, move->frames);
    if (!found) {
        njPrint(0x3000B, STR_0023F688);
    } else {
        njPrint(0x3000B, STR_0023F6A8);
    }
    njPrint(0x3000C, STR_0023F6B0, move->angle);
    njPrintC(gDebugMoveCursorLine | 0x20000, gDebugEditCursorMark);
    {
        NJS_POINT3COL lines;
        NJS_VECTOR points[6];
        s32 colors[6];
        lines.p = points;
        lines.col = (NJS_COLOR *)colors;
        lines.num = 6;
        lines.tex = NULL;
        points[0].x = move->pos[0] + 200;
        points[0].y = move->pos[1];
        points[0].z = move->pos[2];
        points[1].x = move->pos[0] - 200;
        points[1].y = move->pos[1];
        points[1].z = move->pos[2];
        points[2].x = move->pos[0];
        points[2].y = move->pos[1] + 200;
        points[2].z = move->pos[2];
        points[3].x = move->pos[0];
        points[3].y = move->pos[1] - 200;
        points[3].z = move->pos[2];
        points[4].x = move->pos[0];
        points[4].y = move->pos[1];
        points[4].z = move->pos[2] + 200;
        points[5].x = move->pos[0];
        points[5].y = move->pos[1];
        points[5].z = move->pos[2] - 200;
        colors[1] = (colors[0] = 0xFFFF0000);
        colors[3] = (colors[2] = 0xFF00FF00);
        colors[5] = (colors[4] = 0xFF0000FF);
        ((s32 (*)(NJS_POINT3COL *, s32, s32))*(s32 *)njDrawLine3DSlot)(&lines, 3, 0);
    }
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMoveCursorLine -= 1;
            if (gDebugMoveCursorLine < 5) {
                gDebugMoveCursorLine = 12;
            }
        } else
            if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMoveCursorLine += 1;
            if (gDebugMoveCursorLine >= 13) {
                gDebugMoveCursorLine = 5;
            }
        }
        switch ((s16) (gDebugMoveCursorLine - 5)) {
            case 0:
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                gDebugMoveTarget += 1;
                if (gDebugMoveTarget >= 2) {
                    gDebugMoveTarget = 0;
                }
            }
                break;
            case 1:
                if (gFieldPad->pressed & PAD_LEFT) {
                move->id -= 1;
                if (move->id <= 0) {
                    move->id = 0xFF;
                }
            }
                if (gFieldPad->pressed & PAD_RIGHT) {
                move->id += 1;
                if (move->id >= 0x100) {
                    move->id = 1;
                }
            }
                break;
            case 2:
            case 3:
            case 4: {
                s32 axis = gDebugMoveCursorLine - 7;
                if (gFieldPad->pressed & PAD_LEFT) {
                    if (gFieldPad->pressed & PAD_TRIGGER_R) {
                        move->pos[axis] -= 100;
                    } else {
                        move->pos[axis] -= 10;
                    }
                    if (move->pos[axis] < (-8000)) {
                        move->pos[axis] = 8000;
                    }
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    if (gFieldPad->pressed & PAD_TRIGGER_R) {
                        move->pos[axis] += 100;
                    } else {
                        move->pos[axis] += 10;
                    }
                    if (move->pos[axis] > 8000) {
                        move->pos[axis] = -8000;
                    }
                }
                break;
            }
            case 5:
                if (gFieldPad->pressed & PAD_LEFT) {
                move->frames -= 1;
                if (move->frames < 0) {
                    move->frames = 0x100;
                }
            }
                if (gFieldPad->pressed & PAD_RIGHT) {
                move->frames += 1;
                if (move->frames >= 0x101) {
                    move->frames = 1;
                }
            }
                break;
            case 6:
                if (found) {
                f32 pos[3];
                f32 frames;
                pos[0] = move->pos[0];
                pos[1] = move->pos[1];
                pos[2] = move->pos[2];
                frames = move->frames;
                if ((gFieldPad->pressed & PAD_RIGHT) || (gFieldPad->held & PAD_B)) {
                    if (gDebugMoveTarget == 0) {
                        if (frames == 0.0f) {
                            character->model->position[0] = pos[0];
                            character->model->position[1] = pos[1];
                            character->model->position[2] = pos[2];
                        } else {
                            FldObjMoveTo(character, pos, 0, frames);
                        }
                    } else {
                        if (frames == 0.0f) {
                            object->model->pos[0] = pos[0];
                            object->model->pos[1] = pos[1];
                            object->model->pos[2] = pos[2];
                        } else {
                            FldObjMoveToDirect(object, pos, 0, frames);
                        }
                    }
                }
            }
                break;
            case 7:
                if (gFieldPad->pressed & PAD_LEFT) {
                move->angle -= 1;
                if (move->angle < (-180)) {
                    move->angle = 179;
                }
            }
                if (gFieldPad->pressed & PAD_RIGHT) {
                move->angle += 1;
                if (move->angle >= 180) {
                    move->angle = -180;
                }
            }
                if (gFieldPad->pressed & PAD_B) {
                if (found == 1) {
                    if (gDebugMoveTarget == 0) {
                        character->angle = (move->angle * 65536.0) / 360.0;
                    } else {
                        object->direction = (move->angle * 65536.0) / 360.0;
                    }
                }
            }
                break;
        }
    }
}

/* the rain editor */
void DebugRainPage(void) {
    RainSetup setup;
    RainState state;
    RainCounts counts;

    njPrint(0xA0002, STR_0023F6F0);
    if (FieldGetState() == 2) {
        FldRainGetSetup(&setup, &state);
        FldRainGetFlags(&counts);
        if (setup.value[0] <= 0.0f) {
            njPrint(0x30005, gDebugRainStartText);
        } else {
            njPrint(0x30005, gDebugRainStopText);
        }
        njPrint(0x30006, STR_0023F700, (s32)setup.value[0]);
        njPrint(0x30007, STR_0023F710, setup.value[1]);
        njPrint(0x30008, STR_0023F728, setup.value[2]);
        njPrint(0x30009, STR_0023F740, setup.value[3]);
        njPrint(0x3000A, STR_0023F758, setup.value[4]);
        njPrint(0x3000B, STR_0023F770, setup.value[5]);
        njPrint(0x3000C, STR_0023F788, setup.value[6]);
        njPrint(0x3000D, STR_0023F7A0, setup.value[7]);
        njPrint(0x3000E, STR_0023F7B8, setup.value[8]);
        njPrint(0x3000F, STR_0023F7D0, setup.value[9]);
        njPrint(0x30010, STR_0023F7E8, setup.value[10]);
        njPrint(0x30011, STR_0023F800, (s32)setup.value[11]);
        njPrint(0x30012, STR_0023F810, (s32)setup.value[12]);
        njPrint(0x30013, STR_0023F820, (s32)setup.value[13]);
        njPrint(0x30014, STR_0023F830, (s32)setup.value[14]);
        njPrint(0x30015, STR_0023F840, counts.value[0]);
        njPrint(0x30016, STR_0023F850, counts.value[1]);
        njPrint(0x30017, STR_0023F860, counts.value[2]);
        njPrint(0x30018, STR_0023F870, counts.value[3]);
        njPrint(0x30019, STR_0023F880, counts.value[4]);
        njPrint(0x3001A, STR_0023F890, counts.value[5]);
        njPrintC(gDebugRainCursor | 0x20000, gDebugEditCursorMark);
        njPrint(0x180011, STR_0023F8A0, (s32)state.x);
        njPrint(0x180012, STR_0023F8B0, (s32)state.y);
        if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugRainCursor -= 1;
                if (gDebugRainCursor < 5) {
                    gDebugRainCursor = 26;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugRainCursor += 1;
                if (gDebugRainCursor >= 27) {
                    gDebugRainCursor = 5;
                }
            }
            if (gDebugRainCursor >= 7 && gDebugRainCursor <= 20) {
                s32 i = gDebugRainCursor - 6;

                if (gFieldPad->pressed & PAD_LEFT) {
                    setup.value[i] -= 1.0f;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup.value[i] += 1.0f;
                }
                FldRainSetSetup(&setup, 0xFFFF);
            }
            if (gDebugRainCursor >= 21 && gDebugRainCursor <= 26) {
                s32 i = gDebugRainCursor - 21;

                if (gFieldPad->pressed & PAD_LEFT) {
                    counts.value[i] -= 1;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    counts.value[i] += 1;
                }
                FldRainSetFlags(&counts, 0xFFFF);
            }
            if (gDebugRainCursor == 5 && (gFieldPad->pressed & (PAD_B | PAD_RIGHT))) {
                if (setup.value[0] <= 0.0f) {
                    setup.value[9] = setup.value[13];
                    FldRainStart(&setup);
                } else {
                    FldRainFree();
                }
                gDebugRainCursor = 5;
            }
        }
    }
}

/* "Flare": the lens flare editor */
void DebugFlarePage(void) {
    FlareSetup setup;
    FlareSize size;
    FlareColor color;
    u16 mask;
    u16 on;
    s16 level;
    s16 bit;
    s32 scaled;

    FldLensFlareGet(&mask, &on, &setup, &size);
    level = FldLensFlareGetLevel();
    njPrint(0xA0002, STR_0023F8C0);
    if (FieldGetState() == 2) {
        njPrintC(gDebugFlareCursor | 0x20000, gDebugEditCursorMark);
        njPrint(0x30005, STR_0023F8D0, (s16)on);
        njPrint(0x30006, STR_0023F8E0, level);
        njPrint(0x30007, STR_0023F8F0, setup.value[0]);
        njPrint(0x30008, STR_0023F908, setup.value[1]);
        njPrint(0x30009, STR_0023F920, setup.value[2]);
        njPrint(0x3000A, STR_0023F938, setup.value[3]);
        njPrint(0x3000B, STR_0023F950, size.value[0]);
        njPrint(0x3000C, STR_0023F968, size.value[1]);
        njPrint(0x3000D, STR_0023F980, gDebugFlareIndex);
        bit = ((s16)mask >> gDebugFlareIndex) & 1;
        FldLensFlareGetColor(gDebugFlareIndex, &color);
        scaled = color.value[2] * (level / 255.0f);
        njPrint(0x5000E, STR_0023F990, bit);
        njPrint(0x5000F, STR_0023F9A0, color.value[0]);
        njPrint(0x50010, STR_0023F9B0, color.value[1]);
        njPrint(0x50011, STR_0023F9C0, color.value[2], scaled);
        njPrint(0x50012, STR_0023F9D8, color.value[3]);
        if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugFlareCursor -= 1;
                if (gDebugFlareCursor < 5) {
                    gDebugFlareCursor = 17;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugFlareCursor += 1;
                if (gDebugFlareCursor >= 18) {
                    gDebugFlareCursor = 5;
                }
            }
            switch (gDebugFlareCursor) {
            case 5:
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    on ^= 1;
                    FldLensFlareSetOn(on);
                }
                break;
            case 6:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    level += 1;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    level -= 1;
                }
                FldLensFlareSetLevel(level);
                break;
            case 7:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup.value[0] += 0.01f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    setup.value[0] -= 0.01f;
                }
                FldLensFlareSet(&setup);
                break;
            case 8:
            case 9:
            case 10: {
                s32 i = gDebugFlareCursor - 7;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup.value[i] += 1.0f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    setup.value[i] -= 1.0f;
                }
                FldLensFlareSet(&setup);
                break;
            }
            case 11:
            case 12: {
                s32 i = gDebugFlareCursor - 11;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    size.value[i] += 1.0f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    size.value[i] -= 1.0f;
                }
                FldLensFlareSetOffset(&size);
                break;
            }
            case 13:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    if (gDebugFlareIndex < 7) {
                        gDebugFlareIndex += 1;
                    }
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    if (gDebugFlareIndex > 0) {
                        gDebugFlareIndex -= 1;
                    }
                }
                break;
            case 14:
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    mask ^= 1 << gDebugFlareIndex;
                    FldLensFlareSetMask(mask);
                }
                break;
            case 15:
            case 16:
            case 17:
            case 18: {
                s32 i = gDebugFlareCursor - 15;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    color.value[i] += 1;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    color.value[i] -= 1;
                }
                FldLensFlareSetColor(gDebugFlareIndex, &color);
                break;
            }
            }
        }
    }
}
