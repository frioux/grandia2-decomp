#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01200330();
extern s32 func_01201540();
extern s32 func_012024E0();
extern s32 func_01204540();

void func_01200220(s32 a0, s32 a1) {
    switch (a1) {
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_01200330;
            break;
        case 1:
            M(s32, a0, 0xe8) = func_012024E0;
            break;
        case 2:
            M(s32, a0, 0xe8) = func_01204540;
            break;
        default:
            M(s32, a0, 0xe8) = func_01201540;
            break;
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
