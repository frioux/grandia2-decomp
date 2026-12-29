#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gSpecialBattlePtr[];

void BtlMod178CameraShot2(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        if (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 10) {
            M(f32, a0, 0x58) = 6e+02f;
        } else {
            M(f32, a0, 0x58) = 1e+03f;
        }
        M(s32, a1, 0x8)++;
    }
    if (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 10) {
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.5f);
    } else {
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 1.0f);
    }
}
