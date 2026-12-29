#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod165Update();
extern s32 func_016514C0(s32, s32);

s32 FxMod165Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x1a0);
    v4 = M(s32, a0, 0x14);
    func_016514C0(v4, a0);
    return FxMod165Update;
}
