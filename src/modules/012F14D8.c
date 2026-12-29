#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void BtlMod12FDraw(s32 a0) {
    s32 v4;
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
    s16 v30;
    s16 v32;
    s16 v34;
    s16 v36;
    s16 v38;
    s16 v3A;
    s16 v3C;
    s16 v3E;
    s16 v40;
    s16 v42;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50;
    f32 v54;
    f32 v58;
    s32 pad5C;
    f32 v60;
    f32 v64;
    f32 v68;
    f32 v6C;
    s32 v70;
    s32 v74;
    f32 v78;
    v4 = M(s32, a0, 0x118);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v64 = 0.50980395f;
    v68 = 0.39215687f;
    v6C = 1.0f;
    v32 = 128;
    v30 = 128;
    v34 = v36 = (v30 >> 1);
    v3A = 0;
    v38 = 0;
    v3E = 255;
    v3C = 255;
    v42 = 0;
    v28 = (v4 + 0x12c);
    v2C = ((u8 *)&v30);
    v70 = (v4 + 0x140);
    v74 = (v4 + 0x1740);
    while (((u32)v70 < v74)) {
        if (0.0f < M(f32, v70, 0x20)) {
            v60 = M(f32, v70, 0x20);
            njSetConstantMaterial(((u8 *)&v60));
            njControl3D(32);
            v50 = (M(f32, v70, 0x8) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            v54 = (M(f32, v70, 0xc) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            v58 = (M(f32, v70, 0x10) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)&v50));
            v78 = M(f32, v70, 0x24);
            v40 = (((M(s32, v70, 0x4)) >> 1) % 24);
            v1C = v20 = v78;
            v78 = (v78 * 128.0f);
            v10 = (M(f32, v70, 0x8) - (v50 * v78));
            v14 = (M(f32, v70, 0xc) - (v54 * v78));
            v18 = (M(f32, v70, 0x10) - (v58 * v78));
            v24 = M(s32, v70, 0x28);
            njDrawSprite3D(((u8 *)&v10), 0, 51);
        }
        v70 = (v70 + 44);
    }
}
