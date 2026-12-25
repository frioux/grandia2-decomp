#include "common.h"

extern s32 func_0019D910(s16);
extern void func_0019DC40(s32, s16);

void func_001EE790(void *arg0) {
    func_0019DC40(func_0019D910(*(s16 *)((u8 *)(arg0) + 0x20)), *(s16 *)((u8 *)(arg0) + 0x20));
}
