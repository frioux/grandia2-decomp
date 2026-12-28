#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern s32 func_013D56C0(s32, f32);

void func_013D50B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
    s32 v34;
    s32 v38;
    s32 v3C;
    s16 v40;
    s16 v42;
    s16 v44;
    s16 v46;
    s16 v48;
    s16 v4A;
    s16 v4C;
    s16 v4E;
    s16 v50;
    s16 v52;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    f32 v70[4];
    f32 v80[4];
    v4 = M(s32, a0, 0x118);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    func_013D56C0((v4 + 0x4d4), M(f32, v4, 0x4e8));
    njSetTexture((v4 + 28));
    v8 = (v4 + 112);
    vC = (v4 + 0x470);
    while ((u32)v8 < vC) {
        M(f32, M(s32, v4, 0x8), 0x8) = *(f32 *)v8;
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v8, 0x4);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v8, 0x8);
        M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v8, 0xc);
        njCnkEasyDrawMotion(M(s32, v4, 0x8), M(s32, v4, 0xc), M(f32, v4, 0x6c));
        v8 = (v8 + 16);
    }
    DrawViewSet(0);
    if (!(!(1.0f < M(f32, v4, 0x6c)) || !(0.0f < M(f32, v4, 0x4d0)))) {
        v14 = ((((u32)(M(f32, v4, 0x4d0) * 127.0f)) * 0x1000000) | 0xffffff);
        v10 = (v4 + 0x470);
        M(s32, v10, 0x14) = v14;
        v10 = (v10 + 24);
        M(s32, v10, 0x14) = v14;
        v10 = (v10 + 24);
        M(s32, v10, 0x14) = v14;
        v10 = (v10 + 24);
        M(s32, v10, 0x14) = v14;
        njSetTexture((v4 + 48));
        njSetTextureNum(0);
        njDrawTexture3D((v4 + 0x470), 4, 1);
    }
    if (0.0f < M(f32, v4, 0x4e8)) {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        v70[1] = v70[2] = v70[3] = 1.0f;
        v42 = 64;
        v40 = 64;
        v44 = v46 = (v40 >> 1);
        v4A = 0;
        v48 = 0;
        v4E = 255;
        v4C = 255;
        v52 = 0;
        v20[3] = v30 = 1.0f;
        v38 = (v4 + 92);
        v3C = ((u8 *)&v40);
        v14 = (v4 + 0x4ec);
        v10 = (v4 + 0x5cc);
        while ((u32)v14 < v10) {
            v70[0] = ((M(f32, v4, 0x4e8) * (((((f32)syRand()) / 32768.0f) * 0.5f) + 0.75f)) * M(f32, v4, 0x4d0));
            if (1.0f < v70[0]) {
                v70[0] = 1.0f;
            }
            njSetConstantMaterial(((u8 *)v70));
            njControl3D(32);
            v50 = M(u16, v14, 0x10);
            v60[0] = (*(f32 *)v14 - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            v60[1] = (M(f32, v14, 0x4) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            v60[2] = (M(f32, v14, 0x8) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)v60));
            v20[0] = (*(f32 *)v14 - (v60[0] * 64.0f));
            v20[1] = (M(f32, v14, 0x4) - (v60[1] * 64.0f));
            v20[2] = (M(f32, v14, 0x8) - (v60[2] * 64.0f));
            v34 = M(s32, v14, 0x14);
            v50 = M(u16, v14, 0x10);
            njDrawSprite3D(((u8 *)v20), 0, M(s32, v14, 0x18));
            v14 = (v14 + 28);
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v80[0] = v80[1] = v80[2] = v80[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v80));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
