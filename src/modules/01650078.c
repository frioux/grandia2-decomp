#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01650458(s32, s32);
extern s32 func_01650930(s32);
extern s32 FxMod165Draw();
extern s32 BtlMod165CameraShot();
extern s32 func_01651538(s32, s32);
extern s32 func_01651CC8(s32);

void FxMod165Update(s32 a0) {
    s32 pad4;
    s32 v8;
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, v8, 0x19c) = -1;
        M(s32, a0, 0xc) = 0;
        CameraStart(2, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01650458(a0, v8);
        if (!(*(s32 *)v8 || (M(s32, v8, 0x19c) != -1))) {
            M(s32, v8, 0x19c) = SePlayHeld(0x659, 0);
        }
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(0, 120, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), BtlMod165CameraShot);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            func_01651CC8(v8);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = FxMod165Draw;
        SePlayHeld(0x65a, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        func_01651538(v8, a0);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (M(s32, a0, 0xc) == 40) {
            SePlayHeld(0x65b, 0);
        }
        if (M(s32, a0, 0xc) == 88) {
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            SePlayHeld(0x65c, 0);
            if (M(s32, v8, 0x19c) != -1) {
                sdStop(M(s32, v8, 0x19c));
            }
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0x18c)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        func_01650930(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}
