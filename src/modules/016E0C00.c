#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001080F8[];
extern u8 D_00108140[];
extern u8 D_001081B4[];
extern s32 func_016E0068(s32, s32);
extern s32 func_016E07D0(s32, s32);
extern s32 func_016E0868(s32, s32);
extern s32 func_016E1258(s32, s32, s32);
extern s32 func_016E1EF0();
extern s32 func_016E25A0();
extern s32 func_016E2680();
extern s32 func_016E2768();

void func_016E0C00(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        func_016E0068(a0, v4);
        vC = (v8 + 0x108);
        *(s32 *)vC = a0;
        M(s32, vC, 0x4) = v4;
        switch (M(s32, v4, 0x96f8)) {
        case 0:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, v8, func_016E25A0);
            break;
        case 1:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, v8, func_016E2680);
            break;
        case 2:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, v8, func_016E2768);
            (*(s32 (**)(s32, s32))D_001080F8)(*(s32 *)v8, 5);
            break;
        }
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_016E0868(a0, v4);
        if (!(!(M(s32, a0, 0xc) < 33) || (M(s32, v4, 0x96f8) != 2))) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, 1.0f);
        }
        if (!((*(s32 *)v4 || (M(s32, a0, 0xc) < 65)) || (M(s32, a0, 0x8) != 2))) {
            M(s32, a0, 0x24) = func_016E1EF0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, v4, 0x4) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        vC = (v4 + 52);
        v10 = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)v4)->e[M(s32, v4, 0x96f4)]);
        v14 = 0;
        M(s32, v4, 0x4)++;
        while ((u32)vC < v10) {
            switch (*(s32 *)vC) {
            case 0:
                v14 = (v14 + 1);
                break;
            case 1:
                if (M(s32, vC, 0x4) > 0) {
                    M(s32, vC, 0x4)--;
                } else {
                    *(s32 *)vC = 2;
                    (*(s32 (**)(s32, s32))D_00108140)(0x799, (vC + 12));
                    (*(s32 (**)(s32, s32))D_00108140)(0x79a, (vC + 12));
                }
                break;
            case 2:
                func_016E1258(M(s32, a0, 0x18), vC, 0);
                break;
            case 3:
                func_016E1258(M(s32, a0, 0x18), vC, 1);
                break;
            }
            vC = (vC + 0xc8c);
        }
        if (v14 == M(s32, v4, 0x96f4)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 96, 0, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 5:
        if (!((M(s32, v4, 0x96f8) != 2) || !(M(s32, a0, 0xc) < 33))) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, 1.0f);
        } else if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_016E07D0(a0, v4);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
