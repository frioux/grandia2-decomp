#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod187Unit4Attack2Reaction2(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v4 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v4, 0x5c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x94);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x108) = (((((f32)(syRand())) / 32768.0f) - 0.25f) * 1e+01f);
            M(f32, a0, 0x10c) = (((((f32)(syRand())) / 32768.0f) * 1e+01f) + 15.0f);
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitMoveDir(a0, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), M(f32, a0, 0x10c), 3);
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x108));
            if (M(f32, a0, 0x84) <= 0.0f) {
                M(s32, a0, 0x84) = 0;
                BtlUnitSetState(a0, 64);
            } else {
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 1.0f);
            }
            break;
        }
        break;
    }
    if (BtlMotionEventFind(a0, 2, 0)) {
        M(s32, a0, 0x3c) = 0;
    }
}
