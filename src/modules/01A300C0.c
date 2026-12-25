#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01A30240();
extern s32 func_01A303C8();
extern s32 func_01A30818();
extern s32 func_01A30978(s32);
extern s32 func_01A30FC0();
extern s32 func_01A31EE0(s32);

void func_01A300C0(s32 a0, s32 a1) {
    s32 v8;
    if (((a1 >= 64) && (a1 < 128))) {
        if (a1 != 126) {
            func_01A31EE0(a0);
            if (((M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
                func_01A30978(a0);
            }
        }
        M(s32, a0, 0xe8) = func_01A30240;
        v8 = M(s32, a0, 0x11c);
        M(s32, v8, 0x10) = 1;
    } else {
        switch (a1) {
        case 2:
            func_01A31EE0(a0);
            M(s32, a0, 0xe8) = func_01A30FC0;
            break;
        case 128:
            M(s32, a0, 0xe8) = func_01A303C8;
            break;
        case 164:
            M(s32, a0, 0xe8) = func_01A30818;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
        }
    }
}
