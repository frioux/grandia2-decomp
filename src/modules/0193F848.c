#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFlareTexListPtr[];
extern s32 __fixunssfsi_m193(f32);

void BtlMod193Unit4Attack2Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
    f32 v40;
    s32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    s32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    f32 v6C;
    f32 v70;
    s32 v74;
    f32 v78;
    f32 v7C;
    f32 v80;
    f32 v84;
    f32 v88;
    s32 v8C;
    f32 v90;
    s32 v94;
    s32 v98;
    v4 = M(s32, a0, 0x118);
    if (!((M(s32, v4, 0x30) <= 0) || !(0.0f < M(f32, v4, 0x2c)))) {
        if (M(f32, v4, 0x2c) < 1.0f) {
            njControl3D(0x920);
            njSetConstantAttr(0xffffffff, 0x800);
            v10[0] = (M(f32, v4, 0x2c) - 1.0f);
            v10[1] = v10[2] = v10[3] = 0.0f;
            njSetConstantMaterial(((u8 *)v10));
            M(f32, a0, 0x10) = (1.0f - M(f32, v4, 0x2c));
        }
        njSetTexture(M(s32, a0, 0x24));
        v8 = 0;
        while (v8 < M(s32, v4, 0x30)) {
            M(f32, M(s32, a0, 0x20), 0x8) = M(f32, a0, 0x80);
            M(f32, M(s32, a0, 0x20), 0xc) = M(f32, a0, 0x84);
            M(f32, M(s32, a0, 0x20), 0x10) = M(f32, a0, 0x88);
            M(s32, M(s32, a0, 0x20), 0x18) = ((M(s32, a0, 0xa8)) + ((0x10000 / ((M(s32, v4, 0x30)) + 1)) * (v8 + 1)));
            if (!(EnvLightPickNearest((a0 + 128), a0))) {
                njCnkEasyDrawMotion(M(s32, a0, 0x20), M(s32, a0, 0x28), M(f32, a0, 0x38));
            } else {
                njCnkEasyMultiDrawMotion(M(s32, a0, 0x20), M(s32, a0, 0x28), M(f32, a0, 0x38));
            }
            v8 = (v8 + 1);
        }
        v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v20));
        njControl3D(0x100);
        DrawViewSet(0);
        M(f32, a0, 0x10) = (1.0f - M(f32, a0, 0xc));
        njSetTexture(*(s32 *)btlFlareTexListPtr);
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        v30[3] = v40 = v54 = v70 = 0.0f;
        v58 = v6C = v84 = v88 = 1.0f;
        v44 = ((__fixunssfsi_m193((M(f32, v4, 0x2c) * 3.2212255e+09f))) & (-0x1000000));
        v5C = v74 = v8C = v44;
        v30[1] = v4C = v64 = v7C = 0.02f;
        v98 = UnitPartPosition(*(s32 *)a0, 1);
        v90 = njSqrt((((*(f32 *)v98 - M(f32, a0, 0x80)) * (*(f32 *)v98 - M(f32, a0, 0x80))) + ((M(f32, v98, 0x8) - M(f32, a0, 0x88)) * (M(f32, v98, 0x8) - M(f32, a0, 0x88)))));
        if (v90 < 0.1f) {
            v94 = 0;
        } else {
            v94 = ((s32)((((double)(atan2f((*(f32 *)v98 - M(f32, a0, 0x80)), (M(f32, v98, 0x8) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
        }
        v8 = 0;
        while ((((M(s32, v4, 0x30)) + 1) > v8)) {
            v30[0] = v48 = ((M(f32, a0, 0x80) + (njSin((((0x10000 / ((M(s32, v4, 0x30)) + 1)) * v8) + v94)) * v90)) - M(f32, a0, 0x70));
            v60 = v78 = ((M(f32, a0, 0x80) + (njSin((((0x10000 / ((M(s32, v4, 0x30)) + 1)) * v8) + v94)) * v90)) + M(f32, a0, 0x70));
            v30[2] = v68 = ((M(f32, a0, 0x88) + (njCos((((0x10000 / ((M(s32, v4, 0x30)) + 1)) * v8) + v94)) * v90)) - M(f32, a0, 0x70));
            v50 = v80 = ((M(f32, a0, 0x88) + (njCos((((0x10000 / ((M(s32, v4, 0x30)) + 1)) * v8) + v94)) * v90)) + M(f32, a0, 0x70));
            njDrawTexture3DExSetData(((u8 *)v30), 4);
            v8 = (v8 + 1);
        }
        njDrawTexture3DExEnd();
    }
}
