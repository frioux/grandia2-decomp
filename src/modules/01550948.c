#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_00100A14[];
extern s32 func_01551010(s32);

void func_01550948(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    (*(s32 (**)(void))D_0010066C)();
    (*(s32 (**)(s32))D_00100A14)((v4 + 0x31c));
    func_01551010(v4);
    (*(s32 (**)(void))D_00100670)();
}
