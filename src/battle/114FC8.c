#include "common.h"
#include "battle.h"
#include "slots.h"

extern void func_00109770(void);

void func_00114FC8(s32 arg0, s32 arg1) {
    if (arg1 == -0x17 || arg1 == -0x21) {
        func_00109770();
    }
}

typedef struct Player00114E50 Player00114E50;

typedef struct {
    u8 pad0[0x14];
    void (*destroy)(Player00114E50 *);
    void (*start)(Player00114E50 *, s32);
    void (*stop)(Player00114E50 *);
    s32 (*getStatus)(Player00114E50 *);
    u8 pad24[4];
    void (*setLoop)(Player00114E50 *, s32);
} PlayerFuncs00114E50;

struct Player00114E50 {
    PlayerFuncs00114E50 *funcs;
};

extern s32 D_00161894;
extern Player00114E50 *btlMoviePlayer;
extern void BattleFree(void *);

typedef struct {
    s32 unk0;
    s32 size;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 workSize;
    s32 unk1C;
    s32 unk20;
} Params00114FF0;

extern s32 D_00161884;
extern Params00114FF0 D_16CB88;
extern void *func_0010F410(s32);
extern void func_00114F88(void);

void func_00114FF0(s32 file, s32 type) {
    if ((D_00161894 != 0) && (D_00161884 == 0)) {
        if (btlMoviePlayer != 0) {
            BattleFree(D_16CB88.buffer);
            btlMoviePlayer->funcs->stop(btlMoviePlayer);
            btlMoviePlayer->funcs->destroy(btlMoviePlayer);
        }
        ((s32 (*)(void *, s32, s32)) *(s32 *)memsetSlot)(&D_16CB88, 0, sizeof(D_16CB88));
        D_16CB88.unk0 = 2;
        D_16CB88.unk1C = 1;
        D_16CB88.size = 0x258000;
        D_16CB88.unk20 = type;
        switch (type) {
            case 0:
            case 1:
            case 2:
                D_16CB88.width = 0x140;
                break;
            default:
                D_16CB88.width = 0x100;
                break;
        }
        D_16CB88.height = 0xF0;
        D_16CB88.unk10 = 4;
        D_16CB88.workSize = ((s32 (*)(Params00114FF0 *)) *(s32 *)func_002564F0_2Slot)(&D_16CB88);
        D_16CB88.buffer = func_0010F410(D_16CB88.workSize);
        btlMoviePlayer = ((Player00114E50 *(*)(Params00114FF0 *)) *(s32 *)func_00256558_2Slot)(&D_16CB88);
        if (btlMoviePlayer == 0) {
            while (1) {
            }
        }
        ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256A70_2Slot)(btlMoviePlayer, 0);
        ((void (*)(void (*)(void), Player00114E50 **)) *(s32 *)func_00256750_2Slot)(func_00114F88, &btlMoviePlayer);
        btlMoviePlayer->funcs->setLoop(btlMoviePlayer, 1);
        ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256BB0Slot)(btlMoviePlayer, 0);
        btlMoviePlayer->funcs->start(btlMoviePlayer, file);
    }
}

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad001151D0;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;                  /* +0x8 */
    f32 y;                  /* +0xC */
    f32 width;              /* +0x10 */
    f32 height;             /* +0x14 */
    f32 scale;              /* +0x18 */
} Screen001151D0;

typedef struct {
    s32 file;
    s32 type;
} Movie001151D0;

