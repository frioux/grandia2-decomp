#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_00101970[];
extern u8 D_001081A8[];
extern u8 D_001082F8[];
extern u8 D_00108360[];
extern u8 D_00108368[];

void func_01900C18(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    vC = M(s32, a0, 0x11c);
    switch (*(s32 *)(*(s32 *)D_00108368)) {
    case 128:
        if (M(s32, a0, 0x214) < -2) {
            M(s32, vC, 0xc) = 3;
            M(s32, a0, 0x7c) = 2;
        } else if (((((M(s32, ((*(s32 *)D_001082F8) + 0x950), 0x1c0)) & 1) || ((M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x1c0)) & 1)) || ((M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0x1c0)) & 1))) {
            M(s32, vC, 0xc) = 2;
            M(s32, a0, 0x7c) = 2;
        } else if (((M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x48) < 64) || (M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0x48) < 64))) {
            M(s32, vC, 0xc) = 0;
            M(s32, a0, 0x7c) = 3;
        } else if (((((M(s32, ((*(s32 *)D_001082F8) + 0x950), 0x1c0)) & 96) || ((M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x1c0)) & 96)) || ((M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0x1c0)) & 96))) {
            M(s32, vC, 0xc) = 1;
            M(s32, a0, 0x7c) = 2;
        } else if (a1) {
            M(s32, vC, 0xc) = 0;
            M(s32, a0, 0x7c) = 1;
        } else {
            M(s32, vC, 0xc) = 0;
            M(s32, a0, 0x7c) = 0;
        }
        v8 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        v14 = ((M(s32, a0, 0x120)) + 220);
        v18 = (s32)((u8 *)&((struct { u8 pad[16]; struct { u8 b[0x12c]; } e[1]; } *)vC)->e[M(s32, vC, 0xc)]);
        v10 = 0;
        while (v10 < 5) {
            *(*(Block60 **)&v14)++ = *(*(Block60 **)&v18)++;
            v10 = (v10 + 1);
        }
        if (*(s32 *)(*(s32 *)D_00108360) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)D_00108360);
        } else {
            v18 = (v8 + 1);
            v14 = 0;
            v1C = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
            v10 = 0;
            while (v10 < 5) {
                v14 = (v14 + (*(s8 *)v18));
                v10 = (v10 + 1);
                v18 = (v18 + 1);
            }
            v18 = (v18 - 5);
            v10 = 0;
            while (v10 < 5) {
                v1C = (v1C - (((f32)(*(s8 *)v18)) / ((f32)v14)));
                if (((*(s8 *)v18 == 100) || (v1C <= 0.0f))) {
                    break;
                }
                v10 = (v10 + 1);
                v18 = (v18 + 1);
            }
            M(s32, a0, 0x74) = v10;
        }
        v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v18, 0x12) <= 0) || !((M(s16, v18, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v18, 0x14) <= 0) || !((M(s16, v18, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v18, 0x2a);
        switch (((s8)((M(u8, v18, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 1, M(s8, v18, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, M(s8, v18, 0x16));
            break;
        }
    }
}
