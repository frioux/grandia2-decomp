#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01670770();
extern s32 func_016738D8(s32);

s32 func_01670000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x33b8);
    v4 = M(s32, a0, 0x14);
    func_016738D8((v4 + 56));
    vC = (v4 + 0x3f8);
    v8 = 0;
    while (v8 < 11) {
        *(s32 *)vC = 0;
        v8 = (v8 + 1);
        vC = (vC + 84);
    }
    M(s32, v4, 0x794) = 0;
    v8 = (v4 + 0x7b8);
    vC = 0;
    while (vC < 0x100) {
        *(s32 *)v8 = 0;
        vC = (vC + 1);
        v8 = (v8 + 44);
    }
    return func_01670770;
}
