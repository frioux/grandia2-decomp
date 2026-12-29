#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 func_01660058(s32, s32);
extern s32 func_01660BB0(s32, s32);
extern s32 func_01661690(s32, s32);
extern s32 func_016625F8(s32);
extern s32 FxMod166Draw();
extern s32 BtlMod166CameraShot();

void FxMod166Update(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        M(s32, v4, 0x10d0) = -1;
        M(s32, a0, 0xc) = 0;
        CameraStart(2, 128, v8, 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01660058(a0, v4);
        if (!(*(s32 *)v4 || (M(s32, v4, 0x10d0) != -1))) {
            M(s32, v4, 0x10d0) = SePlayHeld(0x65e, 0);
        }
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(0, 80, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), BtlMod166CameraShot);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v4)) {
            func_01660BB0(a0, v4);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = FxMod166Draw;
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        switch (M(s32, a0, 0xc)) {
        case 0:
            SePlayHeld(0x65f, 0);
            M(s32, v4, 0x44)++;
            M(s32, v4, 0x54)++;
            M(s32, v4, 0x84)++;
            break;
        case 20:
            M(s32, v4, 0x38)++;
            M(s32, *(s32 *)btlCameraShotPtr, 0x8)++;
            M(s32, v4, 0xb4)++;
            M(s32, v4, 0x120)++;
            break;
        case 180:
            SePlayHeld(0x660, 0);
            break;
        case 0x110:
            M(s32, v4, 0x38)++;
            M(s32, v4, 0x44)++;
            M(s32, v4, 0x9c4)++;
            SePlayHeld(0x661, 0);
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            break;
        case 0x168:
            M(s32, a0, 0x8)++;
            break;
        }
        func_01661690(a0, v4);
        break;
    case 5:
        func_016625F8(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}
