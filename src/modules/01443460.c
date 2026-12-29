#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 gSpecialBattlePtr[];

void BtlMod144CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    f32 v10;
    s32 pad14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    f32 v24;
    v8 = M(s32, a1, 0x10);
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(s32, a0, 0x54) = 0x400;
        M(s32, a1, 0x8)++;
    case 1:
        v20 = ((M(s32, a1, 0xc)) + 128);
        v10 = ((M(f32, v8, 0x324) + *(f32 *)v20) * 0.5f);
        v18 = (((M(f32, v8, 0x32c) + M(f32, v20, 0x8)) * 0.5f) + 1e+02f);
        M(Block12, a0, 52) = M(Block12, v8, 0x300);
        M(f32, a0, 0x38) = (M(f32, a0, 0x38) + 32.0f);
        v24 = njSqrt((((M(f32, v8, 0x300) - v10) * (M(f32, v8, 0x300) - v10)) + ((M(f32, v8, 0x308) - v18) * (M(f32, v8, 0x308) - v18))));
        v24 = (v24 + 1.0f);
        if (!((*(s32 *)(*(s32 *)gSpecialBattlePtr) != 6) || (*(s32 *)(M(s32, a1, 0xc)) != 5))) {
            M(f32, a0, 0x58) = (v24 * 1.5f);
            M(s32, a0, 0x4c) = (((s32)((((double)(88.0f - ((logf(v24) / logf(2.0f)) * 4.0f))) * 65536.0) / 3.6e+02)) & 0xffff);
            if (((M(s32, a0, 0x4c) < 0x2000) || !(M(s32, a0, 0x4c) < 0x4001))) {
                M(s32, a0, 0x4c) = 0x2000;
            }
        } else {
            M(f32, a0, 0x58) = (v24 * 2.0f);
            M(s32, a0, 0x4c) = ((s32)((((double)(((logf(v24) / logf(2.0f)) * 8.0f) + 2e+01f)) * 65536.0) / 3.6e+02));
            if (M(s32, a0, 0x4c) >= 0x3c01) {
                M(s32, a0, 0x4c) = 0x3c00;
            }
        }
        M(s32, a0, 0x50) = ((s32)((((double)(atan2f((M(f32, v8, 0x300) - v10), (M(f32, v8, 0x308) - v18)))) * 65536.0) / 6.283184));
        break;
    }
}
