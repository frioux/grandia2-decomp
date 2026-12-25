#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108054[];
extern u8 D_001080EC[];
extern u8 D_001081F4[];
extern u8 D_00108228[];
extern u8 D_001082F8[];
extern s32 func_01873B58(s32);

s32 func_018737D0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = M(s32, v4, 0x120);
    vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v8)->e[M(s32, v4, 0x74)]);
    if (!(((M(s16, vC, 0x12) <= 0) || !((M(s16, vC, 0x12) > M(s32, v4, 0x13c)) || ((M(s32, v4, 0x1c0)) & 32))) && ((M(s16, vC, 0x14) <= 0) || !((M(s16, vC, 0x14) > M(s32, v4, 0x144)) || ((M(s32, v4, 0x1c0)) & 64))))) {
        v8 = 0;
    }
    if (!((M(s32, v4, 0x1c0)) & 8)) {
        switch (((s8)((M(u8, vC, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            if (M(s32, v4, 0x58) != *(s32 *)v4) {
                v8 = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            if (M(s32, v4, 0x58) < 4) {
                v8 = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            if (M(s32, v4, 0x58) >= 4) {
                v8 = 0;
            }
            break;
        }
    } else {
        v8 = 0;
    }
    if (!v8) {
        M(s32, v4, 0xc0) = 1;
        M(f32, v4, 0xc8) = (((f32)(M(s16, vC, 0x28))) * 0.0001f);
        func_01873B58(a0);
        return 0;
    }
    M(s32, v4, 0x13c) = ((M(s32, v4, 0x13c)) - (M(s16, vC, 0x12)));
    if (M(s32, v4, 0x13c) < 0) {
        M(s32, v4, 0x13c) = 0;
    } else if (M(s32, v4, 0x13c) > M(s32, v4, 0x138)) {
        M(s32, v4, 0x13c) = M(s32, v4, 0x138);
    }
    M(s32, v4, 0x144) = ((M(s32, v4, 0x144)) - (M(s16, vC, 0x14)));
    if (M(s32, v4, 0x144) < 0) {
        M(s32, v4, 0x144) = 0;
    } else if (M(s32, v4, 0x144) > M(s32, v4, 0x140)) {
        M(s32, v4, 0x144) = M(s32, v4, 0x140);
    }
    if (!(M(s8, vC, 0x1f))) {
        (*(s32 (**)(s32, s32, s32, f32))D_001080EC)(v4, 1, 32, 0.25f);
        (*(s32 (**)(s32))D_00108054)(a0);
        (*(s32 (**)(s32, s32, s32))D_001081F4)(vC, 18, 180);
        (*(s32 (**)(s32, s32, s32))D_00108228)(126, 224, 245);
    }
    return 1;
}
