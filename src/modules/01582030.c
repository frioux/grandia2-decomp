#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01582030(s32 a0, s32 a1, s32 a2) {
    s32 padC;
    s32 pad10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    njControl3D(0);
    M(s32, a1, 0x398) = M(s32, a1, 0x3b4) = M(s32, a1, 0x3d0) = M(s32, a1, 0x3ec) = (((s32)(M(f32, a1, 0x3f4) * 255.0f)) * 0x1010101);
    M(s32, a1, 0x39c) = M(s32, a1, 0x3b8) = M(s32, a1, 0x3d4) = M(s32, a1, 0x3f0) = 0;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((a1 + 248));
    njSetTextureNum(0);
    njDrawTexture3DH((a1 + 0x384), 4, 1);
}
