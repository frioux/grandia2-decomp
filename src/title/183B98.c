#include "common.h"

extern u8 D_0018C9B0[];
extern void func_001852A0(s32);

void func_00183B98(void) {
    u8 *p = D_0018C9B0;

    func_001852A0(*(s32 *)(p + 4));
    func_001852A0(*(s32 *)(p + 0xC));
}
