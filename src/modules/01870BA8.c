#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 modelNodeHookPtr[];
extern u8 btlUnitBlendPtr[];
extern s32 func_01870E18();

void BtlMod187DrawPre(s32 a0) {
    s32 v4;
    v4 = -1;
    if (!(!(0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 24)) || (M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) < 64))) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 56;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 54;
    }
    if (!(!(0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 20)) || (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64))) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 52;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 50;
    }
    if (!(!(0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 28)) || (M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0x48) < 64))) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 24;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 3;
    }
    if (v4 >= 0) {
        njGetMatrix(((*(s32 *)modelNodeHookPtr) + 64));
        *(s32 *)(*(s32 *)modelNodeHookPtr) = v4;
        M(s32, *(s32 *)modelNodeHookPtr, 0x4) = func_01870E18;
    }
}
