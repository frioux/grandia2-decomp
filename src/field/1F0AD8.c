#include "common.h"

extern void func_001FBB58(s32);

void func_001F0AD8(u8 *object) {
    func_001FBB58(*(s16 *) (object + 0x20));
}
