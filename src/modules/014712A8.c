#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];

void FxMod147MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x10) = a1;
    switch (M(s32, v14, 0xc)) {
    case 0:
        break;
    case 1:
        if (a1 >= 75) {
            M(s32, v14, 0xc)++;
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            BtlCamMotionStart(*(s32 *)v14, M(s32, v14, 0x4), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.5f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v14, 0x14);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = M(f32, v14, 0x28);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v14, 0x18);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v14, 0x1c);
            M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = M(f32, v14, 0x2c);
            M(s32, v14, 0x20)++;
        }
        break;
    case 2:
        if (a1 >= 160) {
            M(s32, v14, 0xc)++;
            EnvStageSetFlags(17);
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 2, 1.0f);
        }
        break;
    case 3:
        if (a1 >= 215) {
            M(s32, v14, 0xc)++;
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
        }
        break;
    case 4:
        if (a1 >= 217) {
            M(s32, v14, 0xc)++;
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
            BtlCamShakeStart(40, 15.0f, 5.0f, 15.0f, 5.0f, 0);
        }
        break;
    case 5:
        if (a1 >= 227) {
            M(s32, v14, 0xc)++;
            BtlCamShakeStart(180, 5.0f, 0.0f, 5.0f, 0.0f, 0);
        }
    }
    switch (a1) {
    case 77:
        SePlayHeld(0x58f, 0);
        break;
    case 109:
        SePlayHeld(0x589, 0);
        break;
    case 149:
        SePlayHeld(0x58a, 0);
        break;
    case 160:
        SePlayHeld(0x58b, 0);
        break;
    case 174:
        SePlayHeld(0x58c, 0);
        break;
    case 214:
        SePlayHeld(0x58d, 0);
        break;
    case 229:
        SePlayHeld(0x58e, 0);
        break;
    }
}
