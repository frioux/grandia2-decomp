#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 gFxMod157Effect[];
extern s32 FxMod157Draw();

void FxMod157MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    v10 = *(s32 *)gFxMod157Effect;
    v14 = M(s32, v10, 0x14);
    if (a1 == 31) {
        M(s32, v14, 0x68)++;
    } else if (a1 == 41) {
        M(s32, v14, 0x4c) = 0;
        M(s32, v14, 0x50) = 0;
        M(s32, v14, 0x60) = 0;
        M(f32, v14, 0x54) = 1.0f;
        if (*(s32 *)(M(s32, v10, 0x18)) < 4) {
            if (M(s32, M(s32, v10, 0x18), 0x48) == 163) {
                M(f32, v14, 0x5c) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, v10, 0x18), 0x78)]), 0x48))), 0x4)));
            } else {
                M(f32, v14, 0x5c) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, v10, 0x18), 0x78)]), 0x1c)));
            }
        } else {
            v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, M(s32, v10, 0x18), 0x120)))->e[M(s32, M(s32, v10, 0x18), 0x74)]);
            M(f32, v14, 0x5c) = ((f32)(M(s16, v18, 0x24)));
        }
        M(f32, v14, 0x5c) = (M(f32, v14, 0x5c) * 1.884862f);
        M(s32, v10, 0x24) = FxMod157Draw;
        SePlayHeld(0x5f3, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, v10, 0x18), 0x58)])) + 128));
    } else if (a1 == 96) {
        M(s32, v14, 0x4c) = 2;
        M(f32, v14, 0x58) = 0.037298f;
        SePlayHeld(0x5f4, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, v10, 0x18), 0x58)])) + 128));
    } else if (a1 == 108) {
        M(s32, v14, 0x4c) = 3;
    }
    switch (a1) {
    case 20:
        SePlayHeld(0x5f1, 0);
        SePlayHeld(0x5f2, 0);
        break;
    }
}
