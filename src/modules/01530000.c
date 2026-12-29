#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod153Update();

s32 FxMod153Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(176);
    v4 = M(s32, a0, 0x14);
    if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
        M(s32, v4, 0xac) = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
    } else {
        M(s32, v4, 0xac) = 0;
    }
    return FxMod153Update;
}
