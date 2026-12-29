#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gSpecialBattlePtr[];

void BtlMod144CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a1, 0x10);
    if (!M(s32, a1, 0x8)) {
        vC = ((M(s32, a1, 0xc)) + 128);
        if (((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 6) && (*(s32 *)(M(s32, a1, 0xc)) == 5))) {
            v10 = (((M(s32, a0, 0x50)) - (M(s32, M(s32, a1, 0xc), 0xa8))) & 0xffff);
            M(f32, a0, 0x58) = 5e+02f;
            M(s32, a0, 0x4c) = 0x3800;
            if (0x7fff >= v10) {
                M(s32, a0, 0x4c) = 0x2000;
                M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - v10) & 0xffff);
            }
        } else {
            M(f32, a0, 0x58) = 224.0f;
            M(s32, a0, 0x4c) = 0x5000;
        }
        M(f32, a0, 0x34) = M(f32, v8, 0x300);
        M(f32, a0, 0x38) = (M(f32, v8, 0x304) - 32.0f);
        M(f32, a0, 0x3c) = M(f32, v8, 0x308);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
