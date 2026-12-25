#include "common.h"

extern void func_00279568(s32);
extern void func_002881F8(s32);

s32 func_002783C0(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 0;
    return 0;
}

s32 func_002783D0(s32 arg0) {
    func_00279568(arg0 + 0x48);
    func_002881F8(arg0);
    return 1;
}

s32 func_00278408(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 1;
    return 0;
}
