#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

void func_016D24B0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = (a0 + 0x5780);
    *(s32 *)v4 = 1;
    M(Block12, v4, 8) = M(Block12, a0, 4);
    vC = (v4 + 20);
    v8 = 0;
    while (v8 < 4) {
        *(s32 *)vC = 0;
        M(s32, vC, 0x4) = (-(v8 * 16));
        M(s32, vC, 0x8) = 0;
        v10 = 44;
        while (v10 >= 0) {
            ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)vC)->e[v10].a = 0;
            v10 = (v10 - 1);
        }
        M(s32, vC, 0xc0) = (v8 * 0x4000);
        v8 = (v8 + 1);
        vC = (vC + 0x174);
    }
}
