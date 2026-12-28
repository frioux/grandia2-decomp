#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_00101970[];
extern u8 D_001081A8[];
extern u8 D_001082F8[];
extern u8 D_00108360[];
extern u8 D_00108368[];

void func_019D0488(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20;
    v8 = M(s32, a0, 0x11c);
    switch (*(s32 *)(*(s32 *)D_00108368)) {
    case 128:
        vC = 0;
        v10 = 0;
        v14 = 5;
        while (v14 < 12) {
            if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v14]), 0x48) >= 64) {
                vC = (vC + 1);
                if (((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v14]), 0x1c0)) & 64)) {
                    v10 = 1;
                }
            }
            v14 = (v14 + 1);
        }
        if (*(s32 *)v8) {
            *(s32 *)v8 = 0;
            M(s32, v8, 0x4) = 6;
            M(s32, a0, 0x7c) = 3;
        } else if (v10 || ((M(s32, a0, 0x1c0)) & 64)) {
            M(s32, v8, 0x4) = 5;
            M(s32, a0, 0x7c) = 2;
        } else if (((M(s32, a0, 0x1c0)) & 1)) {
            M(s32, v8, 0x4) = 4;
            M(s32, a0, 0x7c) = 2;
        } else {
            switch (vC) {
            case 0:
                M(s32, v8, 0x4) = 3;
                M(s32, a0, 0x7c) = 3;
                break;
            case 1:
                M(s32, v8, 0x4) = 2;
                M(s32, a0, 0x7c) = 0;
                break;
            case 2:
                M(s32, v8, 0x4) = 1;
                M(s32, a0, 0x7c) = 2;
                break;
            case 3:
                M(s32, v8, 0x4) = 1;
                M(s32, a0, 0x7c) = 1;
                break;
            default:
                M(s32, v8, 0x4) = 0;
                M(s32, a0, 0x7c) = 0;
                break;
            }
        }
        v4 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        v18 = ((M(s32, a0, 0x120)) + 220);
        v1C = (s32)((u8 *)&((struct { u8 pad[8]; struct { u8 b[0x12c]; } e[1]; } *)v8)->e[M(s32, v8, 0x4)]);
        v14 = 0;
        while (v14 < 5) {
            *(*(Block60 **)&v18)++ = *(*(Block60 **)&v1C)++;
            v14 = (v14 + 1);
        }
        if (*(s32 *)(*(s32 *)D_00108360) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)D_00108360);
        } else {
            v1C = (v4 + 1);
            v18 = 0;
            v20 = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
            v14 = 0;
            while (v14 < 5) {
                v18 = (v18 + (*(s8 *)v1C));
                v14 = (v14 + 1);
                v1C = (v1C + 1);
            }
            v1C = (v1C - 5);
            v14 = 0;
            while (v14 < 5) {
                v20 = (v20 - (((f32)(*(s8 *)v1C)) / ((f32)v18)));
                if (((*(s8 *)v1C == 100) || (v20 <= 0.0f))) {
                    break;
                }
                v14 = (v14 + 1);
                v1C = (v1C + 1);
            }
            M(s32, a0, 0x74) = v14;
        }
        v1C = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v1C, 0x12) <= 0) || !((M(s16, v1C, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v1C, 0x14) <= 0) || !((M(s16, v1C, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v1C = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v1C, 0x2a);
        switch (((s8)((M(u8, v1C, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 1, M(s8, v1C, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, M(s8, v1C, 0x16));
            break;
        }
    }
}
