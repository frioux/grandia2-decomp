#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00102240[];
extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01640470(s32, s32);
extern s32 func_01640778(s32);
extern s32 func_016407E8();
extern s32 func_01640CF8();
extern s32 func_01640F48(s32, s32);
extern s32 func_016411D8(s32);

void func_01640078(s32 a0) {
    s32 pad4;
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, v8, 0xc80) = -1;
        M(s32, a0, 0xc) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01640470(a0, v8);
        if (!(*(s32 *)v8 || (M(s32, v8, 0xc80) != -1))) {
            M(s32, v8, 0xc80) = (*(s32 (**)(s32, s32))D_00108140)(0x654, 0);
        }
        if (M(s32, a0, 0xc) == 64) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 120, (((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)D_001082F8)), func_01640CF8);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            func_016411D8(v8);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = func_016407E8;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        M(s32, v8, 0xc80) = (*(s32 (**)(s32, s32))D_00108140)(0x655, 0);
    case 4:
        func_01640F48(v8, a0);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0x4c)) {
            (*(s32 (**)(s32, s32))D_0010806C)(M(s32, a0, 0x18), 0);
            (*(s32 (**)(s32, s32))D_00108140)(0x656, 0);
            if (M(s32, v8, 0xc80) != -1) {
                (*(s32 (**)(s32))D_00102240)(M(s32, v8, 0xc80));
            }
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0x7c)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        vC = ((M(s32, v8, 0x78)) + 16);
        *(f32 *)vC = M(f32, vC, 0x4) = M(f32, vC, 0x8) = M(f32, vC, 0xc) = 0.0f;
        func_01640778(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
        break;
    }
}
