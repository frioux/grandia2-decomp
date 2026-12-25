#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01160128();
extern s32 func_01161160();

void func_01160048(s32 a0, s32 a1) {
    switch (a1) {
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 1:
            M(s32, a0, 0xe8) = func_01160128;
            break;
        case 2:
            M(s32, a0, 0xe8) = func_01161160;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
            break;
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
