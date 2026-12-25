#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01890228();
extern s32 func_018903B0();
extern s32 func_01890800();
extern s32 func_01890960(s32);
extern s32 func_01890DF8();
extern s32 func_01891D40(s32);

void func_018900C0(s32 a0, s32 a1) {
    if (((a1 >= 64) && (a1 < 128))) {
        if (a1 != 126) {
            func_01891D40(a0);
            if (((M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
                func_01890960(a0);
            }
        }
        M(s32, a0, 0xe8) = func_01890228;
    } else {
        switch (a1) {
        case 2:
            func_01891D40(a0);
            M(s32, a0, 0xe8) = func_01890DF8;
            break;
        case 128:
            M(s32, a0, 0xe8) = func_018903B0;
            break;
        case 164:
            M(s32, a0, 0xe8) = func_01890800;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
        }
    }
}
