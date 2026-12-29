#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_01400EA8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    M(s32, a1, 0xe0)++;
    v8 = 128;
    v18 = 0;
    v10 = (a1 + 0x114);
    v14 = (a1 + 0xd14);
    while (((u32)v10 < v14)) {
        if (0.0f < M(f32, v10, 0x10)) {
            M(s32, v10, 0xc)++;
            M(f32, v10, 0x10) = (M(f32, v10, 0x10) - 0.03125f);
            M(f32, v10, 0x14) = (M(f32, v10, 0x14) - 0.015625f);
        } else if (!((M(s32, a1, 0xdc) || (v18 > 0)) || !((M(s32, a0, 0x4c)) & 1))) {
            *(Block12 *)v10 = M(Block12, a1, 252);
            M(f32, v10, 0x10) = 1.0f;
            M(f32, v10, 0x14) = 1.0f;
            M(s32, v10, 0xc) = ((s32)((((f32)(syRand())) / 32768.0f) * 32.0f));
            v18 = (v18 + 1);
        } else {
            v8 = (v8 - 1);
        }
        v10 = (v10 + 24);
    }
    vC = 1;
    v18 = (a1 + 0xd14);
    switch (*(s32 *)v18) {
    case 0:
        break;
    case 1:
        M(s32, v18, 0x4) = 120;
        M(f32, v18, 0x18) = 1.0f;
        (*(s32 *)v18)++;
    case 2:
        if (((M(s32, a0, 0x4c)) & 1)) {
            M(s32, v18, 0x14) = ((M(s32, v18, 0x14)) + 0x2c16);
        }
        M(s32, v18, 0x4)--;
        if (!(M(s32, v18, 0x4))) {
            if (M(s32, a1, 0xec) != -1) {
                sdStop(M(s32, a1, 0xec));
            }
            if (M(s32, a1, 0xf0) != -1) {
                sdStop(M(s32, a1, 0xf0));
            }
        }
        if (M(s32, v18, 0x4) < 0) {
            M(f32, v18, 0x18) = (M(f32, v18, 0x18) - 0.025f);
            if (M(f32, v18, 0x18) < 0.0f) {
                (*(s32 *)v18)++;
            }
        }
        break;
    case 3:
        vC = (vC - 1);
        break;
    }
    switch (M(s32, a1, 0xdc)) {
    case 0:
        M(f32, a1, 0xfc) = (M(f32, a1, 0xfc) + (M(f32, a1, 0x108) * 3e+01f));
        M(f32, a1, 0x100) = (M(f32, a1, 0x100) + (M(f32, a1, 0x10c) * 3e+01f));
        M(f32, a1, 0x104) = (M(f32, a1, 0x104) + (M(f32, a1, 0x110) * 3e+01f));
        M(f32, a1, 0xf4) = (M(f32, a1, 0xf4) - 3e+01f);
        if (M(f32, a1, 0xf4) < 0.0f) {
            BtlUnitHitAreaTargets(a0, 0);
            BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 30);
            M(s32, a1, 0xd14)++;
            if (M(s32, a1, 0xe8) != -1) {
                sdStop(M(s32, a1, 0xe8));
            }
            M(s32, a1, 0xec) = SePlayHeld(0x619, (a1 + 252));
            M(s32, a1, 0xf0) = SePlayHeld(0x61f, (a1 + 252));
            M(s32, a1, 0xe0) = 0;
            M(s32, a1, 0xdc)++;
        }
        break;
    case 1:
        if (!(v8 || vC)) {
            CameraStart(1, 64, 0, 0);
            M(s32, a1, 0xe0) = 0;
            M(s32, a1, 0xdc)++;
        }
        break;
    case 2:
        if (M(s32, a1, 0xe0) == 30) {
            M(s32, a0, 0x54)++;
        }
        break;
    }
}
