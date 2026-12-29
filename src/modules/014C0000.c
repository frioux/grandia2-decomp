#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern s32 FxMod14CUpdate();
extern s32 func_014C1F48();

s32 FxMod14CEntry(s32 a0) {
    s32 v4;
    s8 v8;
    u8 pad9;
    u8 padA;
    u8 padB;
    s32 vC;
    M(s32, a0, 0x14) = BattleAlloc(0x868);
    v4 = M(s32, a0, 0x14);
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            v8 = M(u8, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x1);
        } else {
            v8 = M(u8, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x17);
        }
    } else {
        vC = M(s32, M(s32, a0, 0x18), 0x120);
        v8 = M(u8, (({ register s32 b = vC; b; }) + ({ (M(s32, M(s32, a0, 0x18), 0x74)) * 60; })), 0xfa);
    }
    if (v8 != 6) {
        M(s32, v4, 0x4) = 0;
    } else {
        M(s32, v4, 0x4) = 1;
    }
    if (!(M(s32, v4, 0x4))) {
        return FxMod14CUpdate;
    } else {
        return func_014C1F48;
    }
}
