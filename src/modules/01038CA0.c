#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod103Move74Draw(s32 a0) {
    s32 v4;
    s32 v8;
    union {
        u32 w;
        u8 b[4];
        s8 sb[4];
        u16 h[2];
        s16 sh[2];
    } vC;
    f32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x118);
    if ((0.0f < M(f32, v4, 0x40)) && (0.0f < M(f32, v4, 0x44))) {
        v8 = BattleAlloc(96);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture(v4 + 8);
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        vC.w = 0xffffffff;
        vC.sb[3] = (s32) (M(f32, v4, 0x40) * 192.0f);
        M(s32, v8, 0x14) = (M(s32, (v8 + 24), 0x14) = vC.w);
        vC.sb[3] = (s32) ((M(f32, v4, 0x40) * (1.0f - njCos((s32) (M(f32, v4, 0x44) * 40.96f)))) * 192.0f);
        M(s32, (v8 + 48), 0x14) = (M(s32, (v8 + 72), 0x14) = vC.w);
        v10 = njSin(M(s32, v4, 0x38));
        v14 = njCos(M(s32, v4, 0x38));
        M(f32, v8, 0xc) = (M(f32, (v8 + 48), 0xc) = 0.2f);
        M(f32, v8, 0x10) = (M(f32, (v8 + 24), 0x10) = 0.0f);
        M(f32, (v8 + 24), 0xc) = (M(f32, (v8 + 72), 0xc) = 0.8f);
        M(f32, (v8 + 48), 0x10) = (M(f32, (v8 + 72), 0x10) = 1.0f);
        *((f32 *) v8) = M(f32, a0, 0x8c) + (v14 * 5e+01f);
        M(f32, v8, 0x8) = M(f32, a0, 0x94) - (v10 * 5e+01f);
        *((f32 *) (v8 + 24)) = M(f32, a0, 0x8c) - (v14 * 5e+01f);
        M(f32, (v8 + 24), 0x8) = M(f32, a0, 0x94) + (v10 * 5e+01f);
        *((f32 *) (v8 + 48)) = (*((f32 *) v8)) + (v10 * M(f32, v4, 0x44));
        M(f32, (v8 + 48), 0x8) = M(f32, v8, 0x8) + (v14 * M(f32, v4, 0x44));
        *((f32 *) (v8 + 72)) = (*((f32 *) (v8 + 24))) + (v10 * M(f32, v4, 0x44));
        M(f32, (v8 + 72), 0x8) = M(f32, (v8 + 24), 0x8) + (v14 * M(f32, v4, 0x44));
        *((f32 *) v8) = (*((f32 *) v8)) - (v10 * 1e+02f);
        M(f32, v8, 0x8) = M(f32, v8, 0x8) - (v14 * 1e+02f);
        *((f32 *) (v8 + 24)) = (*((f32 *) (v8 + 24))) - (v10 * 1e+02f);
        M(f32, (v8 + 24), 0x8) = M(f32, (v8 + 24), 0x8) - (v14 * 1e+02f);
        M(f32, v8, 0x4) = (M(f32, (v8 + 24), 0x4) = (M(f32, (v8 + 48), 0x4) = (M(f32, (v8 + 72), 0x4) = 0.05f)));
        njDrawTexture3DExSetData(v8, 4);
        njDrawTexture3DExEnd();
        if (0.0f < M(f32, v4, 0x48)) {
            v14 = njSin(M(s32, v4, 0x38));
            v10 = njCos(M(s32, v4, 0x38));
            njSetTextureNum(1);
            njDrawTexture3DExStart(1);
            M(f32, v8, 0xc) = (M(f32, (v8 + 48), 0xc) = (M(f32, v8, 0x10) = (M(f32, (v8 + 24), 0x10) = 0.0f)));
            M(f32, (v8 + 24), 0xc) = (M(f32, (v8 + 72), 0xc) = (M(f32, (v8 + 48), 0x10) = (M(f32, (v8 + 72), 0x10) = 1.0f)));
            *((f32 *) v8) = (*((f32 *) v8)) + (v14 * M(f32, v4, 0x44));
            M(f32, v8, 0x8) = M(f32, v8, 0x8) + (v10 * M(f32, v4, 0x44));
            *((f32 *) (v8 + 24)) = (*((f32 *) (v8 + 24))) + (v14 * M(f32, v4, 0x44));
            M(f32, (v8 + 24), 0x8) = M(f32, (v8 + 24), 0x8) + (v10 * M(f32, v4, 0x44));
            M(f32, v8, 0x4) = (M(f32, (v8 + 24), 0x4) = (M(f32, (v8 + 48), 0x4) = (M(f32, (v8 + 72), 0x4) = M(f32, v4, 0x48))));
            njDrawTexture3DExSetData(v8, 4);
            njDrawTexture3DExEnd();
        }
        BattleFree(v8);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}
