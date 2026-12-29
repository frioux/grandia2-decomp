#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern s32 FxMod181Update();

s32 FxMod181Entry(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    M(s32, a0, 0x14) = BattleAlloc(220);
    v4 = M(s32, a0, 0x14);
    v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
    v8 = 0;
    while (v8 < 12) {
        ((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            M(f32, v4, 0x2c) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            M(f32, v4, 0x2c) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        v14 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, M(s32, a0, 0x18), 0x120)))->e[M(s32, M(s32, a0, 0x18), 0x74)]);
        M(f32, v4, 0x2c) = ((f32)(M(s16, v14, 0x24)));
    }
    vC = ((*(s32 *)btlUnitsPtr) + (*(s32 *)v10 >= 4 ? 0x950 : 0));
    v8 = (*(s32 *)v10 < 4 ? 3 : 7);
    while (v8 >= 0) {
        if (M(s32, vC, 0x48) >= 64) {
            if ((njSqrt((((M(f32, vC, 0x80) - M(f32, v10, 0x80)) * (M(f32, vC, 0x80) - M(f32, v10, 0x80))) + ((M(f32, vC, 0x88) - M(f32, v10, 0x88)) * (M(f32, vC, 0x88) - M(f32, v10, 0x88))))) <= M(f32, v4, 0x2c))) {
                ((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[*(s32 *)vC].a = 1;
            }
        }
        v8 = (v8 - 1);
        vC = (vC + 0x254);
    }
    return FxMod181Update;
}
