#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001081A8[];
extern u8 D_001082F8[];
extern u8 D_00108360[];
extern u8 D_00108368[];

void func_01860F10(s32 a0, s32 a1) {
    s32 pad8;
    f32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    switch (*(s32 *)(*(s32 *)D_00108368)) {
    case 128:
        if (*(s32 *)(*(s32 *)D_00108360) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)D_00108360);
        } else if (a1) {
            vC = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
            if (vC < 0.7f) {
                M(s32, a0, 0x74) = 0;
            } else if (vC < 0.95f) {
                M(s32, a0, 0x74) = 3;
            } else {
                M(s32, a0, 0x74) = 4;
            }
        } else {
            switch (M(s32, M(s32, a0, 0x11c), 0x110)) {
            case 0:
                M(s32, a0, 0x74) = 0;
                break;
            case 1:
                v10 = 0;
                if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < 0.2f)) {
                    if (((M(s32, a0, 0x208) < -1) || (M(s32, a0, 0x20c) < -1) || (M(s32, a0, 0x214) < -1) || (M(s32, a0, 0x210) < -1))) {
                        v10 = 1;
                    } else {
                        v18 = *(s32 *)D_001082F8;
                        v14 = 0;
                        while (v14 < 4) {
                            if (M(s32, v18, 0x48) >= 64) {
                                if (!(M(s32, v18, 0x208) < 2) || !(M(s32, v18, 0x20c) < 2) || !(M(s32, v18, 0x214) < 2) || !(M(s32, v18, 0x210) < 2)) {
                                    v10 = 1;
                                    break;
                                }
                            }
                            v14 = (v14 + 1);
                            v18 = (v18 + 0x254);
                        }
                    }
                }
                if (v10) {
                    M(s32, a0, 0x74) = 2;
                } else {
                    vC = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
                    if (vC < 0.6f) {
                        M(s32, a0, 0x74) = 0;
                    } else if (vC < 0.9f) {
                        M(s32, a0, 0x74) = 3;
                    } else {
                        M(s32, a0, 0x74) = 4;
                    }
                }
                break;
            case 2:
                vC = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
                if (vC < 0.6f) {
                    M(s32, a0, 0x74) = 1;
                } else if (vC < 0.9f) {
                    M(s32, a0, 0x74) = 4;
                } else {
                    M(s32, a0, 0x74) = 3;
                }
                break;
            case 3:
                vC = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
                if (vC < 0.6f) {
                    M(s32, a0, 0x74) = 3;
                } else if (vC < 0.9f) {
                    M(s32, a0, 0x74) = 4;
                } else if (vC < 0.95f) {
                    M(s32, a0, 0x74) = 1;
                } else {
                    M(s32, a0, 0x74) = 0;
                }
                M(s32, M(s32, a0, 0x11c), 0x110) = 0;
                break;
            }
            M(s32, M(s32, a0, 0x11c), 0x110)++;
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
