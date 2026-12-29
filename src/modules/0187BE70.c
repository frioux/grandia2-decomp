#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod187Unit7Attack0Reaction2(s32 a0) {
    s32 v4;
    s32 v8;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v4 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v4, 0x58);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x90);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0xa8) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
            M(f32, a0, 0x10c) = 2e+01f;
            v4 = ((*(s32 *)btlUnitsPtr) + 0x9d0);
            v8 = ((s32)((((double)(atan2f((*(f32 *)v4 - M(f32, a0, 0x80)), (M(f32, v4, 0x8) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            v8 = ((s32)(((f32)v8) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 16384.0f)));
            M(f32, a0, 0x108) = (((*(f32 *)v4 + (njSin(v8) * 5e+01f)) - M(f32, a0, 0x80)) * 0.022727273f);
            M(f32, a0, 0x110) = (((M(f32, v4, 0x8) + (njCos(v8) * 5e+01f)) - M(f32, a0, 0x88)) * 0.022727273f);
            M(s32, a0, 0x54)++;
        case 1:
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + M(f32, a0, 0x108));
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + M(f32, a0, 0x110));
            M(f32, a0, 0x10c) = (M(f32, a0, 0x10c) - 1.0f);
            if (BtlMotionEventFind(a0, 2, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
        }
        break;
    }
}
