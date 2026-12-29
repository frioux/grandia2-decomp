#include "common.h"
#include "btl_slots.h"

struct F { u8 p[12]; f32 m; };
#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod1A4Spawn(s32);

void func_01A42A18(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 36);
    switch (*(s32 *)v8) {
    case 1:
        M(s32, v8, 0x10) = 0;
        M(s32, v8, 0x8) = 0;
        M(s32, v8, 0xc) = 0;
        M(f32, v4, 0x20) = -0.1171875f;
        BtlFadeStart(1, 0xffffffff, 0xffffff, 32);
        SePlayHeld(0x762, 0);
        M(s32, v4, 0x854) = -1;
        M(s32, v4, 0x858) = SePlayHeld(0x768, 0);
        SePlayHeld(0x769, 0);
        (*(s32 *)v8)++;
    case 2:
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + 0.0027777778f);
        if (1.0f <= M(f32, v8, 0x10)) {
            BtlFadeStart(1, 0xffffffff, 0xffffff, 48);
            SePlayHeld(0x763, 0);
            if ((((f32)syRand()) / 32768.0f) < 0.67f) {
                if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                    SePlayEx(0x764, 8, 64, 0);
                } else {
                    SePlayEx(0x765, 8, 192, 0);
                }
            }
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) & (-5));
            M(f32, v8, 0x10) = 1.0f;
            M(s32, a0, 0x10) = 0;
            M(f32, a0, 0x14) = M(f32, a0, 0x18) = M(f32, a0, 0x1c) = 0.0f;
            (*(s32 *)v8)++;
            M(s32, v8, 0x4) = -64;
        } else if ((((f32)syRand()) / 32768.0f) < (M(f32, v8, 0x10) * 0.015f)) {
            BtlFadeStart(1, 0xffffffff, 0xffffff, 32);
            SePlayHeld(0x763, 0);
            if ((((f32)syRand()) / 32768.0f) < 0.67f) {
                if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                    SePlayEx(0x764, 8, 64, 0);
                } else {
                    SePlayEx(0x765, 8, 192, 0);
                }
            }
            if (M(s32, v4, 0x854) < 0) {
                M(s32, v4, 0x854) = SePlayHeld(0x767, 0);
            }
        }
        M(f32, v8, 0x20) = M(f32, v8, 0x10);
        M(f32, v8, 0x1c) = M(f32, v8, 0x10);
        M(f32, v8, 0x2c) = ((M(f32, v8, 0x1c) * M(f32, v8, 0x1c)) * M(f32, v8, 0x1c));
        M(f32, v8, 0x28) = (1.0f - ((1.0f - M(f32, v8, 0x10)) * (1.0f - M(f32, v8, 0x10))));
        M(f32, v8, 0x18) = (M(f32, v8, 0x28) * M(f32, v8, 0x28));
        if (M(f32, v8, 0xc) < 8.0f) {
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 0.0625f);
        }
        break;
    case 3:
        if (M(s32, v8, 0x4) > 0) {
            if (M(s32, v8, 0x4) < 0x201) {
                M(f32, a0, 0x84) = (M(f32, a0, 0x84) - 0.4f);
                BtlUnitsSetSpeed(a0, 1, (1.0f - (((f32)(M(s32, v8, 0x4))) / 512.0f)));
                M(f32, a0, 0x10) = (1.0f - (M(f32, a0, 0xc) * M(f32, a0, 0xc)));
                if (!((M(s32, v8, 0x4) != 0x200) || (M(s32, v4, 0x858) < 0))) {
                    sdStop(M(s32, v4, 0x858));
                }
                if (M(s32, v8, 0x4) == 0x1aa) {
                    SePlayHeld(0x766, 0);
                }
            }
            if (M(s32, v8, 0x4) >= 0x1d1) {
                M(f32, v8, 0x10) = (M(f32, v8, 0x10) - 0.0052083335f);
                if (M(f32, v8, 0x10) <= 0.0f) {
                    *(s32 *)v8 = 0;
                    M(s32, a0, 0x104) = 0;
                    BtlUnitsSetSpeed(a0, 1, 0.0f);
                    return;
                }
                M(f32, v8, 0xc) = (M(f32, v8, 0x10) * 8.0f);
                if (M(s32, v8, 0x4) == 0x1f0) {
                    (*(s32 (**)(s32, s32, u32, s32))BtlFadeStartSlot)(1, 0xc0c0c0, 0xffc0c0c0, 128);
                }
                if (!((M(s32, v8, 0x4) != 0x270) || (M(s32, v4, 0x854) < 0))) {
                    sdStop(M(s32, v4, 0x854));
                }
            } else if ((((f32)syRand()) / 32768.0f) < (M(f32, v8, 0x10) * 0.015f)) {
                BtlFadeStart(1, 0xffffffff, 0xffffff, 32);
                SePlayHeld(0x763, 0);
                if ((((f32)syRand()) / 32768.0f) < 0.67f) {
                    if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                        SePlayEx(0x764, 8, 64, 0);
                    } else {
                        SePlayEx(0x765, 8, 192, 0);
                    }
                }
            }
            M(f32, v8, 0x20) = M(f32, v8, 0x10);
        } else if ((((f32)syRand()) / 32768.0f) < (M(f32, v8, 0x10) * 0.015f)) {
            BtlFadeStart(1, 0xffffffff, 0xffffff, 32);
            SePlayHeld(0x763, 0);
            if ((((f32)syRand()) / 32768.0f) < 0.67f) {
                if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                    SePlayEx(0x764, 8, 64, 0);
                } else {
                    SePlayEx(0x765, 8, 192, 0);
                }
            }
        }
        break;
    }
    M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 0.02f);
    if (M(f32, v8, 0x14) < 0.0f) {
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + 1.0f);
    }
    M(f32, v8, 0x24) = (M(f32, v8, 0x24) - 0.05f);
    if (M(f32, v8, 0x24) < 0.0f) {
        M(f32, v8, 0x24) = (M(f32, v8, 0x24) + 1.0f);
    }
    M(s32, v8, 0x4)++;
    M(f32, a0, 0x108) = ((M(s32, v8, 0x8)) & 2 ? ((struct F *)v8)->m : -((struct F *)v8)->m);
    M(s32, v8, 0x8)++;
    if (M(f32, v4, 0x20) < 0.5f) {
        M(f32, v4, 0x20) = (M(f32, v4, 0x20) + 0.0009765625f);
    }
    if ((((f32)syRand()) / 32768.0f) < (M(f32, v4, 0x20) * M(f32, v8, 0x10))) {
        FxMod1A4Spawn(a0);
    }
}
