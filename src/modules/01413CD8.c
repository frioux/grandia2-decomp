#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_01413CD8(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 pad24;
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
    s32 v78;
    s32 v7C;
    f32 v80;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v60 = 0;
    v64 = 0.078431375f;
    v68 = 0.078431375f;
    v6C = 0.11764706f;
    v32 = 128;
    v30 = 128;
    v34 = v36 = (v30 >> 1);
    v3A = 0;
    v38 = 0;
    v3E = 255;
    v3C = 255;
    v42 = 0;
    v28 = (a1 + 0x164);
    v2C = ((u8 *)&v30);
    v70 = (a1 + 0x1e4);
    v74 = (a1 + 0x4284);
    while (((u32)v70 < v74)) {
        v78 = (v70 + 0x164c);
        v7C = (v70 + 0x204c);
        while (((u32)v78 < v7C)) {
            if (0.0f < M(f32, v78, 0x8)) {
                v60 = M(f32, v78, 0x8);
                njSetConstantMaterial(((u8 *)&v60));
                njControl3D(32);
                v50 = (M(f32, v78, 0x1c) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
                v54 = (M(f32, v78, 0x20) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
                v58 = (M(f32, v78, 0x24) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
                njUnitVector(((u8 *)&v50));
                v80 = (M(f32, v78, 0xc) * 128.0f);
                v40 = ((s32)((1.0f - M(f32, v78, 0x8)) * 24.0f));
                v10 = (M(f32, v78, 0x1c) - (v50 * v80));
                v14 = (M(f32, v78, 0x20) - (v54 * v80));
                v18 = (M(f32, v78, 0x24) - (v58 * v80));
                v1C = v20 = M(f32, v78, 0xc);
                njDrawSprite3D(((u8 *)&v10), 0, M(s32, v78, 0x18));
            }
            v78 = (v78 + 40);
        }
        v70 = (v70 + 0x2050);
    }
}
