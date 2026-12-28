#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016B0410(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = M(s32, a0, 0x14);
    njReleaseTexture((v8 + 20));
    v4 = 0;
    while (v4 < 6) {
        njReleaseTexture((s32)((u8 *)&((struct { u8 pad[100]; struct { u8 b[8]; } e[1]; } *)v8)->e[v4]));
        v4 = (v4 + 1);
    }
    BattleFree(M(s32, a0, 0x14));
}
