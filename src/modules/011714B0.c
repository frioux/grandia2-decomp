#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_011714B0(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 48);
    if (M(f32, v8, 0x1c) < 1.0f) {
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 0.03125f);
        if (M(f32, v8, 0x1c) < 0.0f) {
            M(s32, v8, 0x1c) = 0;
        }
    }
    if (M(s32, v8, 0x20) <= M(s32, v8, 0x24)) {
        vC = (((f32)(M(s32, v8, 0x20))) / ((f32)(M(s32, v8, 0x24))));
        v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
        M(f32, v8, 0x10) = (((M(f32, v10, 0x80) - *(f32 *)v8) * vC) + *(f32 *)v8);
        M(f32, v8, 0x14) = ((((-(M(f32, v8, 0x4))) * vC) + M(f32, v8, 0x4)) + (njSin(((s32)(vC * 32768.0f))) * 1e+02f));
        M(f32, v8, 0x18) = (((M(f32, v10, 0x88) - M(f32, v8, 0x8)) * vC) + M(f32, v8, 0x8));
        M(s32, v8, 0xc) = ((s32)((((double)(atan2f((M(f32, *(s32 *)v4, 0xc) - M(f32, v8, 0x14)), M(f32, v8, 0x34)))) * 65536.0) / 6.283184));
        if (M(s32, v8, 0x20) == M(s32, v8, 0x24)) {
            M(s32, v8, 0x38) = SePlayHeld(0x63f, (v8 + 16));
            M(s32, v8, 0x3c) = SePlayHeld(0x640, (v8 + 16));
            M(s32, v8, 0xc) = 0x4000;
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 0.03125f);
            M(f32, v8, 0x30) = 1.0f;
            M(s32, v8, 0x2c) = 0;
            M(s32, v8, 0x28) = 0;
        }
    }
    M(s32, v8, 0x20)++;
    if (0.0f < M(f32, v8, 0x30)) {
        if (M(s32, v8, 0x28) < 6) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 0.05f);
        } else if (M(s32, v8, 0x28) < 20) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 0.007142857f);
        } else if (M(s32, v8, 0x28) < 40) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 0.025f);
        } else if (M(s32, v8, 0x28) < 60) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 0.005f);
        } else {
            if (M(s32, v8, 0x28) == 60) {
                BtlHitResolve(a0, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), ((M(s32, a0, 0xa8)) + 0x8000));
            }
            M(f32, v8, 0x30) = (M(f32, v8, 0x30) - 0.05f);
        }
        M(s32, v8, 0x28)++;
    }
}
