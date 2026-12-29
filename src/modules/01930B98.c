#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 modelNodeHookPtr[];
extern u8 btlUnitBlendPtr[];
extern s32 func_01930D30();

void BtlMod193DrawPre(s32 a0) {
    s32 v4;
    v4 = -1;
    if (0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 20)) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 57;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 55;
    }
    if (0.0f < *(f32 *)((*(s32 *)btlUnitBlendPtr) + 24)) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 52;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)modelNodeHookPtr))->e[v4].a = 39;
    }
    if (v4 >= 0) {
        njGetMatrix(((*(s32 *)modelNodeHookPtr) + 64));
        *(s32 *)(*(s32 *)modelNodeHookPtr) = v4;
        M(s32, *(s32 *)modelNodeHookPtr, 0x4) = func_01930D30;
    }
}
