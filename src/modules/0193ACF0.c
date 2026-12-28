#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_0193ACF0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 72));
    njReleaseTexture(M(s32, v4, 0x8));
    njReleaseTexture(M(s32, v4, 0x10));
    njReleaseTexture(M(s32, v4, 0x3c));
    BattleFree(M(s32, v4, 0x8));
    BattleFree(M(s32, v4, 0x10));
    BattleFree(M(s32, v4, 0x3c));
    BattleFree(M(s32, v4, 0xc));
    BattleFree(M(s32, v4, 0x40));
    BattleFree(M(s32, v4, 0x44));
    v8 = 0;
    while (v8 < 10) {
        BattleFree(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
        v8 = (v8 + 1);
    }
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
