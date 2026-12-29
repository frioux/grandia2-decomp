#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void FxMod144Spawn(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 pad3C;
    s32 v40;
    v14 = M(s32, a3, 0x14);
    v18 = (v14 + 0x350);
    v10 = 0;
    while (v10 < 128) {
        if (!(*(s32 *)v18)) break;
        v10 = (v10 + 1);
        v18 = (v18 + 32);
    }
    if (v10 >= 128) return;
    *(s32 *)v18 = a0;
    M(s32, v18, 0x4) = 0;
    switch (a0) {
    case 1:
        M(f32, v18, 0x8) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 384.0f);
        M(f32, v18, 0xc) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 384.0f);
        M(f32, v18, 0x10) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 384.0f);
        M(f32, v18, 0x14) = ((-(M(f32, v18, 0x8))) * 0.03125f);
        M(f32, v18, 0x18) = ((-(M(f32, v18, 0xc))) * 0.03125f);
        M(f32, v18, 0x1c) = ((-(M(f32, v18, 0x10))) * 0.03125f);
        break;
    case 2:
        v20 = (njSin(a2) * 6.0f);
        v24 = 5.0f;
        v28 = (njCos(a2) * 6.0f);
        njPushMatrixEx();
        njUnitMatrix(0);
        njRotateY(0, ((s32)((((double)(atan2f(M(f32, v14, 0x310), M(f32, v14, 0x318)))) * 65536.0) / 6.283184)));
        njRotateX(0, ((s32)((((double)(acosf((M(f32, v14, 0x314) / njSqrt((((M(f32, v14, 0x310) * M(f32, v14, 0x310)) + (M(f32, v14, 0x314) * M(f32, v14, 0x314))) + (M(f32, v14, 0x318) * M(f32, v14, 0x318)))))))) * 65536.0) / 6.283184)));
        njCalcPoint(0, ((u8 *)&v20), ((u8 *)&v30));
        njPopMatrixEx();
        M(f32, v18, 0x14) = v30;
        M(f32, v18, 0x18) = v34;
        M(f32, v18, 0x1c) = v38;
        M(f32, v18, 0x8) = M(f32, v14, 0x300);
        M(f32, v18, 0xc) = M(f32, v14, 0x304);
        M(f32, v18, 0x10) = M(f32, v14, 0x308);
        break;
    case 3:
        *(s32 *)v18 = ((*(s32 *)v18) | ((v10 & 7) << 8));
        v40 = ((*(s32 *)btlUnitsPtr) + ((M(s32, v14, 0x330)) * 0x254));
        M(f32, v18, 0x8) = (M(f32, v40, 0x80) + ((M(f32, v40, 0x70) - ((((f32)(syRand())) / 32768.0f) * 32.0f)) * njSin(a2)));
        M(f32, v18, 0xc) = (M(f32, UnitPartPosition(M(s32, v14, 0x330), 1), 0x4) - 8e+01f);
        if (M(f32, v18, 0xc) < 0.0f) {
            M(s32, v18, 0xc) = 0;
        }
        M(f32, v18, 0xc) = (M(f32, v18, 0xc) + (((((f32)(syRand())) / 32768.0f) * 64.0f) + 32.0f));
        M(f32, v18, 0x10) = (M(f32, v40, 0x88) + ((M(f32, v40, 0x70) - ((((f32)(syRand())) / 32768.0f) * 32.0f)) * njCos(a2)));
        M(s32, v18, 0x18) = 0;
        break;
    case 4:
        M(f32, v18, 0x8) = *(f32 *)a1;
        M(f32, v18, 0xc) = M(f32, a1, 0x4);
        M(f32, v18, 0x10) = M(f32, a1, 0x8);
        M(s32, v18, 0x14) = 0;
        M(f32, v18, 0x18) = 256.0f;
        M(s32, v18, 0x1c) = 0;
        break;
    }
}
