#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01482278(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    u8 v10[0x60];
    s32 v70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    f32 v80[4];
    f32 v90[4];
    f32 vA0[4];
    f32 vB0[4];
    u8 vC0[0x40];
    s32 v100;
    s32 v104;
    s32 v108;
    v4 = M(s32, a0, 0x14);
    v70 = ((u8 *)v10);
    M(f32, v70, 0xc) = 1.0f;
    M(f32, v70, 0x10) = 1.0f;
    M(u32, v70, 0x14) = 0xffffffff;
    v70 = (v70 + 24);
    M(s32, v70, 0xc) = 0;
    M(f32, v70, 0x10) = 1.0f;
    M(u32, v70, 0x14) = 0xffffffff;
    v70 = (v70 + 24);
    M(f32, v70, 0xc) = 1.0f;
    M(s32, v70, 0x10) = 0;
    M(u32, v70, 0x14) = 0xffffffff;
    v70 = (v70 + 24);
    M(s32, v70, 0xc) = 0;
    M(s32, v70, 0x10) = 0;
    M(u32, v70, 0x14) = 0xffffffff;
    v80[0] = 1.1e+02f;
    v80[1] = 1.1e+02f;
    *(s32 *)&v80[2] = 0;
    v90[0] = -1.1e+02f;
    v90[1] = 1.1e+02f;
    *(s32 *)&v90[2] = 0;
    vA0[0] = 1.1e+02f;
    vA0[1] = -1.1e+02f;
    *(s32 *)&vA0[2] = 0;
    vB0[0] = -1.1e+02f;
    vB0[1] = -1.1e+02f;
    *(s32 *)&vB0[2] = 0;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 32));
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    v104 = (v4 + 0x1938);
    v100 = (v4 + 56);
    while ((u32)v100 < v104) {
        if (*(s32 *)v100) {
            v108 = ((((u32)(M(f32, v100, 0x8) * 255.0f)) * 0x1000000) | 0xffffff);
            njUnitMatrix(((u8 *)vC0));
            njTranslate(((u8 *)vC0), M(f32, v100, 0x30), M(f32, v100, 0x34), M(f32, v100, 0x38));
            njRotateX(((u8 *)vC0), (((s32)((((double)atan2f(M(f32, v100, 0x44), M(f32, v100, 0x40))) * 65536.0) / 6.283184)) + 0x4000));
            njRotateY(((u8 *)vC0), ((s32)((((double)atan2f(M(f32, v100, 0x3c), M(f32, v100, 0x44))) * 65536.0) / 6.283184)));
            njScale(((u8 *)vC0), M(f32, v100, 0x54), M(f32, v100, 0x54), 1.0f);
            njRotateXYZ(((u8 *)vC0), 0x4000, M(s32, v100, 0x48), M(s32, v100, 0x4c));
            v70 = ((u8 *)v10);
            njCalcPoint(((u8 *)vC0), ((u8 *)v80), v70);
            M(s32, v70, 0x14) = v108;
            v70 = (v70 + 24);
            njCalcPoint(((u8 *)vC0), ((u8 *)v90), v70);
            M(s32, v70, 0x14) = v108;
            v70 = (v70 + 24);
            njCalcPoint(((u8 *)vC0), ((u8 *)vA0), v70);
            M(s32, v70, 0x14) = v108;
            v70 = (v70 + 24);
            njCalcPoint(((u8 *)vC0), ((u8 *)vB0), v70);
            M(s32, v70, 0x14) = v108;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
        }
        v100 = (v100 + 100);
    }
    njDrawTexture3DExEnd();
}
