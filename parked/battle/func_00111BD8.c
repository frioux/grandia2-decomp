/* Parked: score 195. One load of D_00108040 is shared by the three cases on the disc only in part. */
#include "common.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;            /* +0x10 */
    u32 unk14[8];
} Pad00111BD8;

extern u32 D_00108040;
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

/* The debug menu's first page: chooses which of the three pages is open. */
void func_00111BD8(void) {
    switch ((s32)D_00108040 & 0xFFF0) {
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
        if (--D_00164B2C < 0) {
            D_00164B2C = 2;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 3) {
            D_00164B2C = 0;
        }
    }
    if (D_00161808[1].pressed & 4) {
//{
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
//|
        switch (D_00164B2C) {
        case 0:
            D_00164B28 = 0;
            D_00108040 |= 0x1210;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        case 1:
            D_00164B28 = 0;
            D_00108040 |= 0x1220;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        case 2:
            D_00164B28 = 0;
            D_00108040 |= 0x1230;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        }
    }
//|
        switch (D_00164B2C) {
        case 0:
            D_00108040 |= 0x1210;
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        case 1:
            D_00108040 |= 0x1220;
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        case 2:
            D_00108040 |= 0x1230;
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00164B2C = 0;
            break;
        }
    }
//|
        switch (D_00164B2C) {
        case 0:
            D_00164B28 = 0;
            D_00108040 |= 0x1210;
            break;
        case 1:
            D_00164B28 = 0;
            D_00108040 |= 0x1220;
            break;
        case 2:
            D_00164B28 = 0;
            D_00108040 |= 0x1230;
            break;
        default:
            goto out;
        }
        D_00164B30 = 0;
        D_00164B2C = 0;
    }
out:
//}
    ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x10007, D_00166B00);
    func_0010E350(1, D_00164B2C + 9);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x30009, D_00166B10);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x3000A, D_00166B20);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)(0x3000B, D_00166B30);
}
