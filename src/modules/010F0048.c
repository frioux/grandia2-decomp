#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_010F0128();
extern s32 func_010F0B48();

void func_010F0048(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_010F0128;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_010F0B48;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
