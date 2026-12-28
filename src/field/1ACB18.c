#include "common.h"

extern s32 D_00238730[];
extern void *gMenuTextTexList;

void func_0019FA00(s32 id, void **out, s32 arg2, s32 arg3);

void func_001ACB18(s32 index) {
    func_0019FA00(D_00238730[index], &gMenuTextTexList, 0xA, 0x80);
}
