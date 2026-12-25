#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_00100A14[];
extern s32 func_015616D0(s32);

void func_015609D8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    (*(s32 (**)(void))D_0010066C)();
    (*(s32 (**)(s32))D_00100A14)((v4 + 0x350));
    func_015616D0(v4);
    (*(s32 (**)(void))D_00100670)();
}
