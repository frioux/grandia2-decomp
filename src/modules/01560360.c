#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01560360(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    njReleaseTexture((v4 + 0x350));
    v8 = 0;
    while (v8 < 12) {
        if (((struct { u8 pad[72]; struct { s32 a; u8 p[64]; } e[1]; } *)v4)->e[v8].a) {
            BattleFree(((struct { u8 pad[72]; struct { s32 a; u8 p[64]; } e[1]; } *)v4)->e[v8].a);
        }
        v8 = (v8 + 1);
    }
    BattleFree(M(s32, a0, 0x14));
}
