#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 BtlMod160CameraShot();

void func_01600A18(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 v24;
    s32 v28;
    s32 pad2C;
    f32 v30[4];
    f32 v40[4];
    s32 v50;
    s32 v54;
    f32 v58;
    M(s32, a1, 0x154)++;
    switch (M(s32, a1, 0x150)) {
    case 0:
        M(s32, a1, 0x154) = 0;
        break;
    case 1:
        M(s32, a1, 0x15c)++;
        v20 = M(s32, M(s32, a0, 0x18), 0x58);
        *(Block12 *)((u8 *)v10) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v20]), 128);
        v10[1] = ((BtlUnitTop(v20) - BtlUnitBottom(v20)) * 2.0f);
        M(s32, a1, 0xa78) = SePlayHeld(0x638, ((u8 *)v10));
        M(s32, a1, 0x154) = 0;
        M(s32, a1, 0x150)++;
    case 2:
        M(f32, a1, 0x158) = (((f32)(M(s32, a1, 0x154))) / 16.0f);
        if (M(s32, a1, 0x154) == 16) {
            M(s32, a1, 0x154) = 0;
            M(s32, a1, 0x150)++;
        }
        break;
    case 3:
        (*(s32 (**)(s32, u32, u32, s32))BtlFadeStartSlot)(1, 0xffc0c0c0, 0xffc0c0c0, 18);
        SePlayHeld(0x637, 0);
        M(s32, a1, 0x15c)++;
        M(s32, a1, 0x154) = 0;
        M(s32, a1, 0x150)++;
        break;
    case 4:
        if (M(s32, a1, 0x154) == 18) {
            v20 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
            v24 = UnitPartPosition(*(s32 *)v20, 1);
            v28 = 0;
            while (v28 < 2) {
                ((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v28].a = EnvLightAlloc((((1 << (*(s32 *)v20)) ^ 0xffff) | 0x10000));
                EnvLightSetColor(((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v28].a, 1.0f, 1.0f, 0.5f, 1.0f);
                EnvLightSetRange(((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v28].a, 4e+02f, 6e+02f);
                v28 = (v28 + 1);
            }
            if (M(s32, M(s32, a0, 0x18), 0x58) >= 4) {
                UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)), 0.0f, 0x401);
            }
            BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 60);
        }
        if (M(s32, a1, 0x154) == 19) {
            CameraStart(0, 60, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), BtlMod160CameraShot);
            M(s32, a1, 0x15c)++;
            M(s32, a1, 0x154) = 0;
            M(s32, a1, 0x150)++;
        }
        break;
    case 5:
        if (M(s32, a1, 0x154) == 20) {
            v24 = M(s32, M(s32, a0, 0x18), 0x58);
            v28 = UnitPartPosition(v24, 1);
            v40[0] = (*(f32 *)v28 - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            *(s32 *)&v40[1] = 0;
            v40[2] = (M(f32, v28, 0x8) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)v40));
            v40[0] = (v40[0] * 1e+02f);
            v40[2] = (v40[2] * 1e+02f);
            v30[0] = (*(f32 *)v28 - v40[2]);
            v30[1] = M(f32, v28, 0x4);
            v30[2] = (M(f32, v28, 0x8) + v40[0]);
            M(s32, a1, 0xa7c) = SePlayHeld(0x639, ((u8 *)v30));
            v30[0] = (*(f32 *)v28 + v40[2]);
            v30[2] = (M(f32, v28, 0x8) - v40[0]);
            M(s32, a1, 0xa80) = SePlayHeld(0x63a, ((u8 *)v30));
        }
        if (M(s32, a1, 0x154) == 60) {
            M(s32, a1, 0x150)++;
        }
        break;
    case 6:
        M(s32, a1, 0x160) = (((M(s32, a1, 0x160)) - ((((M(s32, a1, 0x154)) - 60) * 0xccc) / 240)) & 0xffff);
        v28 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
        v24 = (a1 + 0x174);
        v20 = 0;
        while (v20 < 3) {
            v54 = 0;
            v50 = 0;
            while (v50 < 48) {
                if (*(s32 *)v24 == 48) {
                    if (v54 <= 0) {
                        *(s32 *)v24 = 0;
                        M(f32, v24, 0x4) = M(f32, a1, 0x164);
                        M(s32, v24, 0x8) = ((M(s32, a1, 0x160)) + ((v20 * 0x10000) / 3));
                        M(f32, v24, 0xc) = 1.0f;
                        v54 = (v54 + 1);
                    }
                } else {
                    *(s32 *)v24 = ((*(s32 *)v24) + 4);
                    if (*(s32 *)v24 >= 49) {
                        *(s32 *)v24 = 48;
                    }
                    M(f32, v24, 0xc) = ((((f32)(*(s32 *)v24)) / 48.0f) + 1.0f);
                }
                v24 = (v24 + 16);
                v50 = (v50 + 1);
            }
            v20 = (v20 + 1);
        }
        if (M(s32, a1, 0x154) >= 91) {
            v58 = (2.5f - ((((f32)((M(s32, a1, 0x154)) - 90)) / 2.1e+02f) * 1.5f));
            M(f32, a1, 0x164) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) * v58);
            if (M(s32, a1, 0x154) >= 181) {
                M(f32, a1, 0x168) = (1.0f - (((f32)((M(s32, a1, 0x154)) - 180)) / 1.2e+02f));
                if (M(s32, a1, 0x154) == 240) {
                    BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
                    BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 60);
                    if (M(s32, a1, 0xa78) != -1) {
                        sdStop(M(s32, a1, 0xa78));
                    }
                    if (M(s32, a1, 0xa7c) != -1) {
                        sdStop(M(s32, a1, 0xa7c));
                    }
                    if (M(s32, a1, 0xa80) != -1) {
                        sdStop(M(s32, a1, 0xa80));
                    }
                }
                if (M(s32, a1, 0x154) == 0x12c) {
                    v54 = 0;
                    while (v54 < 2) {
                        EnvLightFree(((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v54].a);
                        ((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v54].a = -1;
                        v54 = (v54 + 1);
                    }
                    M(s32, a1, 0x15c) = 0;
                    M(s32, a0, 0x8)++;
                    M(s32, a1, 0x150)++;
                }
            }
        }
        break;
    }
    v54 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
    v50 = UnitPartPosition(*(s32 *)v54, 1);
    v58 = (M(f32, v54, 0x70) * 2.0f);
    v28 = 0;
    while (v28 < 2) {
        EnvLightSetPosition(((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v28].a, (*(f32 *)v50 + (njCos(((v28 * 0x8000) + M(s32, a1, 0x160))) * v58)), (BtlUnitTop(*(s32 *)v54) + 5e+01f), (M(f32, v50, 0x8) + (njSin(((v28 * 0x8000) + M(s32, a1, 0x160))) * v58)));
        EnvLightSetIntensity(((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v28].a, ((((((f32)syRand()) / 32768.0f) * 0.8f) + 0.6f) * M(f32, a1, 0x168)));
        v28 = (v28 + 1);
    }
}
