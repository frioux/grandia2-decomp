#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_015B0078();
extern s32 func_015B1448(s32, s32);

s32 func_015B0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0xcb8);
    v4 = M(s32, a0, 0x14);
    func_015B1448(v4, a0);
    return func_015B0078;
}
