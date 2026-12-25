#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} H;
extern s32 func_00259FA8(H *, u8 *, s32);
extern void func_00272C20(u8 *, s32, s32, s32);

s32 func_00272E28(u8 *a, s32 b) {
    H h;
    u8 buf[0x10];
    s32 r = func_00259FA8(&h, buf, b);

    if (r == 0) {
        return 0;
    }
    func_00272C20(a + 0x18, h.unk0, h.unk4, h.unk6);
    return r;
}
