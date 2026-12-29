#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod148Update();

s32 FxMod148Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x1a34);
    v4 = M(s32, a0, 0x14);
    if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
        M(s32, v4, 0x1a30) = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
    } else {
        M(s32, v4, 0x1a30) = 0;
    }
    return FxMod148Update;
}
