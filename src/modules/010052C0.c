#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod100Move62Reaction4(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (*(s32 *)a0 < 4) {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x58);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x90);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x38);
                M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), M(f32, a0, 0x108), 1);
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            M(f32, a0, 0x10c) = (M(f32, a0, 0x10c) - 2.0f);
            if (M(f32, a0, 0x84) < 0.0f) {
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) * 0.75f);
                M(s32, a0, 0x84) = 0;
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffd);
                PtclBtlDustSpawn(128, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), M(f32, a0, 0x108), 3);
            M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 1.0f);
            if (M(f32, a0, 0x108) <= 0.0f) {
                BtlUnitSetState(a0, 64);
            }
            break;
        }
        break;
    }
    if (BtlMotionEventFind(a0, 2, 0)) {
        M(s32, a0, 0x3c) = 0;
    }
}
