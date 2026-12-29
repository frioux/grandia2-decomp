#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01244DB8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x40];
    f32 v60[4];
    s32 v70;
    s32 pad74;
    s32 v78;
    f32 v7C;
    s32 v80;
    s32 v84;
    M(s32, a1, 0x148)++;
    switch (M(s32, a0, 0x4c)) {
    case 58:
        M(s32, a1, 0x158)++;
        BtlCamShakeStart(24, 0.0f, 0.0f, 4.0f, 0.0f, 1);
        vC = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        v8 = *(s32 *)btlUnitsPtr;
        while (vC) {
            if (vC & 1) {
                v14 = ((M(s32, a0, 0x120)) + 220 + ((M(s32, a0, 0x74)) * 60));
                v18 = (M(s8, v14, 0x33) > 0 ? ((((M(s8, v14, 0x32)) + 1) << 8) + 3) : 3);
                UnitHitReaction(v8, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88)))) * 65536.0) / 6.283184)), 0.0f, v18);
            }
            vC = ((u32)vC >> 1);
            v8 = (v8 + 0x254);
        }
        break;
    case 104:
        M(s32, a1, 0x190)++;
        BtlCamShakeStart(32, 0.0f, 0.0f, 4.0f, 0.0f, 1);
        BtlUnitHitAreaTargets(a0, 0);
        break;
    }
    v10 = 2;
    v18 = (a1 + 0x158);
    v14 = (a1 + 0x1c8);
    while ((u32)v18 < v14) {
        M(s32, v18, 0x4)++;
        switch (*(s32 *)v18) {
        case 0:
            break;
        case 1:
            M(Block12, v18, 8) = *(Block12 *)UnitPartPosition(*(s32 *)a0, M(s32, v18, 0x20));
            njUnitMatrix(((u8 *)v20));
            njRotateXYZ(((u8 *)v20), M(s32, v18, 0x30), M(s32, v18, 0x34), 0);
            *(s32 *)&v60[0] = 0;
            *(s32 *)&v60[1] = 0;
            v60[2] = 1.0f;
            njCalcPoint(((u8 *)v20), ((u8 *)v60), (v18 + 20));
            M(s32, v18, 0x18) = 0;
            njUnitVector((v18 + 20));
            M(s32, v18, 0x24) = 0;
            M(s32, v18, 0x28) = 0;
            M(f32, v18, 0x2c) = 1.5f;
            M(s32, v18, 0x4) = 0;
            (*(s32 *)v18)++;
            break;
        case 2:
            M(f32, v18, 0x24) = (M(f32, v18, 0x24) + 0.017857144f);
            if (M(s32, v18, 0x4) < 33) {
                M(f32, v18, 0x28) = 1.0f;
            } else if (M(s32, v18, 0x4) < 57) {
                M(f32, v18, 0x28) = ((njCos(((((M(s32, v18, 0x4)) - 32) * 0x8000) / 24)) * 0.5f) + 0.5f);
            } else {
                M(s32, v18, 0x4) = 0;
                (*(s32 *)v18)++;
            }
            M(f32, v18, 0x2c) = ((njSin((((M(s32, v18, 0x4)) * 0x4000) / 56)) * 3.5f) + 1.5f);
            break;
        case 3:
            v10 = (v10 - 1);
            break;
        }
        v18 = (v18 + 56);
    }
    v78 = 0;
    v18 = (a1 + 0x1c8);
    v14 = (a1 + 0xcc8);
    while ((u32)v18 < v14) {
        M(s32, v18, 0x4)++;
        switch (*(s32 *)v18) {
        case 0:
            if (v78 <= 0) {
                if (!((M(s32, a0, 0x4c) < 54) || !(M(s32, a0, 0x4c) < 71))) {
                    v84 = 1;
                } else if (!((M(s32, a0, 0x4c) < 99) || !(M(s32, a0, 0x4c) < 113))) {
                    v84 = -1;
                } else {
                    v84 = 0;
                }
                if (v84) {
                    v7C = 3e+02f;
                    if (v84 > 0) {
                        v70 = UnitPartPosition(*(s32 *)a0, 1);
                        v80 = ((M(s32, a0, 0xa8)) + 0x8000 + (((M(s32, a0, 0x4c)) - 54) * 0xc00));
                    } else {
                        v70 = UnitPartPosition(*(s32 *)a0, 1);
                        v80 = ((M(s32, a0, 0xa8)) + 0x8000 - ((((M(s32, a0, 0x4c)) - 98) * 0xc000) / 14));
                    }
                    M(f32, v18, 0x8) = (*(f32 *)v70 + (njSin(v80) * v7C));
                    M(s32, v18, 0xc) = 0;
                    M(f32, v18, 0x10) = (M(f32, v70, 0x8) + (njCos(v80) * v7C));
                    M(f32, v18, 0x14) = (njSin(v80) - njSin((v80 - (v84 * 0x71c))));
                    M(s32, v18, 0x18) = 0;
                    M(f32, v18, 0x1c) = (njCos(v80) - njCos((v80 - (v84 * 0x71c))));
                    njUnitVector((v18 + 20));
                    M(f32, v18, 0x14) = (M(f32, v18, 0x14) * 128.0f);
                    M(f32, v18, 0x18) = 3e+01f;
                    M(f32, v18, 0x1c) = (M(f32, v18, 0x1c) * 128.0f);
                    M(s32, v18, 0x20) = 0;
                    M(s32, v18, 0x24) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                    M(s32, v18, 0x28) = ((((u32)((((f32)syRand()) / 32768.0f) * 4.0f)) * 4) | 51);
                    M(s32, v18, 0x4) = 0;
                    (*(s32 *)v18)++;
                    v78 = (v78 + 1);
                }
            }
            break;
        case 1:
            if (M(s32, v18, 0x4) < 48) {
                M(f32, v18, 0x20) = (M(f32, v18, 0x20) + 0.020833334f);
            } else {
                (*(s32 *)v18)++;
            }
            break;
        }
        v18 = (v18 + 44);
    }
    if (!v10) {
        M(s32, a0, 0x54)++;
    }
}
