#include "common.h"
#include "ninja.h"
#include "slots.h"
#include "field_pad.h"
#include "field_party.h"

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
extern s16 gDebugMoveCursorLine;
extern s16 gDebugMoveTarget;
extern Move gDebugMoveChr;
extern Move gDebugMoveParty;
extern char gDebugEditCursorMark[];
extern Character *ChrTenantFindById(s32);
extern s32 FldObjMoveTo(Character *, f32 *, s32, f32);
extern s32 FldObjMoveToDirect(FieldActor *, f32 *, s32, f32);
extern s32 FieldGetState(void);
extern FieldActor *PartyGetMemberById(s32);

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
