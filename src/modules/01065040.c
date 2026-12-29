#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod106Move86Reaction(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
        case 0:
            switch (M(s32, a0, 0x54)) {
            case 0:
                if ((*((s32 *) a0)) < 4) {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x58);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x90));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            } else {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x38);
                M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x60));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            }
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x4c) = (s32) ((((f32) syRand()) / 32768.0f) * (-16.0f));
                M(s32, a0, 0x4c) = M(s32, a0, 0x4c) - 64;
                M(s32, a0, 0x54)++;
            case 1:
                M(f32, a0, 0x108) = njSin(((s32) ((((double) atan2f(M(f32, a0, 0x80), M(f32, a0, 0x88))) * 65536.0) / 6.283184)) + 0x4000);
                M(f32, a0, 0x10c) = njCos(((s32) ((((double) atan2f(M(f32, a0, 0x80), M(f32, a0, 0x88))) * 65536.0) / 6.283184)) + 0x4000);
                if (M(s32, a0, 0x4c) >= 0) {
                M(f32, a0, 0x80) = M(f32, a0, 0x80) + (M(f32, a0, 0x108) * 2.0f);
                M(f32, a0, 0x88) = M(f32, a0, 0x88) + (M(f32, a0, 0x10c) * 2.0f);
            }
                if (M(s32, a0, 0x4c) < 57) {
                ShakeOffset(a0, (-M(f32, a0, 0x10c)) * 5.0f, 0.0f, M(f32, a0, 0x108) * 5.0f);
                if (M(s32, a0, 0x4c) == 56) {
                    M(f32, a0, 0x98) = (M(f32, a0, 0x9c) = (M(f32, a0, 0xa0) = 0.0f));
                }
            } else {
                M(f32, a0, 0x84) = M(f32, a0, 0x84) + 1.0f;
                if (M(s32, a0, 0x4c) >= 72) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
                break;
        }
            break;
        case 1:
            switch (M(s32, a0, 0x54)) {
            case 0:
                M(f32, a0, 0x108) = njSqrt((M(f32, a0, 0x80) * M(f32, a0, 0x80)) + (M(f32, a0, 0x88) * M(f32, a0, 0x88)));
                M(f32, a0, 0x10c) = (f32) ((s32) ((((double) atan2f(M(f32, a0, 0x80), M(f32, a0, 0x88))) * 65536.0) / 6.283184));
                M(f32, a0, 0x110) = 512.0f;
                M(f32, a0, 0x114) = 2.0f;
                M(s32, a0, 0x54)++;
            case 1:
                if (M(f32, a0, 0x108) < 4e+02f) {
                M(f32, a0, 0x108) = M(f32, a0, 0x108) + 2.0f;
            } else
                if (4e+02f < M(f32, a0, 0x108)) {
                M(f32, a0, 0x108) = M(f32, a0, 0x108) - 2.0f;
            }
                if (M(f32, a0, 0x110) < 1792.0f) {
                M(f32, a0, 0x110) = M(f32, a0, 0x110) + 128.0f;
            }
                M(f32, a0, 0x10c) = M(f32, a0, 0x10c) + (M(f32, a0, 0x110) * (4e+02f / M(f32, a0, 0x108)));
                M(f32, a0, 0x80) = njSin((s32) M(f32, a0, 0x10c)) * M(f32, a0, 0x108);
                M(f32, a0, 0x88) = njCos((s32) M(f32, a0, 0x10c)) * M(f32, a0, 0x108);
                M(f32, a0, 0x84) = M(f32, a0, 0x84) + M(f32, a0, 0x114);
                if (M(f32, a0, 0x114) < 5.0f) {
                M(f32, a0, 0x114) = M(f32, a0, 0x114) + 0.25f;
            }
                M(s32, a0, 0xa8) = M(s32, a0, 0xa8) + 0x200;
                break;
        }
            break;
    }
    if (BtlMotionEventFind(a0, 2, 0)) {
        M(s32, a0, 0x3c) = 0;
    }
}
