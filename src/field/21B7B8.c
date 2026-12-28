#include "common.h"

extern s32 D_0023B058;
extern s32 D_0023B05C;
extern void * FldPointLightGet(s32);
extern void func_002321D8(void *, s32 *, s32 *);

void func_0021B7B8(void) {
    u8 sp[16];
    func_002321D8(FldPointLightGet(1) + 0x10, sp, (sp + 0x4));
    D_0023B058 = (*(s32 *)(sp + 0x4)) + 0x8000;
    D_0023B05C = (*(s32 *)(sp + 0x0));
}
