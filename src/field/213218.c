#include "common.h"

extern s32 D_00249310;
extern s32 D_0024930C;

void func_00213218(void) {
    D_00249310 = 0;
    D_0024930C = 0;
}

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x12];
    s16 turn;
} S213230;

typedef struct {
    u8 pad0[0x54];
    s32 pitch;
} S213230B;

void func_00213230(S213230 *arg0, S213230B *arg1) {
    s32 v = arg1->pitch;

    if (arg0->flags & 0x200) {
        if (arg0->turn >= 0x33) {
            v += 0xB6;
        }
        if (arg0->turn < -0x32) {
            v -= 0xB6;
        }
    }
    if (v < -0x8000) {
        v = -0x8000;
    }
    if (v > 0x8000) {
        v = 0x8000;
    }
    arg1->pitch = v;
}
