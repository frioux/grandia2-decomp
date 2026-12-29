#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitCallbacksPtr[];
extern s32 BtlMod10AUnitCallback();
extern s32 BtlMod10ADraw();

void BtlMod10AInit(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c) = BattleAlloc(0x1b4);
    *(s32 *)v4 = 0;
    v8 = 0;
    while (v8 < 12) {
        ((struct { u8 pad[4]; struct { s32 a; u8 p[32]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitCallbacksPtr))[*(s32 *)a0]) = BtlMod10AUnitCallback;
    M(s32, a0, 0xfc) = BtlMod10ADraw;
}
