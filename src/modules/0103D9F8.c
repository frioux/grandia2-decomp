#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001015C0[];
extern u8 D_001080B8[];
extern u8 D_001080BC[];
extern u8 D_00108140[];
extern u8 D_00108318[];
extern u8 D_01046044[];

void func_0103D9F8(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    v10 = *(s32 *)D_01046044;
    if (a1 == 3) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 25) {
        (*(s32 (**)(s32, s32))D_001015C0)(*(s32 *)(*(s32 *)D_00108318), 1);
    } else if (a1 == 85) {
        (*(s32 (**)(s32, s32, s32))D_001080B8)(4, 16, 1);
        (*(s32 (**)(s32))D_001080BC)(1);
    } else if (a1 == 97) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 144) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 251) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 2:
        (*(s32 (**)(s32, s32))D_00108140)(0x91c, 0);
        break;
    case 41:
        (*(s32 (**)(s32, s32))D_00108140)(0x91d, 0);
        break;
    case 76:
        (*(s32 (**)(s32, s32))D_00108140)(0x91e, 0);
        break;
    case 116:
        (*(s32 (**)(s32, s32))D_00108140)(0x91f, 0);
        break;
    case 151:
        (*(s32 (**)(s32, s32))D_00108140)(0x920, 0);
        break;
    case 191:
        (*(s32 (**)(s32, s32))D_00108140)(0x921, 0);
        break;
    case 226:
        (*(s32 (**)(s32, s32))D_00108140)(0x922, 0);
        break;
    case 0x10a:
        (*(s32 (**)(s32, s32))D_00108140)(0x923, 0);
        break;
    }
}
