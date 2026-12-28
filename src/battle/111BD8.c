#include "common.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[2];
    s16 stickX;             /* +0x1C */
    s16 stickY;             /* +0x1E */
    u32 unk20[5];
} Pad00111BD8;
extern volatile u32 D_00108040;
extern Pad00111BD8 D_00161808[];
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern char D_00166B00[];
extern char D_00166B10[];
extern char D_00166B20[];
extern char D_00166B30[];
extern void func_00111DE8(void);
extern void func_00112348(void);
extern void func_001136B0(void);
extern void func_0010E350(s32, s32);

void func_00111BD8(void) {
    switch (((s32) D_00108040) & 0xFFF0) {
        case 0x1210:
            func_00111DE8();
            return;
        case 0x1220:
            func_00112348();
            return;
        case 0x1230:
            func_001136B0();
            return;
    }
    if (D_00161808[1].pressed & 0x10) {
        if ((--D_00164B2C) < 0) {
            D_00164B2C = 2;
        }
    } else
        if (D_00161808[1].pressed & 0x20) {
        if ((++D_00164B2C) >= 3) {
            D_00164B2C = 0;
        }
    }
    if (D_00161808[1].pressed & 4) {
        switch (D_00164B2C) {
            case 0:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1210;
                D_00164B2C = 0;
                break;
            case 1:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1220;
                D_00164B2C = 0;
                break;
            case 2:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1230;
                D_00164B2C = 0;
                break;
        }
    }
    (*((s32 (**)(s32, const char *, ...)) 0x100810))(0x10007, D_00166B00);
    func_0010E350(1, D_00164B2C + 9);
    (*((s32 (**)(s32, const char *, ...)) 0x100810))(0x30009, D_00166B10);
    (*((s32 (**)(s32, const char *, ...)) 0x100810))(0x3000A, D_00166B20);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x3000B, D_00166B30);
}

typedef struct {
    u8 pad0[0x48];
    s32 state;              /* +0x48 */
    u8 pad4C[4];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[4];
    s32 unk60;
    u8 pad64[0xC];
    f32 unk70;
    s32 unk74;
    u8 pad78[8];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x34];
    s32 unkC0;
    u8 padC4[4];
    f32 unkC8;
    u8 padCC[4];
    f32 unkD0;
    u8 padD4[4];
    s32 unkD8;
    u8 padDC[0x178];
} Unit00111DE8;

typedef struct {
    u8 pad0[0x30];
    s32 angle;              /* +0x30 */
} Camera00111DE8;

extern Unit00111DE8 D_00161B18[];
extern Camera00111DE8 D_001656E8;
extern s32 D_00165648;
extern char D_00166B40[];
extern char D_00166B50[];
extern char D_00166B60[];
extern char D_00166B70[];
extern char D_00166B80[];
extern char D_00166B90[];
extern char D_00166BA0[];
extern char D_00166BB0[];
extern char D_00166BC0[];
extern char D_00166BD8[];
extern char D_00166BE8[];
extern char D_00166C10[];
extern char D_00166C20[];

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)
#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)
#define SQRT (*(f32 (**)(f32))0x100A4C)
#define ATAN (*(f32 (**)(f32, f32))0x10190C)
#define STICK_ANGLE ((s32)(ATAN(D_00161808[1].stickY, D_00161808[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH SQRT(D_00161808[1].stickY * D_00161808[1].stickY + D_00161808[1].stickX * D_00161808[1].stickX)

/* The debug menu's page for moving the units about. */
void func_00111DE8(void) {
    Unit00111DE8 *unit;
    f32 step;
    f32 sine;
    f32 cosine;

    unit = &D_00161B18[D_00164B30];
    if (D_00161808[1].held & 0x200) {
        sine = SIN(STICK_ANGLE - D_001656E8.angle);
        cosine = COS(STICK_ANGLE - D_001656E8.angle);
        unit->x -= STICK_LENGTH * cosine * 0.0625f;
        unit->z -= STICK_LENGTH * sine * 0.0625f;
    }
    if (D_00161808[1].pressed & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 4;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 5) {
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
            if (step < 0.0f) {
                if (--D_00164B30 < 0) {
                    D_00164B30 = 11;
                }
            } else {
                if (++D_00164B30 >= 12) {
                    D_00164B30 = 0;
                }
            }
            unit = &D_00161B18[D_00164B30];
            break;
        case 1:
            unit->x += step * 10.0f;
            break;
        case 2:
            unit->y += step * 10.0f;
            break;
        case 3:
            unit->z += step * 10.0f;
            break;
        case 4:
            unit->unk70 += step * 10.0f;
            break;
        }
    }
    PRINT(0x10007, D_00166B40);
    func_0010E350(1, D_00164B2C + 9);
    PRINT(0x30009, D_00166B50, D_00164B30);
    PRINT(0x3000A, D_00166B60, unit->x);
    PRINT(0x3000B, D_00166B70, unit->y);
    PRINT(0x3000C, D_00166B80, unit->z);
    PRINT(0x3000D, D_00166B90, unit->unk70);
    PRINT(0x3000F, D_00166BA0, unit->state);
    PRINT(0x30010, D_00166BB0, unit->unk74);
    PRINT(0x30011, D_00166BC0, unit->unk50, unit->unk54);
    PRINT(0x170011, D_00166BD8, unit->unk60);
    PRINT(0x30012, D_00166BE8, unit->unkC0, unit->unkC8, unit->unkD0, unit->unkD8);
    ((void (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x30013, D_00166C10, unit->unk58);
    ((void (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x170013, D_00166C20, D_00165648);
}
