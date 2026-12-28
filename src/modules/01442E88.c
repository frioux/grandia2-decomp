#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 D_01445480[];
extern s32 func_01440888(s32, s32);
extern s32 func_01440B00(s32, s32);
extern s32 func_01440C58(s32, s32);
extern s32 func_01441090(s32, s32);
extern s32 func_01441330(s32);

void func_01442E88(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    f32 v30[4];
    f32 v40;
    s32 v44;
    s32 v48;
    s32 v4C;
    s32 v50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    s32 v70;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    if (0.0f < M(f32, v4, 0x30c)) {
        v28 = (v4 + 208);
        v2C = D_01445480;
        v24 = 0;
        v10[3] = v20 = M(f32, v4, 0x30c);
        *(Block12 *)((u8 *)v10) = M(Block12, v4, 0x300);
        njDrawSprite3D(((u8 *)v10), (((M(s32, a0, 0xc)) >> 1) & 15), 50);
        njDrawSprite3D(((u8 *)v10), ((((M(s32, a0, 0xc)) >> 1) + 8) & 15), 50);
    }
    if (0.0f < M(f32, v4, 0x33c)) {
        func_01441330(v4);
    }
    if (0.0f < M(f32, v4, 0x320)) {
        v48 = (v4 + 208);
        v4C = D_01445480;
        v44 = 0;
        v30[3] = v40 = ((M(f32, v4, 0x338) + 1.5f) * M(f32, v4, 0x320));
        if (M(s32, a0, 0x8) < 17) {
            *(Block12 *)((u8 *)v30) = M(Block12, v4, 0x300);
        } else {
            v50 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x330)]);
            *(Block12 *)((u8 *)v30) = M(Block12, v50, 128);
            v30[1] = (v30[1] + M(f32, M(s32, M(s32, v50, 0x20), 0x2c), 0xc));
        }
        v60[1] = v60[2] = v60[3] = 1.0f;
        v60[0] = (((M(f32, v4, 0x338) + 1.0f) * 0.5f) * M(f32, v4, 0x320));
        njSetConstantMaterial(((u8 *)v60));
        njDrawSprite3D(((u8 *)v30), 16, 50);
        v60[0] = v60[1] = v60[2] = v60[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v60));
    }
    v70 = (v4 + 0x350);
    v50 = 0;
    while (v50 < 128) {
        switch (((*(s32 *)v70) & 255)) {
        case 1:
            func_01440888(v70, v4);
            break;
        case 2:
            func_01440B00(v70, v4);
            break;
        case 3:
            func_01440C58(v70, v4);
            break;
        case 4:
            func_01441090(v70, v4);
            break;
        }
        v50 = (v50 + 1);
        v70 = (v70 + 32);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
