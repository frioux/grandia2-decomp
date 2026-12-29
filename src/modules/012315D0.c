#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

s32 func_012315D0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20[4];
    s32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a1, 0x310)]);
    M(s32, a1, 0x30c)++;
    if (M(s32, a1, 0x308)) {
        M(Block12, a1, 0x318) = *(Block12 *)UnitPartPosition(*(s32 *)v8, 1);
        M(f32, a1, 0x318) = (M(f32, a1, 0x318) + M(f32, a1, 0x324));
        M(f32, a1, 0x31c) = (M(f32, a1, 0x31c) + M(f32, a1, 0x328));
        M(f32, a1, 0x320) = (M(f32, a1, 0x320) + M(f32, a1, 0x32c));
    }
    EnvLightSetPosition(M(s32, a1, 0x330), M(f32, a1, 0x318), M(f32, a1, 0x31c), M(f32, a1, 0x320));
    EnvLightSetRange(M(s32, a1, 0x330), 128.0f, ((M(f32, a1, 0x334) * 128.0f) + 3.2e+02f));
    EnvLightSetIntensity(M(s32, a1, 0x330), M(f32, a1, 0x334));
    v14 = 0;
    v18 = 0;
    vC = (a1 + 0x33c);
    v10 = (a1 + 0x133c);
    while ((u32)vC < v10) {
        switch (M(s16, vC, 0x2)) {
        case 0:
            if ((M(s32, a0, 0x4c)) & 1) {
                switch (M(s32, a1, 0x308)) {
                case 0:
                    if (v14 <= 0) {
                        M(Block12, vC, 8) = M(Block12, a1, 0x318);
                        njPushMatrixEx();
                        njUnitMatrix(0);
                        njRotate(0, (a1 + 0x324), (s32)((u8 *)&((struct { struct { u8 b[0x5555]; } e[1]; } *)((M(s32, a0, 0x4c)) * 0x400))->e[((M(s32, a0, 0x4c)) % 3)]));
                        v20[0] = 0;
                        v20[1] = 5.0f;
                        v20[2] = 0;
                        njCalcPoint(0, ((u8 *)v20), (vC + 20));
                        njPopMatrixEx();
                        M(s32, vC, 0x4) = 0;
                        M(s16, vC, 0x2)++;
                        *(s16 *)vC = 0;
                        v14 = (v14 + 1);
                        v18 = (v18 + 1);
                    }
                    break;
                case 1:
                    if (v14 < 2) {
                        *(Block12 *)((u8 *)v20) = *(Block12 *)UnitPartPosition(*(s32 *)v8, 1);
                        v30 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                        v38 = BtlUnitBottom(*(s32 *)v8);
                        v3C = BtlUnitTop(*(s32 *)v8);
                        v34 = (M(f32, v8, 0x70) * (((f32)syRand()) / 32768.0f));
                        M(f32, vC, 0x8) = (v20[0] + (njCos(v30) * v34));
                        M(f32, vC, 0xc) = ((((v3C - v38) * (((f32)syRand()) / 32768.0f)) + v38) + 32.0f);
                        M(f32, vC, 0x10) = (v20[2] + (njSin(v30) * v34));
                        M(s32, vC, 0x4) = 0;
                        M(s16, vC, 0x2)++;
                        *(s32 *)(vC + 20) = 0;
                        M(f32, (vC + 20), 0x4) = 5.0f;
                        M(s32, (vC + 20), 0x8) = 0;
                        *(s16 *)vC = 1;
                        v14 = (v14 + 1);
                        v18 = (v18 + 1);
                    }
                    break;
                case 2:
                    break;
                }
            }
            break;
        case 1:
            v18 = (v18 + 1);
            if (!(*(s16 *)vC)) {
                M(s32, vC, 0x4) = ((M(s32, vC, 0x4)) + 2);
            } else {
                M(s32, vC, 0x4)++;
            }
            M(f32, vC, 0x8) = (M(f32, vC, 0x8) + M(f32, vC, 0x14));
            M(f32, vC, 0xc) = (M(f32, vC, 0xc) + M(f32, vC, 0x18));
            M(f32, vC, 0x10) = (M(f32, vC, 0x10) + M(f32, vC, 0x1c));
            if (M(s32, vC, 0x4) >= 32) {
                M(s16, vC, 0x2) = 0;
            }
            break;
        }
        vC = (vC + 32);
    }
    return v18;
}
