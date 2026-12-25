#include "common.h"

extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void func_002738E0(s32);
extern void func_00273690(s32, s32);

void func_002739E8(s32 a, s32 b, s32 c) {
    s32 t = thTex_Load_Conv(a, b, 0, c, 0);

    func_002738E0(a);
    func_00273690(a, t);
}

extern u32 D_003E98A0[];
extern char D_003FE610[];
extern void func_002A6A80(char *);

u32 thTex_Get_ClutPt(s32 bits, u32 i) {
    u32 r;
    if (bits == 0x14) {
        func_002A6A80(D_003FE610);
        r = D_003E98A0[0];
    } else {
        r = D_003E98A0[(s32)i >> 4];
    }
    return r;
}
