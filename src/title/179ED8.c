#include "common.h"

/* the main executable's table of functions for overlays, at 0x100000 */
#define TABLE_00100AB0 (*(void (**)(void))0x100AB0)

void func_00179ED8(void) {
    TABLE_00100AB0();
}

extern void *D_00187B28;
extern s32 D_0018EF88;
extern s32 func_0017A470(s32);
extern void *func_00185278(s32 size);

void func_00179F00(void) {
    void *block;

    D_00187B28 = block = func_00185278(0xB8);
    (*(void (**)(void *, s32, s32))0x10199C)(D_00187B28, 0, 0xB8);
    D_0018EF88 = (*(s32 (**)(s32, s32, s32, s32 (*)(s32)))0x100250)(0x7A, 0xFF, 0, func_0017A470);
}
