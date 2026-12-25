#include "common.h"

extern void func_00268A78(u8 *, s32);
extern s32 func_0025A3E0(s32, u8 *);

void func_0025B2F8(s32 a) {
    u8 buffer[64];

    func_00268A78(buffer, a);
    func_0025A3E0(0, buffer);
}
