#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod102CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    f32 v24;
    f32 v28;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        v8 = M(s32, a1, 0xc);
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a1, 0xc), 0x58)]);
        v20 = ((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, vC, 0x80)), (M(f32, v8, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184));
        v24 = njSqrt((((M(f32, v8, 0x80) - M(f32, vC, 0x80)) * (M(f32, v8, 0x80) - M(f32, vC, 0x80))) + ((M(f32, v8, 0x88) - M(f32, vC, 0x88)) * (M(f32, v8, 0x88) - M(f32, vC, 0x88)))));
        v24 = __builtin_fabsf((v24 - 2e+02f));
        while (1.6e+03f < v24) {
            v24 = (v24 - 1.6e+03f);
        }
        if (8e+02f < v24) {
            v24 = (1.6e+03f - v24);
        }
        v24 = (v24 + 2e+02f);
        v28 = ((((v24 * v24) + 3.6e+05f) - 1.6e+05f) / (v24 * 2.0f));
        v10 = (M(f32, vC, 0x80) + (njSin((((s32)((((double)(acosf((v28 / 6e+02f)))) * 65536.0) / 6.283184)) + v20)) * 6e+02f));
        v14 = (M(f32, vC, 0x88) + (njCos((((s32)((((double)(acosf((v28 / 6e+02f)))) * 65536.0) / 6.283184)) + v20)) * 6e+02f));
        v18 = (M(f32, vC, 0x80) + (njSin((v20 - ((s32)((((double)(acosf((v28 / 6e+02f)))) * 65536.0) / 6.283184)))) * 6e+02f));
        v1C = (M(f32, vC, 0x88) + (njCos((v20 - ((s32)((((double)(acosf((v28 / 6e+02f)))) * 65536.0) / 6.283184)))) * 6e+02f));
        if ((njSqrt(((v10 * v10) + (v14 * v14))) < njSqrt(((v18 * v18) + (v1C * v1C))))) {
            M(f32, a0, 0x40) = v10;
            M(f32, a0, 0x48) = v14;
            M(s32, a0, 0x54) = 0x800;
        } else {
            M(f32, a0, 0x40) = v18;
            M(f32, a0, 0x48) = v1C;
            M(s32, a0, 0x54) = -0x800;
        }
        M(f32, a0, 0x44) = 2e+02f;
        M(s32, a1, 0x8)++;
    case 1:
        M(s32, a1, 0x4) = 0;
        M(Block12, a0, 104) = M(Block12, a0, 64);
    case 2:
        if (!((M(s32, a1, 0x8) == 1) || !(M(s32, a1, 0x4) < 49))) {
            v20 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a1, 0xc), 0x58)]);
            vC = ((s32)((((double)(atan2f((M(f32, a0, 0x40) - M(f32, v20, 0x80)), (M(f32, a0, 0x48) - M(f32, v20, 0x88))))) * 65536.0) / 6.283184));
            v28 = njSin(((M(s32, a1, 0x4)) * 0x155));
            M(f32, a0, 0x40) = (M(f32, a0, 0x68) + ((njSin(vC) * 6e+02f) * v28));
            M(f32, a0, 0x48) = (M(f32, a0, 0x70) + ((njCos(vC) * 6e+02f) * v28));
            M(f32, a0, 0x38) = (M(f32, a0, 0x38) + 2.0833333f);
            M(s32, a1, 0x4)++;
        }
        if (M(s32, a1, 0x8) < 3) {
            v20 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 52);
            switch (*(s32 *)v20) {
            case 0:
                vC = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
                M(f32, a0, 0x34) = *(f32 *)vC;
                M(f32, a0, 0x38) = M(f32, vC, 0x4);
                M(f32, a0, 0x3c) = M(f32, vC, 0x8);
                break;
            case 1:
                M(s32, a1, 0x8) = 2;
                M(f32, a0, 0x34) = M(f32, v20, 0x8);
                M(f32, a0, 0x38) = M(f32, v20, 0xc);
                M(f32, a0, 0x3c) = M(f32, v20, 0x10);
                break;
            case 2:
                M(s32, a1, 0x8) = 2;
                M(f32, a0, 0x34) = M(f32, v20, 0x8);
                M(f32, a0, 0x3c) = M(f32, v20, 0x10);
                break;
            case 3:
                M(s32, a1, 0x8) = 3;
                break;
            }
        }
        break;
    }
}
