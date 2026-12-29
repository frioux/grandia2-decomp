#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_014800A8(s32, s32);
extern s32 func_01480320(s32, s32);
extern s32 func_01480628(s32);
extern s32 func_01481210(s32, s32);
extern s32 func_01482278();
extern s32 BtlMod148CameraShot();

void FxMod148Update(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x28) = 1;
        if (M(s32, v4, 0x1a30) != 184) {
            CameraStart(0, 128, v8, BtlMod148CameraShot);
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01480320(a0, v4);
        if (!M(s32, v4, 0x28)) {
            if (!(M(s32, a0, 0xc) < 97) || (M(s32, v4, 0x1a30) == 184)) {
                func_014800A8(a0, v4);
                M(s32, a0, 0x24) = func_01482278;
                M(s32, a0, 0xc) = 0;
                M(s32, a0, 0x8)++;
            }
        }
        break;
    case 2:
        func_01481210(a0, v4);
        M(s32, a0, 0xc) = 0;
        break;
    case 3:
        M(s32, v4, 0x28)++;
        M(s32, a0, 0x8)++;
    case 4:
        func_01481210(a0, v4);
        break;
    case 5:
        func_01481210(a0, v4);
        CameraStart(1, 128, 0, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 6:
        if (M(s32, a0, 0xc) >= 33) {
            BtlUnitsSetSpeed(v8, 7, (((f32)((M(s32, a0, 0xc)) - 32)) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
            if (M(s32, a0, 0xc) == 64) {
                M(s32, a0, 0x24) = 0;
                func_01480628(a0);
                *(s32 *)a0 = 0;
                M(s32, v8, 0x50)++;
                M(s32, v8, 0x54) = 0;
            }
        }
        break;
    }
}
