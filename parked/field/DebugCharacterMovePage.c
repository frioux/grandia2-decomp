/* PARKED at score 426: register allocation and instruction order differ. */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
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
typedef struct  {
    u8 pad0[0x20];
    s32 angle;
    Model *model;
} Object;
typedef struct  {
    f32 *points;
    s32 *colors;
    s32 unk8;
    s32 count;
} Lines;
extern s16 D_00236C5E;
extern s16 D_00236C60;
extern Move D_00236C68;
extern Move D_00236C78;
extern char D_0023F390[];
extern Character *func_001D5238(s32);
extern s32 func_001F7758(Character *, f32 *, s32, f32);
extern s32 func_001F78D0(Object *, f32 *, s32, f32);
extern s32 FieldGetState(void);
extern Object *func_0020D248(s32);

void DebugCharacterMovePage(void) {
    Character *character;
    Object *object;
    Move *move;
    s32 found;
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xA0002, STR_0023F5F8);
    if (FieldGetState() != 2) {
        return;
    }
    if (D_00236C60 == 0) {
        ((s32 (*)()) (*((s32 *) 0x100810)))(0x30005, STR_0023F608, 0);
        do {
            move = &D_00236C68;
        }
        while (0);
        character = func_001D5238(move->id);
        found = character != ((void *) 0);
    } else {
        ((s32 (*)()) (*((s32 *) 0x100810)))(0x30005, STR_0023F620, 0);
        move = &D_00236C78;
        do {
            object = func_0020D248(move->id);
        }
        while (0);
        found = object != ((void *) 0);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30006, STR_0023F638, move->id);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30007, STR_0023F648, move->pos[0]);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30008, STR_0023F658, move->pos[1]);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, STR_0023F668, move->pos[2]);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, STR_0023F678, move->frames);
    if (!found) {
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, STR_0023F688);
    } else {
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, STR_0023F6A8);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, STR_0023F6B0, move->angle);
    ((s32 (*)(s32, const char *)) (*((s32 *) 0x100818)))(D_00236C5E | 0x20000, D_0023F390);
    {
        Lines lines;
        f32 points[6][3];
        s32 colors[6];
        lines.points = points[0];
        lines.colors = colors;
        lines.count = 6;
        lines.unk8 = 0;
        points[0][0] = move->pos[0] + 200;
        points[0][1] = move->pos[1];
        points[0][2] = move->pos[2];
        points[1][0] = move->pos[0] - 200;
        points[1][1] = move->pos[1];
        points[1][2] = move->pos[2];
        points[2][0] = move->pos[0];
        points[2][1] = move->pos[1] + 200;
        points[2][2] = move->pos[2];
        points[3][0] = move->pos[0];
        points[3][1] = move->pos[1] - 200;
        points[3][2] = move->pos[2];
        points[4][0] = move->pos[0];
        points[4][1] = move->pos[1];
        points[4][2] = move->pos[2] + 200;
        points[5][0] = move->pos[0];
        points[5][1] = move->pos[1];
        points[5][2] = move->pos[2] - 200;
        colors[0] = (colors[1] = 0xFFFF0000);
        colors[2] = (colors[3] = 0xFF00FF00);
        colors[4] = (colors[5] = 0xFF0000FF);
        ((s32 (*)(Lines *, s32, s32)) (*((s32 *) 0x1005D8)))(&lines, 3, 0);
    }
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236C5E -= 1;
            if (D_00236C5E < 5) {
                D_00236C5E = 12;
            }
        } else
            if (gFieldPad->pressed & 0x20) {
            D_00236C5E += 1;
            if (D_00236C5E >= 13) {
                D_00236C5E = 5;
            }
        }
        switch (D_00236C5E - 5) {
            case 0:
                if (gFieldPad->pressed & 0xC0) {
                D_00236C60 += 1;
                if (D_00236C60 >= 2) {
                    D_00236C60 = 0;
                }
            }
                break;
            case 1:
                if (gFieldPad->pressed & 0x40) {
                move->id -= 1;
                if (move->id <= 0) {
                    move->id = 0xFF;
                }
            }
                if (gFieldPad->pressed & 0x80) {
                move->id += 1;
                if (move->id >= 0x100) {
                    move->id = 1;
                }
            }
                break;
            case 2:
            case 3:
            case 4: {
                s32 axis = D_00236C5E - 7;
                if (gFieldPad->pressed & 0x40) {
                    if (gFieldPad->pressed & 0x10000) {
                        move->pos[axis] -= 100;
                    } else {
                        move->pos[axis] -= 10;
                    }
                    if (move->pos[axis] < (-8000)) {
                        move->pos[axis] = 8000;
                    }
                }
                if (gFieldPad->pressed & 0x80) {
                    if (gFieldPad->pressed & 0x10000) {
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
                if (gFieldPad->pressed & 0x40) {
                move->frames -= 1;
                if (move->frames < 0) {
                    move->frames = 0x100;
                }
            }
                if (gFieldPad->pressed & 0x80) {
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
                if ((gFieldPad->pressed & 0x80) || (gFieldPad->held & 2)) {
                    if (D_00236C60 == 0) {
                        if (frames == 0.0f) {
                            character->model->position[0] = pos[0];
                            character->model->position[1] = pos[1];
                            character->model->position[2] = pos[2];
                        } else {
                            func_001F7758(character, pos, 0, frames);
                        }
                    } else {
                        if (frames == 0.0f) {
                            object->model->position[0] = pos[0];
                            object->model->position[1] = pos[1];
                            object->model->position[2] = pos[2];
                        } else {
                            func_001F78D0(object, pos, 0, frames);
                        }
                    }
                }
            }
                break;
            case 7:
                if (gFieldPad->pressed & 0x40) {
                move->angle -= 1;
                if (move->angle < (-180)) {
                    move->angle = 179;
                }
            }
                if (gFieldPad->pressed & 0x80) {
                move->angle += 1;
                if (move->angle >= 180) {
                    move->angle = -180;
                }
            }
                if (gFieldPad->pressed & 2) {
                if (found == 1) {
                    if (D_00236C60 == 0) {
                        character->angle = (move->angle * 65536.0) / 360.0;
                    } else {
                        object->angle = (move->angle * 65536.0) / 360.0;
                    }
                }
            }
                break;
        }
    }
}
