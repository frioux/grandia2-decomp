#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod164Update();
extern s32 func_01640E90(s32, s32);

s32 FxMod164Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0xc88);
    v4 = M(s32, a0, 0x14);
    func_01640E90(v4, a0);
    return FxMod164Update;
}
