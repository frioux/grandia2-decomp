#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001081B4[];
extern s32 func_01760058(s32, s32);
extern s32 func_01760D20(s32, s32);
extern s32 func_01760FB0(s32);
extern s32 func_01761450(s32, s32);
extern s32 func_017619A0();
extern s32 func_01761C88();
extern s32 func_01761D58();
extern s32 func_01761EA0();

void func_01761038(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        func_01760058(a0, v4);
        vC = (v8 + 0x108);
        *(s32 *)vC = a0;
        M(s32, vC, 0x4) = v4;
        switch (M(s32, v4, 0x428)) {
        case 0:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 128, v8, func_01761C88);
            break;
        case 1:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 128, v8, func_01761D58);
            break;
        case 2:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 128, v8, func_01761EA0);
            break;
        }
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        M(s32, v4, 0x3e8) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_01760D20(a0, v4);
        if (((M(s32, a0, 0xc) < 33) && (M(s32, v4, 0x428) == 2))) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, 1.0f);
        }
        if (!(M(s32, v4, 0x3e8)) && (M(s32, a0, 0xc) >= 65) && (M(s32, a0, 0x8) == 2)) {
            M(s32, a0, 0x24) = func_017619A0;
            M(s32, v4, 0x3ec) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        func_01761450(a0, v4);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 4:
        if (((M(s32, v4, 0x428) == 2) && (M(s32, a0, 0xc) < 33))) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, 1.0f);
        } else if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_01760FB0(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
