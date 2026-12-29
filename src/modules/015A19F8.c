#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_015A19F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 pad20;
    s32 v24;
    s32 v28;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 48);
    if (0.0f < M(f32, v8, 0x94)) {
        v10 = njSin(M(s32, v8, 0x8c));
        v14 = njCos(M(s32, v8, 0x8c));
        v18 = (M(f32, v8, 0x98) * 2e+02f);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        v24 = (((s32)(M(f32, v8, 0x94) * 255.0f)) * 0x1010101);
        v28 = 0;
        vC = (v8 + 20);
        *(f32 *)vC = (M(f32, v4, 0x24) + (((-v18) * v14) - ((-v18) * v10)));
        M(f32, vC, 0x8) = (M(f32, v4, 0x28) + (((-v18) * v10) + ((-v18) * v14)));
        M(s32, vC, 0x14) = v24;
        M(s32, vC, 0x18) = v28;
        vC = (vC + 28);
        *(f32 *)vC = (M(f32, v4, 0x24) + (((-v18) * v14) - (v18 * v10)));
        M(f32, vC, 0x8) = (M(f32, v4, 0x28) + (((-v18) * v10) + (v18 * v14)));
        M(s32, vC, 0x14) = v24;
        M(s32, vC, 0x18) = v28;
        vC = (vC + 28);
        *(f32 *)vC = (M(f32, v4, 0x24) + ((v18 * v14) - ((-v18) * v10)));
        M(f32, vC, 0x8) = (M(f32, v4, 0x28) + ((v18 * v10) + ((-v18) * v14)));
        M(s32, vC, 0x14) = v24;
        M(s32, vC, 0x18) = v28;
        vC = (vC + 28);
        *(f32 *)vC = (M(f32, v4, 0x24) + ((v18 * v14) - (v18 * v10)));
        M(f32, vC, 0x8) = (M(f32, v4, 0x28) + ((v18 * v10) + (v18 * v14)));
        M(s32, vC, 0x14) = v24;
        M(s32, vC, 0x18) = v28;
        njSetTexture((v8 + 12));
        njSetTextureNum(0);
        njDrawTexture3DH((v8 + 20), 4, 1);
    }
}
