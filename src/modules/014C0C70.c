#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 func_014C0198(s32, s32);
extern s32 func_014C0600(s32);
extern s32 func_014C0718(s32, s32);
extern s32 func_014C10E8(s32, s32);
extern s32 func_014C13C8(s32, s32);
extern s32 FxMod14CDraw();
extern s32 BtlMod14CCameraShot();
extern s32 BtlMod14CCameraShot2();

void FxMod14CUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        CameraStart(2, 128, v8, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_014C0198(a0, v4);
        if (!(*(s32 *)v4)) {
            func_014C0718(a0, v4);
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) >= 64) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, *(s32 *)btlCameraShotPtr, 0x10) = a0;
            CameraStart(0, 120, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), BtlMod14CCameraShot);
            M(s32, a0, 0x24) = FxMod14CDraw;
            M(s32, v4, 0x250)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
    case 4:
        if (M(s32, a0, 0x8) < 4) {
            func_014C10E8(a0, v4);
            break;
        } else {
            SePlayHeld(0x5aa, 0);
            (((struct { u8 pad[92]; struct { s32 a; u8 p[28]; } e[1]; } *)v4)->e[func_014C13C8(a0, v4)].a)++;
            if (M(s32, v4, 0x44) >= 2) {
                M(s32, *(s32 *)btlCameraShotPtr, 0x10) = a0;
                CameraStart(0, ((M(s32, v4, 0x44)) * 70), (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), BtlMod14CCameraShot2);
            }
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
    case 5:
        func_014C10E8(a0, v4);
        if (!(M(s32, v4, 0x44))) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, v4, 0x250)++;
            M(s32, a0, 0x8)++;
        }
        break;
    case 6:
        func_014C10E8(a0, v4);
        if (!(M(s32, v4, 0x250))) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) == 10) {
            func_014C0600(a0);
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 64, 0, 0);
        }
        break;
    }
}
