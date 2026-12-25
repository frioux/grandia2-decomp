#include "common.h"

extern s32 D_0023AED4;
extern s32 func_00178DD0();
extern void func_00179D58();
extern void func_00212D90();
extern s32 func_00212DB8();
extern void func_00212E98(void *, s32);
extern void func_00212F50(void *, s32);
extern void func_00213230(void *, s32);
extern void *D_00239834;

void func_00213B58(void) {
    D_0023AED4 = 0;
}

void func_00213B68(void) {
    s32 temp_v0;

    temp_v0 = func_00212DB8();
    func_00212F50(D_00239834, temp_v0);
    func_00212E98(D_00239834, temp_v0);
    func_00213230(D_00239834, temp_v0);
    func_00179D58();
    if ((*(s32 *)((u8 *)(D_00239834) + 8) & 0x200) && (func_00178DD0() == 0)) {
        func_00212D90();
    }
}
