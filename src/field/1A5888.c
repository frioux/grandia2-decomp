#include "common.h"

extern s32 D_00238878[];
extern void *gMenuHeadingTexList;

void func_0019FA00(s32 id, void **out, s32 arg2, s32 arg3);

void func_001A5888(s32 index) {
    func_0019FA00(D_00238878[index], &gMenuHeadingTexList, 0, 0x200);
}
