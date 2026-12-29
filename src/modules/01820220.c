#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod182MotionPost();
extern s32 BtlMod182DrawPost();

void func_01820220(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c) = BattleAlloc(0x114);
    M(s32, v4, 0x110) = 0;
    v8 = 0;
    while (v8 < 4) {
        ((struct { struct { s32 a; u8 p[64]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    M(s32, a0, 0xf4) = BtlMod182MotionPost;
    M(s32, a0, 0xfc) = BtlMod182DrawPost;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 8);
}
