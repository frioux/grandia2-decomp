#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gSpecialBattlePtr[];
extern s32 BtlMod100CameraShot9();

void BtlMod100CameraShot3(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x34) = M(f32, M(s32, a1, 0xc), 0x80);
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = M(f32, M(s32, a1, 0xc), 0x88);
        if (((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 1) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 2) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 3) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 6) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 8))) {
            M(s32, a0, 0x4c) = 0x3400;
            M(s32, a0, 0x50) = M(s32, M(s32, a1, 0xc), 0xa8);
        } else {
            M(s32, a0, 0x4c) = 0x2000;
            M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000);
        }
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    M(s32, a1, 0x4)++;
    if (M(s32, a1, 0x4) < 17) {
        M(f32, a0, 0x58) = (1.2e+03f - (njSin(((M(s32, a1, 0x4)) * 0x400)) * 8e+02f));
        return;
    }
    M(f32, a0, 0x58) = (M(f32, a0, 0x58) - 1.0f);
    if (M(s32, a1, 0x4) >= 65) {
        CameraStart(0, 96, M(s32, a1, 0xc), BtlMod100CameraShot9);
    }
}
