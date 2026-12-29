#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 func_011C33C0(s32, s32);
extern s32 func_011C3890(s32, s32);

void func_011C2F30(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    s32 v20;
    M(s32, a1, 0x1a8)++;
    switch (M(s32, a1, 0x1a4)) {
    case 0:
        M(s32, a1, 0x1a8) = 0;
        break;
    case 1:
        v1C = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        v20 = (M(s8, v1C, 0x33) > 0 ? ((((M(s8, v1C, 0x32)) + 1) << 8) + 1) : 1);
        func_011C33C0(a0, a1);
        func_011C3890(a0, a1);
        v10 = ((f32)((M(s32, a1, 0x1a8)) * 50));
        v10 = (v10 * v10);
        v8 = *(s32 *)btlUnitsPtr;
        vC = 1;
        while (!((u32)vC > *(s32 *)(*(s32 *)btlUnitMaskPtr))) {
            if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC)) {
                v14 = (M(f32, a1, 0x1ac) - M(f32, v8, 0x80));
                v18 = (M(f32, a1, 0x1b4) - M(f32, v8, 0x88));
                if ((((v14 * v14) + (v18 * v18)) <= v10)) {
                    if (((M(s32, a1, 0x150)) & vC)) {
                        if (*(s32 *)v8 == M(s32, a1, 0x14c)) {
                            UnitHitReaction(v8, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)), 0.0f, v20);
                        } else {
                            UnitHitReaction(v8, ((s32)((((double)(atan2f(v14, v18))) * 65536.0) / 6.283184)), 0.0f, v20);
                        }
                        M(s32, a1, 0x150) = ((M(s32, a1, 0x150)) ^ vC);
                    } else if (((((f32)(syRand())) / 32768.0f) < 0.05f)) {
                        UnitHitReaction(v8, M(s32, v8, 0xa8), 0.0f, 0);
                    }
                }
            }
            vC = (vC << 1);
            v8 = (v8 + 0x254);
        }
        break;
    case 2:
        BtlUnitHitAreaTargets(a0, 0);
        M(s32, a1, 0x1a4)++;
    case 3:
        if (!((func_011C33C0(a0, a1)) + (func_011C3890(a0, a1)))) {
            M(s32, a0, 0x54)++;
        }
        break;
    }
}
