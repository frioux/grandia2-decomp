#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 __fixunssfsi_m19A(f32);

void BtlMod19AUnit4Attack1Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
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
    f32 v70;
    f32 v74;
    v4 = M(s32, a0, 0x118);
    if (0.0f < M(f32, v4, 0x3c)) {
        njSetTexture((v4 + 44));
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        v1C = v20 = v34 = v50 = 0.0f;
        v38 = v4C = v64 = v68 = 1.0f;
        v24 = v3C = v54 = v6C = (((__fixunssfsi_m19A((M(f32, v4, 0x3c) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff);
        v70 = M(f32, a0, 0x80);
        v74 = M(f32, a0, 0x88);
        v10 = (v70 + (njSin(M(s32, v4, 0x44)) * (M(f32, v4, 0x40) * 7e+02f)));
        v18 = (v74 + (njCos(M(s32, v4, 0x44)) * (M(f32, v4, 0x40) * 7e+02f)));
        v28 = (v70 + (njSin(((M(s32, v4, 0x44)) + 0xc000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v30 = (v74 + (njCos(((M(s32, v4, 0x44)) + 0xc000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v40 = (v70 + (njSin(((M(s32, v4, 0x44)) + 0x4000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v48 = (v74 + (njCos(((M(s32, v4, 0x44)) + 0x4000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v58 = (v70 + (njSin(((M(s32, v4, 0x44)) + 0x8000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v60 = (v74 + (njCos(((M(s32, v4, 0x44)) + 0x8000)) * (M(f32, v4, 0x40) * 7e+02f)));
        v14 = v2C = v44 = v5C = 0.05f;
        njDrawTexture3DExSetData(((u8 *)&v10), 4);
        njDrawTexture3DExEnd();
    }
}
