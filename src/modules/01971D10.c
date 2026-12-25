#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108100[];
extern u8 D_00108104[];
extern u8 D_0010810C[];
extern u8 D_00108248[];
extern u8 D_00108384[];

void func_01971D10(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x4)) {
    case 1:
        (*(s32 (**)(s32, s32, s32))D_00108248)(6, 89, 0);
        M(s32, v4, 0x4)++;
        break;
    case 2:
        if ((*(s32 (**)(s32, s32, s32))D_00108248)(0, 0, 0)) {
            vC = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108384), 0);
            *(s32 *)v4 = (*(s32 (**)(s32))D_00108104)(((u8 *)&vC));
            (*(s32 (**)(s32))D_00108100)(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0x4) = 0;
        }
        break;
    }
}
