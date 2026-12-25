#include "common.h"

extern u8 D_0017FBC0[];
extern void func_0017D1A8(s32);

void func_0017C048(void) {
    u8 *p = D_0017FBC0;

    func_0017D1A8(*(s32 *)(p + 4));
    func_0017D1A8(*(s32 *)(p + 0xC));
}
