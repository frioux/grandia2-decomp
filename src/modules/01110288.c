#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod111After();
extern s32 BtlMod111Draw();

void BtlMod111Init(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c) = BattleAlloc(0x238);
    *(s32 *)v4 = 0;
    v8 = 0;
    while (v8 < 16) {
        ((struct { u8 pad[56]; struct { s32 a; u8 p[28]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    M(s32, a0, 0xf4) = BtlMod111After;
    M(s32, a0, 0xfc) = BtlMod111Draw;
}
