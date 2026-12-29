#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_012F0E08(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    s32 pad14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    s32 v30;
    f32 v34;
    s32 v38;
    s32 v3C;
    s32 v40;
    v3C = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
    v40 = (M(s8, v3C, 0x33) > 0 ? ((((M(s8, v3C, 0x32)) + 1) << 8) + 1) : 1);
    v38 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    v20 = *(s32 *)btlUnitsPtr;
    while (v38) {
        M(f32, v20, 0x108) = (M(f32, v20, 0x108) - 1.0f);
        v38 = ((u32)v38 >> 1);
        v20 = (v20 + 0x254);
    }
    v2C = 128;
    v30 = 0;
    v24 = (a1 + 0x140);
    v28 = (a1 + 0x1740);
    while ((u32)v24 < v28) {
        M(s32, v24, 0x4)++;
        if (0.0f < M(f32, v24, 0x20)) {
            M(f32, v24, 0x24) = ((njSin(((M(s32, v24, 0x4)) * 0x200)) * 1.1f) + 0.4f);
            if (M(s32, v24, 0x4) >= 17) {
                M(f32, v24, 0x20) = (M(f32, v24, 0x20) - 0.0625f);
            }
            v34 = (M(f32, a1, 0x138) / 32.0f);
            M(f32, v24, 0x8) = (M(f32, v24, 0x8) + (M(f32, v24, 0x14) * v34));
            M(f32, v24, 0xc) = (M(f32, v24, 0x18) * ((njSin(((M(s32, v24, 0x4)) * 0x300)) * -0.8f) + 1.0f));
            M(f32, v24, 0x10) = (M(f32, v24, 0x10) + (M(f32, v24, 0x1c) * v34));
            v20 = *(s32 *)btlUnitsPtr;
            v38 = 1;
            while (!((u32)*(s32 *)(*(s32 *)btlUnitMaskPtr) < v38)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v38) && (M(f32, v20, 0x108) < 0.0f)) {
                    v10 = (M(f32, v24, 0x8) - M(f32, v20, 0x80));
                    v18 = (M(f32, v24, 0x10) - M(f32, v20, 0x88));
                    v34 = ((v10 * v10) + (v18 * v18));
                    if (v34 <= 1e+04f) {
                        if ((M(s32, a1, 0x13c)) & v38) {
                            BtlHitResolve(a0, v20, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v20, 0x80)), (M(f32, a0, 0x88) - M(f32, v20, 0x88)))) * 65536.0) / 6.283184)));
                            M(s32, a1, 0x13c) = ((M(s32, a1, 0x13c)) ^ v38);
                        } else {
                            UnitHitReaction(v20, M(s32, v20, 0xa8), 0.0f, v40);
                        }
                        M(f32, v20, 0x108) = 2e+01f;
                    }
                }
                v38 = (v38 << 1);
                v20 = (v20 + 0x254);
            }
        } else if ((v30 <= 0) && (M(s32, a1, 0x134) == 1) && ((M(s32, a0, 0x4c)) & 1)) {
            (*(s32 *)v24)++;
            M(s32, v24, 0x4) = 0;
            M(Block12, v24, 8) = *(Block12 *)UnitPartPosition(*(s32 *)a0, 25);
            M(f32, v24, 0x14) = (M(f32, v24, 0x8) - M(f32, a0, 0x80));
            M(s32, v24, 0x18) = 0;
            M(f32, v24, 0x1c) = (M(f32, v24, 0x10) - M(f32, a0, 0x88));
            njUnitVector((v24 + 20));
            M(f32, v24, 0x18) = M(f32, v24, 0xc);
            M(f32, v24, 0x20) = 1.0f;
            M(f32, v24, 0x24) = 0.4f;
            M(s32, v24, 0x28) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
            v30 = (v30 + 1);
        } else {
            v2C = (v2C - 1);
        }
        v24 = (v24 + 44);
    }
    switch (M(s32, a1, 0x134)) {
    case 0:
    case 1:
        break;
    case 2:
        if (!v2C) {
            M(s32, a0, 0x54)++;
            M(s32, a1, 0x134)++;
            break;
        }
        break;
    }
}