extern Pad001151D0 D_00161808[];
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern s32 D_00165C40;
extern Movie001151D0 D_00167410[];
extern Screen001151D0 D_16CBB0;
extern char D_00167420[];
extern char D_00167430[];
extern char D_00167450[];
extern char D_00167468[];
extern char D_00167478[];
extern char D_00167488[];
extern char D_00167498[];
extern char D_001674A8[];
extern char D_001674B8[];
extern char D_001674C8[];
extern char D_001674D8[];
extern void func_00114D80(void);
extern void func_00114E50(void);
extern void func_0010E350(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define CORNER(n, px, py) \
    ((void (*)(Player00114E50 *, s32, f32, f32, f32)) *(s32 *)func_00256BA0_2Slot)(btlMoviePlayer, n, px, py, D_16CBB0.scale)

/* The debug menu's movie player. */
void func_001151D0(void) {
    f32 step;
    s32 status;

    if (D_00161808[1].pressed & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 8;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 9) {
            D_00164B2C = 0;
        }
    } else if (D_00161808[1].pressed & 0xC0) {
        step = 1.0f;
        if (D_00161808[1].held & 4) {
            step = 10.0f;
        }
        if (D_00161808[1].pressed & 0x40) {
            step = -step;
        }
        switch (D_00164B2C) {
        case 0:
            if (D_00161894 == 0) {
                func_00114D80();
            } else {
                func_00114E50();
            }
            break;
        case 1:
            if (step < 0.0f) {
                if (--D_00164B30 < 0) {
                    D_00164B30 = 0;
                }
            } else {
                if (++D_00164B30 > 0) {
                    D_00164B30 = 0;
                }
            }
            break;
        case 2:
            D_16CBB0.unk0 = (s32)((f32)D_16CBB0.unk0 + step);
            if (D_16CBB0.unk0 < 0) {
                D_16CBB0.unk0 = 0;
            } else if (D_16CBB0.unk0 >= 0x100) {
                D_16CBB0.unk0 = 0xFF;
            }
            break;
        case 3:
            D_16CBB0.unk4 = (s32)((f32)D_16CBB0.unk4 + step);
            if (D_16CBB0.unk4 < 0) {
                D_16CBB0.unk4 = 0;
            } else if (D_16CBB0.unk4 >= 0x100) {
                D_16CBB0.unk4 = 0xFF;
            }
            break;
        case 4:
            D_16CBB0.x += step;
            break;
        case 5:
            D_16CBB0.y += step;
            break;
        case 6:
            D_16CBB0.scale += step * 10.0f;
            if (D_16CBB0.scale < 1.0f) {
                D_16CBB0.scale = 1.0f;
            }
            break;
        case 7:
            D_16CBB0.width += step;
            break;
        case 8:
            D_16CBB0.height += step;
            break;
        }
        if (btlMoviePlayer != 0) {
            ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256A90Slot)(btlMoviePlayer, D_16CBB0.unk0);
            ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256AB8Slot)(btlMoviePlayer, D_16CBB0.unk4);
            CORNER(0, D_16CBB0.x, D_16CBB0.y);
            CORNER(1, D_16CBB0.x + D_16CBB0.width, D_16CBB0.y);
            CORNER(2, D_16CBB0.x, D_16CBB0.y + D_16CBB0.height);
            CORNER(3, D_16CBB0.x + D_16CBB0.width, D_16CBB0.y + D_16CBB0.height);
        }
    }
    if (D_00161894 == 0) {
        D_00164B2C = 0;
    }
    if (D_00161808[1].pressed & 4) {
        switch (D_00164B2C) {
        case 0:
            if (D_00161894 == 0) {
                func_00114D80();
            } else {
                func_00114E50();
            }
            break;
        case 1:
            func_00114FF0(D_00167410[D_00164B30].file, D_00167410[D_00164B30].type);
            D_00165C40 = 1;
            break;
        }
    }
    PRINT(0x10007, D_00167420);
    func_0010E350(1, D_00164B2C + 9);
    if (D_00161894 == 0) {
        PRINT(0x30009, D_00167430);
    } else {
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30009, D_00167450);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000A, D_00167468, D_00164B30, D_00167410[D_00164B30].file);
        PRINT(0x3000B, D_00167478, D_16CBB0.unk0);
        PRINT(0x3000C, D_00167488, D_16CBB0.unk4);
        PRINT(0x3000D, D_00167498, D_16CBB0.x);
        PRINT(0x3000E, D_001674A8, D_16CBB0.y);
        PRINT(0x3000F, D_001674B8, D_16CBB0.scale);
        PRINT(0x30010, D_001674C8, D_16CBB0.width);
        PRINT(0x30011, D_001674D8, D_16CBB0.height);
    }
    if (btlMoviePlayer != 0) {
        status = btlMoviePlayer->funcs->getStatus(btlMoviePlayer);
        if (D_00165C40 > 0 && status == 2) {
            if (++D_00165C40 >= 16) {
                btlMoviePlayer->funcs->setLoop(btlMoviePlayer, 0);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256A90Slot)(btlMoviePlayer, D_16CBB0.unk0);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256AB8Slot)(btlMoviePlayer, D_16CBB0.unk4);
                ((void (*)(Player00114E50 *, f32, f32)) *(s32 *)func_00256B00Slot)(btlMoviePlayer, D_16CBB0.x, D_16CBB0.y);
                ((void (*)(Player00114E50 *, f32, f32)) *(s32 *)func_00256B08Slot)(btlMoviePlayer, D_16CBB0.width, D_16CBB0.height);
                ((void (*)(Player00114E50 *, f32)) *(s32 *)func_00256B10Slot)(btlMoviePlayer, D_16CBB0.scale);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256BB0Slot)(btlMoviePlayer, 1);
                D_00165C40 = 0;
            }
        }
    }
}
