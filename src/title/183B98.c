#include "common.h"

extern u8 titleSndManager[];
extern void func_001852A0(s32);

void func_00183B98(void) {
    u8 *p = titleSndManager;

    func_001852A0(*(s32 *)(p + 4));
    func_001852A0(*(s32 *)(p + 0xC));
}
