#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_014455D8[];

void func_01440C58(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    v28 = (a1 + 0x258);
    v2C = D_014455D8;
    v24 = 0;
    v1C = v20 = 1.0f;
    v10 = M(f32, a0, 0x8);
    v18 = M(f32, a0, 0x10);
    if (((*(s32 *)a0) & 0x400)) {
        v14 = ((M(f32, a0, 0xc) + M(f32, a0, 0x18)) + M(f32, a0, 0x18));
    } else {
        v14 = (M(f32, a0, 0xc) + M(f32, a0, 0x18));
    }
    if (((*(s32 *)a0) & 0x100)) {
        njDrawSprite3D(((u8 *)&v10), ((M(s32, a0, 0x4)) / 2), 52);
    } else {
        njDrawSprite3D(((u8 *)&v10), ((M(s32, a0, 0x4)) / 2), 48);
    }
    if (((*(s32 *)a0) & 0x400)) {
        v14 = (M(f32, a0, 0xc) + M(f32, a0, 0x18));
    } else {
        v14 = ((M(f32, a0, 0xc) + M(f32, a0, 0x18)) + M(f32, a0, 0x18));
    }
    if (((*(s32 *)a0) & 0x200)) {
        njDrawSprite3D(((u8 *)&v10), (((M(s32, a0, 0x4)) / 2) + 16), 52);
    } else {
        njDrawSprite3D(((u8 *)&v10), (((M(s32, a0, 0x4)) / 2) + 16), 48);
    }
}
