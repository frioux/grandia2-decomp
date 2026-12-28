#include "common.h"

extern s32 D_002388A0[];
extern void *gMenuHeadingTexList;

void func_0019FA00(s32 id, void **out, s32 arg2, s32 arg3);

void func_001A58B0(s32 index) {
    func_0019FA00(D_002388A0[index], &gMenuHeadingTexList, 0, 0x200);
}
