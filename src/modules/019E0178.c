#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001081A8[];
extern u8 D_001082F8[];
extern u8 D_00108360[];
extern u8 D_00108368[];

void func_019E0178(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    switch (*(s32 *)(*(s32 *)D_00108368)) {
    case 128:
        if (((M(s32, a0, 0x1c0)) & 1)) {
            M(s32, a0, 0x7c) = 2;
        } else if ((((f32)(M(s32, a0, 0x134))) < (((f32)(M(s32, a0, 0x130))) * 0.25f))) {
            M(s32, a0, 0x7c) = 1;
        } else {
            vC = 0;
            v8 = 5;
            while (v8 < 12) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v8]), 0x48) >= 64) {
                    vC = (vC + 1);
                }
                v8 = (v8 + 1);
            }
            if (vC == 1) {
                M(s32, a0, 0x7c) = 2;
            } else if (vC == 2) {
                M(s32, a0, 0x7c) = 1;
            } else {
                M(s32, a0, 0x7c) = 0;
            }
        }
        v4 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        if (*(s32 *)(*(s32 *)D_00108360) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)D_00108360);
        } else {
            vC = (v4 + 1);
            v8 = 0;
            v14 = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
            v10 = 0;
            while (v10 < 5) {
                v8 = (v8 + (*(s8 *)vC));
                v10 = (v10 + 1);
                vC = (vC + 1);
            }
            vC = (vC - 5);
            v10 = 0;
            while (v10 < 5) {
                v14 = (v14 - (((f32)(*(s8 *)vC)) / ((f32)v8)));
                if (((*(s8 *)vC == 100) || (v14 <= 0.0f))) {
                    break;
                }
                v10 = (v10 + 1);
                vC = (vC + 1);
            }
            M(s32, a0, 0x74) = v10;
        }
        v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v10, 0x12) <= 0) || !((M(s16, v10, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v10, 0x14) <= 0) || !((M(s16, v10, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v10, 0x2a);
        switch (((s8)((M(u8, v10, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 1, M(s8, v10, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, M(s8, v10, 0x16));
            break;
        }
    }
}
