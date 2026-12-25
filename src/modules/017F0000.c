#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_017F0498();
extern s32 func_017F1490(s32);

s32 func_017F0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x1400);
    v4 = M(s32, a0, 0x14);
    func_017F1490((v4 + 32));
    return func_017F0498;
}
