#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void func_01202C38(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
    f32 v34;
    switch (M(s32, a0, 0x4c)) {
    case 86:
        v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
        vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        v10 = (M(s8, vC, 0x33) > 0 ? (((M(s8, vC, 0x32)) + 1) << 8) : 0);
        v14 = ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88)))) * 65536.0) / 6.283184));
        UnitHitReaction(v8, v14, 0.0f, (v10 + 1));
        M(s32, a1, 0x4c) = SePlayHeld(0x5d1, 0);
        break;
    case 146:
        M(s32, a1, 0x48) = SePlayHeld(0x5cf, 0);
        break;
    case 248:
        if (M(s32, a1, 0x48) != -1) {
            sdStop(M(s32, a1, 0x48));
        }
        if (M(s32, a1, 0x4c) != -1) {
            sdStop(M(s32, a1, 0x4c));
        }
        break;
    }
    if (!((M(s32, a0, 0x4c) < 137) || !(M(s32, a0, 0x4c) < 0x119))) {
        M(f32, a1, 0x34) = (((((f32)syRand()) / 32768.0f) * 0.5f) + 0.75f);
        if (M(s32, a0, 0x4c) < 168) {
            M(f32, a1, 0x30) = njSin((((M(s32, a0, 0x4c)) - 136) * 0x200));
        } else if (M(s32, a0, 0x4c) >= 217) {
            M(f32, a1, 0x30) = ((njCos((((M(s32, a0, 0x4c)) - 216) * 0x200)) * 0.5f) + 0.5f);
            M(f32, a1, 0x34) = (M(f32, a1, 0x34) * M(f32, a1, 0x30));
        }
        
M(Block12, a1, 0x38) = *(Block12 *)UnitPartPosition(*(s32 *)a0, 33);

        M(f32, a1, 0x3c) = (M(f32, a1, 0x3c) + -15.0f);
        v20[0] = (M(f32, a1, 0x38) - M(f32, a0, 0x80));
        *(s32 *)&v20[1] = 0;
        v20[2] = (M(f32, a1, 0x40) - M(f32, a0, 0x88));
        v30 = (njScalor(((u8 *)v20)) + 15.0f);
        M(f32, a1, 0x38) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * v30));
        M(f32, a1, 0x40) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * v30));
        
*(Block12 *)((M(s32, a1, 0x18)) + 8) = M(Block12, a1, 0x38);

        M(f32, M(s32, a1, 0x18), 0x20) = M(f32, M(s32, a1, 0x18), 0x24) = M(f32, M(s32, a1, 0x18), 0x28) = M(f32, a1, 0x34);
        EnvLightSetPosition(M(s32, a1, 0x44), M(f32, a1, 0x38), M(f32, a1, 0x3c), M(f32, a1, 0x40));
        v34 = ((((((f32)syRand()) / 32768.0f) * 0.5f) + 0.75f) * M(f32, a1, 0x30));
        EnvLightSetIntensity(M(s32, a1, 0x44), v34);
        EnvLightSetRange(M(s32, a1, 0x44), 2e+02f, (M(f32, a1, 0x30) * 3e+02f));
    }
    if (!((M(s32, a0, 0x4c) < 87) || !(M(s32, a0, 0x4c) < 249))) {
        if (M(s32, a0, 0x4c) < 118) {
            M(f32, a1, 0x28) = ((njCos((((M(s32, a0, 0x4c)) - 86) * 0x400)) * -0.5f) + 0.5f);
        } else if (M(s32, a0, 0x4c) >= 217) {
            M(f32, a1, 0x28) = (1.0f - (((f32)((M(s32, a0, 0x4c)) - 216)) / 32.0f));
        }
        ModelPlistScrollUv(M(s32, M(s32, M(s32, M(s32, a1, 0x8), 0x2c), 0x4), 0x4), ((s16)((((f32)syRand()) / 32768.0f) * 256.0f)), 0);
    }
    if (!((M(s32, a0, 0x4c) < 151) || !(M(s32, a0, 0x4c) < 233))) {
        if (M(s32, a0, 0x4c) < 170) {
            M(f32, a1, 0x2c) = (((f32)((M(s32, a0, 0x4c)) - 150)) / 2e+01f);
        } else if (M(s32, a0, 0x4c) >= 217) {
            M(f32, a1, 0x2c) = (1.0f - (((f32)((M(s32, a0, 0x4c)) - 216)) / 16.0f));
        }
        ModelTreeScrollUv(M(s32, a1, 0x10), 0, 2);
    }
    if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
        M(s32, a0, 0x4c) = 0;
        M(s32, a0, 0x54)++;
    }
}
