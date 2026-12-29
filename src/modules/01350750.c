#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01350750(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture(M(s32, v4, 0xc));
    njReleaseTexture(M(s32, v4, 0x24));
    BattleFree(M(s32, v4, 0xc));
    BattleFree(M(s32, v4, 0x24));
    v8 = 0;
    while (v8 < 5) {
        BattleFree(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
        BattleFree(((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
        v8 = (v8 + 1);
    }
    BattleFree(M(s32, v4, 0x8));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
