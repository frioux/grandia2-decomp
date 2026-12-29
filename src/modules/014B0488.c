#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_014B0178(s32, s32);
extern s32 func_014B0858();
extern s32 func_014B09F8(s32, s32);
extern s32 func_014B1038(s32, s32);
extern s32 BtlMod14BCameraShot();

void FxMod14BUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        CameraStart(2, 96, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_014B0178(a0, v4);
        if (M(s32, a0, 0xc) == 64) {
            if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
                v8 = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
            } else {
                v8 = 0;
            }
            switch (v8) {
            case 143:
                CameraStart(0, 96, M(s32, a0, 0x18), BtlMod14BCameraShot);
                break;
            default:
                CameraStart(8, 128, M(s32, a0, 0x18), 0);
                break;
            }
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v4)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x24) = func_014B0858;
        M(s32, a0, 0x8)++;
    case 4:
        v8 = 0;
        while (v8 < 12) {
            M(s32, v4, 0x1a08) = ((M(s32, v4, 0x1a08)) - (func_014B1038((s32)((u8 *)&((struct { u8 pad[40]; struct { u8 b[0x228]; } e[1]; } *)v4)->e[v8]), a0)));
            v8 = (v8 + 1);
        }
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!(M(s32, v4, 0x1a08))) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        func_014B09F8(a0, v4);
        M(s32, a0, 0x24) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 6:
        if (M(s32, a0, 0xc) >= 0) {
            *(s32 *)a0 = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
        }
        break;
    }
}
