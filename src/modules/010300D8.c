#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitCallbacksPtr[];
extern s32 BtlMod103After();
extern s32 BtlMod103UnitCallback();
extern s32 BtlMod103Draw();

void BtlMod103Init(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c) = BattleAlloc(0x320);
    v8 = 0;
    while (v8 < 4) {
        ((struct { u8 pad[0x220]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v8].a = 0;
        ((struct { u8 pad[0x1c0]; struct { s32 a; u8 p[20]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    v8 = 0;
    while (v8 < 16) {
        ((struct { struct { s32 a; u8 p[24]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    M(s32, a0, 0xf4) = BtlMod103After;
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitCallbacksPtr))[*(s32 *)a0]) = BtlMod103UnitCallback;
    M(s32, a0, 0xfc) = BtlMod103Draw;
}
