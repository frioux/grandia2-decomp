#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_01242820(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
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
    f32 v50[4];
    f32 v60[4];
    s32 v70;
    s32 v74;
    s32 v78;
    s32 v7C;
    s32 v80;
    s32 v84;
    f32 v88;
    f32 v8C;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v60[1] = (v60[2] = (v60[3] = 1.0f));
    v32 = 128;
    v30 = 128;
    v34 = (v36 = v30 >> 1);
    v3A = 0;
    v38 = 0;
    v3E = 255;
    v3C = 255;
    v42 = 0;
    v40 = 0;
    v28 = a1 + 40;
    v2C = (u8 *) (&v30);
    v24 = (s32) ((((f32) syRand()) / 32768.0f) * 65536.0f);
    v70 = a1 + 0x1e4;
    v74 = a1 + 0x4284;
    while (((u32) v70) < v74) {
        v78 = v70 + 64;
        v7C = v70 + 0x240;
        while (((u32) v78) < v7C) {
            if (0.0f < M(f32, v78, 0xc)) {
                v60[0] = (v60[1] = (v60[2] = (v60[3] = (((((f32) syRand()) / 32768.0f) * 0.25f) + 0.75f) * M(f32, v78, 0xc))));
                njSetConstantMaterial((u8 *) v60);
                v50[0] = (*((f32 *) v78)) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x20);
                v50[1] = M(f32, v78, 0x4) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x24);
                v50[2] = M(f32, v78, 0x8) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x28);
                njUnitVector((u8 *) v50);
                v80 = (s32) ((((f32) syRand()) / 32768.0f) * 65536.0f);
                v84 = (s32) ((((f32) syRand()) / 32768.0f) * 32768.0f);
                v88 = (((f32) syRand()) / 32768.0f) * 32.0f;
                v8C = (((((f32) syRand()) / 32768.0f) * 0.5f) + 0.75f) * ((M(f32, v78, 0xc) * 0.5f) + 0.5f);
                v10[3] = (v20 = v8C);
                v8C = v8C * 128.0f;
                v10[0] = ((*((f32 *) v78)) + ((njCos(v84) * njCos(v80)) * v88)) - (v50[0] * v8C);
                v10[1] = (M(f32, v78, 0x4) + (njSin(v84) * v88)) - (v50[1] * v8C);
                v10[2] = (M(f32, v78, 0x8) + ((njCos(v84) * njSin(v80)) * v88)) - (v50[2] * v8C);
                njDrawSprite3D((u8 *) v10, 0, 50);
            }
            v78 = v78 + 16;
        }
        v70 = v70 + 0x2050;
    }
}
