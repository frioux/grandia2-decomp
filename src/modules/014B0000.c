#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod14BUpdate();
extern s32 func_014B0E90(s32, s32);

s32 FxMod14BEntry(s32 a0) {
    s32 v4;
    s32 v8;
    M(s32, a0, 0x14) = BattleAlloc(0x1a0c);
    v4 = M(s32, a0, 0x14);
    *(s32 *)v4 = 0;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    UtilFillWords((v4 + 20), 3, 0);
    UtilFillWords((v4 + 32), 2, 0);
    M(s32, v4, 0x1a08) = 0;
    v8 = 0;
    while (((u32)v8 < 12)) {
        func_014B0E90((s32)((u8 *)&((struct { u8 pad[40]; struct { u8 b[0x228]; } e[1]; } *)v4)->e[v8]), v8);
        if (((struct { u8 pad[48]; struct { s32 a; u8 p[0x224]; } e[1]; } *)v4)->e[v8].a) {
            M(s32, v4, 0x1a08)++;
        }
        v8 = (v8 + 1);
    }
    return FxMod14BUpdate;
}
