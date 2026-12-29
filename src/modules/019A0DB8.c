#include "common.h"
#include "btl_slots.h"

extern u8 btlUnitsPtr[];
extern u8 modelNodeHookPtr[];

void func_019A0DB8(s32 a0, s32 a1) {
    switch ((a1 & 255)) {
    case 199:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0xc24), ((*(s32 *)btlUnitsPtr) + 0xba4));
        njPopMatrixEx();
        break;
    case 204:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x9d0), ((*(s32 *)btlUnitsPtr) + 0x950));
        njPopMatrixEx();
        break;
    case 193:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0xe78), ((*(s32 *)btlUnitsPtr) + 0xdf8));
        njPopMatrixEx();
        break;
    case 198:
        njPushMatrixEx();
        njSetMatrix(0, ((*(s32 *)modelNodeHookPtr) + 64));
        DrawViewSet(0);
        EnvLightPickNearest(((*(s32 *)btlUnitsPtr) + 0x9d0), ((*(s32 *)btlUnitsPtr) + 0x950));
        njPopMatrixEx();
        break;
    }
}
