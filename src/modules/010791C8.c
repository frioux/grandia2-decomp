#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108140[];
extern u8 D_0107AE10[];

void func_010791C8(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    v10 = *(s32 *)D_0107AE10;
    if (a1 == 68) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 106) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 130) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 4:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4a, 0);
        break;
    case 17:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4b, 0);
        break;
    case 40:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4c, 0);
        break;
    case 90:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4d, 0);
        break;
    case 110:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4e, 0);
        break;
    case 115:
        (*(s32 (**)(s32, s32))D_00108140)(0xa4f, 0);
        break;
    }
}
