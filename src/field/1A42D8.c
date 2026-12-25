#include "common.h"

extern s32 D_002387E8[];
extern void *D_002397D8;

void func_0019FA00(s32 id, void **out, s32 arg2, s32 arg3);

void func_001A42D8(s32 index, s32 arg1) {
    func_0019FA00(D_002387E8[index], &D_002397D8, arg1, 0x100);
}
