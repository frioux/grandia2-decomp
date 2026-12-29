#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01481EA0(s32, f32, s32);

void func_01481930(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    if (*(s32 *)a0) {
        M(s32, a0, 0x4)++;
        M(s32, a0, 0x48) = (((M(s32, a0, 0x48)) + 0x2000) & 0xffff);
        M(s32, a0, 0x4c) = (((M(s32, a0, 0x4c)) + (M(s32, a0, 0x50))) & 0xffff);
        switch (*(s32 *)a0) {
        case 0:
            break;
        case 10:
            break;
        case 20:
            M(s32, a0, 0x4) = 0;
            (*(s32 *)a0)++;
        case 21:
            func_01481EA0(a0, (1.0f - ((njCos(((s32)(M(f32, a0, 0x58) * 32768.0f))) * 0.5f) + 0.5f)), (a0 + 48));
            M(f32, a0, 0x58) = (M(f32, a0, 0x58) + M(f32, a0, 0x5c));
            func_01481EA0(a0, (1.0f - ((njCos(((s32)(M(f32, a0, 0x58) * 32768.0f))) * 0.5f) + 0.5f)), (a0 + 60));
            M(f32, a0, 0x3c) = (M(f32, a0, 0x3c) - M(f32, a0, 0x30));
            M(f32, a0, 0x40) = (M(f32, a0, 0x40) - M(f32, a0, 0x34));
            M(f32, a0, 0x44) = (M(f32, a0, 0x44) - M(f32, a0, 0x38));
            njUnitVector((a0 + 60));
            if (M(s32, a0, 0x4) == 2) {
                if (a2) {
                    *(s32 *)a2 = 20;
                }
                if (!(((a0 + 100) == (a1 + 0x1938)) || (*(s32 *)(a0 + 100) != 10))) {
                    *(s32 *)(a0 + 100) = 20;
                }
            }
            v20 = M(s32, a0, 0x60);
            vC = (a1 + 0x1938);
            while (v20) {
                if (v20 & 1) {
                    v10 = (M(f32, vC, 0x4) - M(f32, a0, 0x30));
                    v14 = (M(f32, vC, 0x8) - M(f32, a0, 0x34));
                    v18 = (M(f32, vC, 0xc) - M(f32, a0, 0x38));
                    if ((((v10 * v10) + (v14 * v14)) + (v18 * v18)) <= M(f32, vC, 0x10)) {
                        if ((((f32)syRand()) / 32768.0f) <= M(f32, a1, 0x1a2c)) {
                            UnitHitReaction(*(s32 *)vC, M(s32, *(s32 *)vC, 0xa8), 0.0f, 0x203);
                        } else {
                            UnitHitReaction(*(s32 *)vC, M(s32, *(s32 *)vC, 0xa8), 0.0f, 0x201);
                        }
                        M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) ^ (1 << ((s32)((vC - (a1 + 0x1938)) * 0xcccccccd) >> 2)));
                        if (!a2) {
                            SePlayHeld(0x594, 0);
                        }
                    }
                }
                v20 = ((u32)v20 >> 1);
                vC = (vC + 20);
            }
            if (0.8f <= M(f32, a0, 0x58)) {
                M(f32, a0, 0x8) = ((1.0f - M(f32, a0, 0x58)) / 0.2f);
            }
            if (1.0f < M(f32, a0, 0x58)) {
                M(s32, a1, 0x34)--;
                *(s32 *)a0 = 0;
            }
            break;
        }
    }
}
