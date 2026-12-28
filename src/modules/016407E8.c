#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlCameraShotPtr[];
extern f32 func_01641AC0(s32, s32);
extern f32 func_01641F40(s32, s32);

void func_016407E8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    s16 v10;
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    s16 v1A;
    s16 v1C;
    s16 v1E;
    s16 v20;
    s16 v22;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    f32 v40[1];
    s32 v44;
    s32 v48;
    s32 v4C;
    f32 v50[4];
    s32 pad60;
    s32 pad64;
    s32 pad68;
    s32 pad6C;
    f32 v70[4];
    s32 v80;
    s32 v84;
    f32 v88;
    s32 pad8C;
    f32 v90[4];
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 24);
    njFogDisable();
    v1A = 0;
    v18 = 0;
    v1E = 255;
    v1C = 255;
    v20 = 0;
    v22 = 0;
    v48 = (v4 + 16);
    v4C = ((u8 *)&v10);
    v44 = 0;
    v50[0] = v50[1] = v50[2] = v50[3] = func_01641F40(v8, M(s32, a0, 0xc));
    njSetConstantMaterial(((u8 *)v50));
    v10 = v12 = M(f32, v8, 0x38);
    v14 = v16 = (v10 >> 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v70[0] = (M(f32, M(s32, v4, 0x78), 0x80) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
    v70[1] = ((M(f32, M(s32, v4, 0x78), 0x84) + 1e+02f) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
    v70[2] = (M(f32, M(s32, v4, 0x78), 0x88) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
    njUnitVector(((u8 *)v70));
    v30[3] = v40[0] = 1.0f;
    v30[0] = (M(f32, M(s32, v4, 0x78), 0x80) - ((v70[0] * M(f32, v8, 0x38)) * 0.5f));
    v30[1] = ((M(f32, M(s32, v4, 0x78), 0x84) + 1e+02f) - ((v70[1] * M(f32, v8, 0x38)) * 0.5f));
    v30[2] = (M(f32, M(s32, v4, 0x78), 0x88) - ((v70[2] * M(f32, v8, 0x38)) * 0.5f));
    njDrawSprite3D(((u8 *)v30), 0, 50);
    v50[0] = v50[1] = v50[2] = v50[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v50));
    v10 = v12 = *(f32 *)v8;
    v14 = v16 = (v10 >> 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v84 = (v4 + 0xc80);
    v80 = (v4 + 128);
    while ((u32)v80 < v84) {
        if (!((M(s32, v8, 0x20) > *(s32 *)v80) || !(*(s32 *)v80 < M(s32, v8, 0x2c)))) {
            v30[3] = v40[0] = func_01641AC0(v80, v8);
            *(Block12 *)((u8 *)v30) = M(Block12, v80, 12);
            v88 = njSin(M(s32, v80, 0x4));
            v30[0] = (v30[0] + (M(f32, v80, 0x24) * v88));
            v30[1] = (v30[1] + (M(f32, v80, 0x28) * v88));
            v30[2] = (v30[2] + (M(f32, v80, 0x2c) * v88));
            njDrawSprite3D(((u8 *)v30), 0, 50);
        }
        v80 = (v80 + 48);
    }
    v90[0] = v90[1] = v90[2] = v90[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v90));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
    njFogEnable();
}
