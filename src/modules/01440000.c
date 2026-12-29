#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod144Update();

s32 FxMod144Entry(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x14) = BattleAlloc(0x1350);
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 0x350);
    v8 = 0;
    while (v8 < 128) {
        *(s32 *)vC = 0;
        v8 = (v8 + 1);
        vC = (vC + 32);
    }
    return FxMod144Update;
}
