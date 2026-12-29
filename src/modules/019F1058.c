#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 modelNodeHookPtr[];
extern u8 btlUnitBlendPtr[];

void func_019F1058(s32 a0, s32 a1) {
    switch ((a1 & 255)) {
    case 28:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0xc24), ((*(s32 *)btlUnitsPtr) + 0xba4));
        njPopMatrixEx();
        break;
    case 33:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        if (((0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 28)) && (M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0x48) >= 64))) {
            EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x10cc), ((*(s32 *)btlUnitsPtr) + 0x104c));
        } else {
            EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x9d0), ((*(s32 *)btlUnitsPtr) + 0x950));
        }
        njPopMatrixEx();
        break;
    case 38:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        if (((0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 24)) && (M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) >= 64))) {
            EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0xe78), ((*(s32 *)btlUnitsPtr) + 0xdf8));
        } else {
            EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x9d0), ((*(s32 *)btlUnitsPtr) + 0x950));
        }
        njPopMatrixEx();
        break;
    case 43:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x9d0), ((*(s32 *)btlUnitsPtr) + 0x950));
        njPopMatrixEx();
        break;
    }
}
