/* parked, score 75: registers only (the disc keeps the address of gFieldPad in a3) */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

typedef struct  {
    u8 pad0[0x24];
    u8 count[800];
} SaveCounts;
extern SaveCounts *D_0023A358;
extern s32 D_00236B64;
extern s8 D_00246600;
extern s32 D_00246610;
extern void func_001A3FE0(s32, s32);

void func_00186F10(void) {
    DebugPad *new_var;
    SaveCounts *save = D_0023A358;
    new_var = gFieldPad;
    if (new_var->pressed & 0x40) {
        D_00236B64 -= 1;
    }
    if (gFieldPad->pressed & 0x80) {
        D_00236B64 += 1;
    }
    if (new_var->pressed & 0x10) {
        save->count[D_00236B64] += 1;
    }
    if (gFieldPad->pressed & 0x20) {
        save->count[D_00236B64] -= 1;
    }
    if (((s8) save->count[D_00236B64]) < 0) {
        save->count[D_00236B64] = 0;
    }
    if (((s8) save->count[D_00236B64]) >= 100) {
        save->count[D_00236B64] = 99;
    }
    if (gFieldPad->pressed & 0x400) {
        D_00246610 ^= 1;
    }
    if (gFieldPad->held & 0x200) {
        if (new_var->pressed & 0x20000) {
            D_00246600 = 0;
        }
    } else {
        if (new_var->pressed & 0x10000) {
            D_00236B64 += 50;
        }
        if (new_var->pressed & 0x20000) {
            D_00236B64 -= 50;
        }
    }
    if (D_00236B64 < 0) {
        D_00236B64 = 799;
    }
    if (D_00236B64 >= 800) {
        D_00236B64 = 0;
    }
    if (gFieldPad->pressed & 0x100C0) {
        func_001A3FE0(D_00236B64, 0);
    }
}
