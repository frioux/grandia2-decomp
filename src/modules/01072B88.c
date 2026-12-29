#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_0107AB68(f32);

void BtlMod107Move91Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    f32 v40;
    f32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    s32 v54;
    f32 v58;
    f32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    s32 v6C;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 28);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 8));
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    v10 = v28 = v40 = v58 = 0.0f;
    v2C = v5C = 0.0f;
    v18 = v30 = 0.0f;
    v1C = v20 = v34 = v50 = 0.0f;
    v38 = v4C = v64 = v68 = 1.0f;
    v6C = 0;
    v54 = 0;
    v3C = 0;
    v24 = 0;
    vC = 3;
    for (; vC > 0; vC = (vC - 1), v8 = (v8 + 28)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        njPushMatrixEx();
        njTranslate(0, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14));
        njRotateY(0, ((M(s32, a0, 0xa8)) - 0x800));
        njRotateZ(0, 0x1200);
        njTranslate(0, 0.0f, 0.0f, M(f32, v8, 0x18));
        v24 = 0xffffff;
        v24 = (v24 | ((func_0107AB68(((*(f32 *)v8 * (((((f32)vC) / 3.0f) * 0.7f) + 0.3f)) * 4.27819e+09f))) & (-0x1000000)));
        v3C = v54 = v6C = v24;
        v48 = v60 = ((M(f32, v8, 0x4) * 3e+02f) * (((((f32)vC) / 3.0f) * 0.5f) + 0.5f));
        v14 = v44 = ((M(f32, v8, 0x4) * 5e+02f) * (((((f32)vC) / 3.0f) * 0.6f) + 0.4f));
        njDrawTexture3DExSetData(((u8 *)&v10), 4);
        njPopMatrixEx();
    }
    njDrawTexture3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
