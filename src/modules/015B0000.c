#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod15BUpdate();
extern s32 func_015B1448(s32, s32);

s32 FxMod15BEntry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0xcb8);
    v4 = M(s32, a0, 0x14);
    func_015B1448(v4, a0);
    return FxMod15BUpdate;
}
