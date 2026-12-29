#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01530E50(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    s32 v10[4];
    s32 v20;
    s32 v24;
    f32 v28;
    s32 pad2C;
    s32 v30[4];
    s32 v40;
    f32 v44;
    f32 v48;
    M(s32, a1, 0x3c)++;
    M(s32, a1, 0x44)++;
    M(s32, a1, 0x80)++;
    M(s32, a1, 0x88)++;
    switch (M(s32, a1, 0x38)) {
    case 0:
        M(s32, a1, 0x3c) = 0;
        break;
    case 1:
        M(s32, a1, 0x40)++;
        SePlayEx(0x5d7, 8, 0, 0);
        SePlayEx(0x5d8, 8, 0, 0);
        *(Block12 *)((u8 *)v10) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
        v10[1] = 0;
        M(s32, a1, 0xa8) = SePlayHeld(0x5d9, ((u8 *)v10));
        M(s32, a1, 0x3c) = 0;
        M(s32, a1, 0x38)++;
        break;
    case 2:
        if (M(s32, a1, 0x3c) == 60) {
            M(s32, a1, 0x7c)++;
            M(s32, a1, 0x84)++;
            v20 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
            M(f32, v20, 0x108) = M(f32, a1, 0x9c);
        }
        break;
    case 3:
        M(s32, a1, 0x40)++;
        M(s32, a1, 0x84)++;
        M(s32, a1, 0x38)++;
        break;
    case 4:
        break;
    case 5:
        M(s32, a0, 0x8)++;
        M(s32, a1, 0x38)++;
        break;
    }
    switch (M(s32, a1, 0x40)) {
    case 0:
        M(s32, a1, 0x44) = 0;
        break;
    case 1:
        v20 = 1;
        v24 = (a1 + 76);
        while (!(v20 > (u32)*(s32 *)(*(s32 *)btlUnitMaskPtr))) {
            if ((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v20) {
                v28 = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[((s32 *)v24 - (s32 *)(a1 + 76))]), 0x70) * 3.0f);
                *(s32 *)v24 = EnvLightAlloc(((v20 ^ 0xffff) | 0x10000));
                EnvLightSetColor(*(s32 *)v24, 1.0f, 1.0f, 0.0f, 0.0f);
                EnvLightSetIntensity(*(s32 *)v24, 0.0f);
                EnvLightSetRange(*(s32 *)v24, v28, v28);
            }
            v20 = (v20 << 1);
            v24 = (v24 + 4);
        }
        M(s32, a1, 0x40)++;
    case 2:
        M(f32, a1, 0x48) = (((f32)(M(s32, a1, 0x44))) / 6e+01f);
        v20 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        v24 = (a1 + 76);
        while (v20) {
            if (v20 & 1) {
                EnvLightSetIntensity(*(s32 *)v24, M(f32, a1, 0x48));
            }
            v20 = ((u32)v20 >> 1);
            v24 = (v24 + 4);
        }
        if (M(s32, a1, 0x44) == 60) {
            M(s32, a1, 0x40)++;
        }
        break;
    case 3:
        M(s32, a1, 0x44) = 0;
        break;
    case 4:
        M(f32, a1, 0x48) = (1.0f - (((f32)(M(s32, a1, 0x44))) / 6e+01f));
        v20 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        v24 = (a1 + 76);
        while (v20) {
            if (v20 & 1) {
                EnvLightSetIntensity(*(s32 *)v24, M(f32, a1, 0x48));
            }
            v20 = ((u32)v20 >> 1);
            v24 = (v24 + 4);
        }
        if (M(s32, a1, 0x44) == 60) {
            M(s32, a1, 0x38)++;
            v20 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
            v24 = (a1 + 76);
            while (v20) {
                if (v20 & 1) {
                    EnvLightFree(*(s32 *)v24);
                    *(s32 *)v24 = -1;
                }
                v20 = ((u32)v20 >> 1);
                v24 = (v24 + 4);
            }
            M(s32, a1, 0x40)++;
        }
        break;
    }
    switch (M(s32, a1, 0x7c)) {
    case 0:
        break;
    case 1:
        M(s32, a1, 0x80) = 0;
        M(s32, a1, 0x7c)++;
    case 2:
        v24 = ((s32)(M(f32, a1, 0x9c) / 1.2e+02f));
        if (!(((M(s32, a1, 0x80)) % 17) || (M(s32, a1, 0x80) > (v24 * 17)))) {
            v20 = *(s32 *)btlUnitsPtr;
            v40 = 1;
            v28 = ((((f32)((M(s32, a1, 0x80)) / 17)) * 1.2e+02f) + 1.2e+02f);
            v28 = (v28 * v28);
            *(Block12 *)((u8 *)v30) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
            v30[1] = 0;
            SePlayHeld(0x5da, ((u8 *)v30));
            if (((M(s32, a1, 0x80)) + 17) > (v24 * 17)) {
                (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0x40800000, 0x800000, 90);
                BtlCamShakeStart(136, 4.0f, 0.0f, 0.0f, 0.0f, 0);
                while (!(v40 > (u32)M(s32, a1, 0xa4))) {
                    if ((M(s32, a1, 0xa4)) & v40) {
                        BtlHitResolve(M(s32, a0, 0x18), v20, ((s32)((((double)atan2f((M(f32, v20, 0x88) - M(f32, a1, 0x98)), (M(f32, v20, 0x80) - M(f32, a1, 0x94)))) * 65536.0) / 6.283184)));
                        M(s32, a1, 0xa4) = ((M(s32, a1, 0xa4)) ^ v40);
                    }
                    v40 = (v40 + v40);
                    v20 = (v20 + 0x254);
                }
            } else {
                (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0x40800000, 0x800000, 24);
                BtlCamShakeStart(34, 4.0f, 0.0f, 0.0f, 0.0f, 0);
                while (!(v40 > (u32)M(s32, a1, 0xa4))) {
                    if ((M(s32, a1, 0xa4)) & v40) {
                        v44 = (M(f32, v20, 0x80) - M(f32, a1, 0x94));
                        v48 = (M(f32, v20, 0x88) - M(f32, a1, 0x98));
                        if (((v44 * v44) + (v48 * v48)) <= v28) {
                            BtlHitResolve(M(s32, a0, 0x18), v20, ((s32)((((double)atan2f(v48, v44)) * 65536.0) / 6.283184)));
                            M(s32, a1, 0xa4) = ((M(s32, a1, 0xa4)) ^ v40);
                        }
                    }
                    v40 = (v40 + v40);
                    v20 = (v20 + 0x254);
                }
            }
        }
        if (M(s32, a1, 0x80) > M(s32, a1, 0xa0)) {
            M(s32, a1, 0x38)++;
            M(s32, a1, 0x7c) = 0;
        }
        break;
    }
    ModelTreeScrollUv(M(s32, a1, 0x8), 0, -1);
    ModelTreeScrollUv(M(s32, a1, 0xc), 0, -1);
    switch (M(s32, a1, 0x84)) {
    case 0:
        break;
    case 1:
        M(s32, a1, 0x88) = 0;
        M(s32, a1, 0x84)++;
    case 2:
        M(f32, a1, 0x90) = (((f32)(M(s32, a1, 0x88))) / ((f32)(M(s32, a1, 0xa0))));
        if (M(s32, a1, 0x88) < 61) {
            M(f32, a1, 0x8c) = (((f32)(M(s32, a1, 0x88))) / 6e+01f);
        } else {
            if (M(s32, a1, 0xa8) > 0) {
                sdStop(M(s32, a1, 0xa8));
            }
            *(Block12 *)((u8 *)v30) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
            v30[1] = 0;
            SePlayHeld(0x5db, ((u8 *)v30));
            M(s32, a1, 0x84)++;
        }
        break;
    case 3:
        M(f32, a1, 0x90) = (((f32)(M(s32, a1, 0x88))) / ((f32)(M(s32, a1, 0xa0))));
        break;
    case 4:
        M(s32, a1, 0x88) = 0;
        M(s32, a1, 0x84)++;
    case 5:
        if (M(s32, a1, 0x88) < 33) {
            M(f32, a1, 0x8c) = (1.0f - (((f32)(M(s32, a1, 0x88))) / 32.0f));
        }
        break;
    }
}
