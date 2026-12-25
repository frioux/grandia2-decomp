#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern u8 D_00108338[];
extern s32 func_01500508();

s32 func_01500000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x25e0);
    v4 = M(s32, a0, 0x14);
    v8 = 0;
    while (v8 < 12) {
        vC = (s32)((u8 *)&((struct { u8 pad[192]; struct { u8 b[0x1b8]; } e[1]; } *)v4)->e[v8]);
        v10 = 0;
        while (v10 < 11) {
            *(s32 *)vC = 0;
            v10 = (v10 + 1);
            vC = (vC + 40);
        }
        v8 = (v8 + 1);
    }
    v10 = (v4 + 0x1560);
    vC = 0;
    while (vC < 132) {
        *(s32 *)v10 = 0;
        vC = (vC + 1);
        v10 = (v10 + 32);
    }
    v10 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v10)) {
            ((struct { u8 pad[4]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = vC;
        } else {
            ((struct { u8 pad[4]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = -1;
        }
        vC = (vC + 1);
        v10 = (v10 << 1);
    }
    return func_01500508;
}
