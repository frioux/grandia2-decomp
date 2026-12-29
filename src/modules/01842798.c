#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];

void func_01842798(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    s32 v1C;
    s32 v20;
    v8 = M(s32, a0, 0x118);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0xfc)]);
    v10 = (s32)((u8 *)&((struct { u8 pad[0xd74]; struct { u8 b[96]; } e[1]; } *)v8)->e[a1]);
    *(s32 *)v10 = 1;
    M(s32, v10, 0x4) = 0;
    M(s32, v10, 0x48) = 0;
    M(s32, v10, 0x54) = *(s32 *)v8;
    M(s32, v10, 0x58) = 0;
    if (!a1) {
        M(s32, v10, 0x5c) = *(s32 *)a0;
        M(s32, v10, 0x3c) = M(s32, v10, 0x40) = M(s32, v10, 0x44) = M(s32, a0, 0xa8);
        v14 = UnitPartPosition(M(s32, v8, 0xfc), 1);
        M(f32, v10, 0x18) = *(f32 *)v14;
        M(f32, v10, 0x1c) = (M(f32, v14, 0x4) + (M(f32, vC, 0x70) + 3.6e+02f));
        M(f32, v10, 0x20) = M(f32, v14, 0x8);
        M(f32, v10, 0x30) = M(f32, v10, 0x18);
        M(f32, v10, 0x34) = (M(f32, v10, 0x1c) + 4e+02f);
        M(f32, v10, 0x38) = M(f32, v10, 0x20);
        v14 = UnitPartPosition(*(s32 *)a0, 1);
        M(f32, v10, 0x8) = M(f32, v10, 0x24) = (*(f32 *)v14 + (njSin(M(s32, v10, 0x3c)) * 3e+01f));
        M(f32, v10, 0xc) = M(f32, v10, 0x28) = M(f32, v14, 0x4);
        M(f32, v10, 0x10) = M(f32, v10, 0x2c) = (M(f32, v14, 0x8) + (njCos(M(s32, v10, 0x3c)) * 3e+01f));
        v18 = njDistanceP2P((v10 + 24), (v10 + 36));
        M(s32, v10, 0x14) = ((s32)(v18 / (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 2.0f)));
        M(s32, v10, 0x4c) = 0;
        M(s32, v10, 0x50) = 0x4000;
    } else {
        v14 = ((*(s32 *)btlUnitsPtr) + 0x950);
        v20 = a1;
        v1C = 4;
        while (v1C < 12) {
            if (!(((v1C == *(s32 *)a0) || (M(s32, v14, 0x48) < 64)) || (*(s32 *)(M(s32, v14, 0x120)) != *(s32 *)(M(s32, a0, 0x120))))) {
                v20 = (v20 - 1);
                if (v20 <= 0) break;
            }
            v1C = (v1C + 1);
            v14 = (v14 + 0x254);
        }
        M(s32, v10, 0x5c) = *(s32 *)v14;
        M(s32, v10, 0x3c) = M(s32, v14, 0xa8);
        M(s32, v10, 0x4c) = M(s32, v10, 0x50) = 0;
        v20 = UnitPartPosition(M(s32, v8, 0xfc), 1);
        M(s32, v10, 0x44) = (a1 * 0x5555);
        M(f32, v10, 0x18) = (*(f32 *)v20 - ((M(f32, vC, 0x70) + 3.6e+02f) * njSin(M(s32, v10, 0x44))));
        M(f32, v10, 0x1c) = M(f32, v20, 0x4);
        M(f32, v10, 0x20) = (M(f32, v20, 0x8) - ((M(f32, vC, 0x70) + 3.6e+02f) * njCos(M(s32, v10, 0x44))));
        v20 = UnitPartPosition(*(s32 *)v14, 1);
        M(f32, v10, 0x8) = M(f32, v10, 0x24) = (*(f32 *)v20 + (njSin(M(s32, v10, 0x3c)) * 3e+01f));
        M(f32, v10, 0xc) = M(f32, v10, 0x28) = M(f32, v20, 0x4);
        M(f32, v10, 0x10) = M(f32, v10, 0x2c) = (M(f32, v20, 0x8) + (njCos(M(s32, v10, 0x3c)) * 3e+01f));
        v20 = ((s32)((((double)atan2f((M(f32, v10, 0x18) - M(f32, v10, 0x8)), (M(f32, v10, 0x20) - M(f32, v10, 0x10)))) * 65536.0) / 6.283184));
        if (0x7fff >= (((M(s32, v10, 0x44)) - v20) & 0xffff)) {
            v20 = (v20 - 0x4000);
        } else {
            v20 = (v20 + 0x4000);
        }
        M(f32, v10, 0x30) = (M(f32, v10, 0x18) + (njSin(v20) * 4e+02f));
        M(f32, v10, 0x34) = M(f32, v10, 0x1c);
        M(f32, v10, 0x38) = (M(f32, v10, 0x20) + (njCos(v20) * 4e+02f));
        M(s32, v10, 0x40) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, v10, 0x8)), (M(f32, vC, 0x88) - M(f32, v10, 0x10)))) * 65536.0) / 6.283184));
        if (0x8000 < M(s32, v10, 0x40)) {
            M(s32, v10, 0x40) = ((M(s32, v10, 0x40)) + (-0x10000));
        }
        if (0x8000 < M(s32, v10, 0x44)) {
            M(s32, v10, 0x44) = ((M(s32, v10, 0x44)) + (-0x10000));
        }
        v18 = njDistanceP2P((v10 + 24), (v10 + 36));
        M(s32, v10, 0x14) = ((s32)((v18 / (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 2.0f)) + 1e+01f));
    }
    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v10, 0x5c)]), 0xc) = 0;
}
