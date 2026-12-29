#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitMaskPtr[];
extern s32 FxMod14EUpdate();

s32 FxMod14EEntry(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    M(s32, a0, 0x14) = BattleAlloc(0xf20);
    v4 = M(s32, a0, 0x14);
    v8 = 0;
    while (v8 < 12) {
        vC = (s32)((u8 *)&((struct { u8 pad[192]; struct { u8 b[200]; } e[1]; } *)v4)->e[v8]);
        v10 = 0;
        while (v10 < 5) {
            *(s32 *)vC = 0;
            v10 = (v10 + 1);
            vC = (vC + 40);
        }
        v8 = (v8 + 1);
    }
    v10 = (v4 + 0xa20);
    vC = 0;
    while (vC < 40) {
        *(s32 *)v10 = 0;
        vC = (vC + 1);
        v10 = (v10 + 32);
    }
    v10 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v10)) {
            ((struct { u8 pad[4]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = vC;
        } else {
            ((struct { u8 pad[4]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = -1;
        }
        vC = (vC + 1);
        v10 = (v10 << 1);
    }
    return FxMod14EUpdate;
}
