#include "common.h"

extern u8 D_0023AF10;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern void func_002178F0(s32);

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC[3];
    f32 unk18;
} S217490;

void func_00217740(S217490 *arg0) {
    if (D_0023AF28[D_0023AF10 & 1](arg0->unkC, arg0->unk18) != 0) {
        func_002178F0(arg0->unk8);
    }
}
