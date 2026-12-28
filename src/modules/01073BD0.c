#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01073BD0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture(M(s32, v4, 0x8));
    njReleaseTexture(M(s32, v4, 0x3c));
    njReleaseTexture(M(s32, v4, 0x70));
    njReleaseTexture(M(s32, v4, 0x7c));
    BattleFree(M(s32, v4, 0x8));
    BattleFree(M(s32, v4, 0x3c));
    v8 = 0;
    while (v8 < 12) {
        BattleFree(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
        BattleFree(((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
        v8 = (v8 + 1);
    }
    BattleFree(M(s32, v4, 0x70));
    BattleFree(M(s32, v4, 0x74));
    BattleFree(M(s32, v4, 0x78));
    BattleFree(M(s32, v4, 0x7c));
    BattleFree(M(s32, v4, 0x80));
    BattleFree(M(s32, v4, 0x84));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
