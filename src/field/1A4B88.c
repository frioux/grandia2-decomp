#include "common.h"

extern u8 *D_0023A360;
extern void *D_002397D8;

void func_0019FA00(u8 *id, void **out, s32 arg2, s32 arg3);

void func_001A4B88(s32 index, s32 arg1) {
    func_0019FA00(D_0023A360 + index * 0x6C, &D_002397D8, arg1, 0x100);
}
