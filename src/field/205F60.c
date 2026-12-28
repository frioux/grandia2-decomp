#include "common.h"
#include "slots.h"

extern s8 D_002397FD;
extern s32 D_0023A390;

void func_00205F60(void) {
    s32 (*new_var2)();
    s32 (**new_var)(s32, s32, s32);
    s32 (*new_var3)();
    s32 new_var4;
    new_var = &(*((s32 (**)(s32, s32, s32)) memsetSlot));
    new_var4 = D_0023A390;
    if (D_002397FD != 0) {
        (*new_var)(new_var4, 0, 0x564);
        return;
    }
    new_var3 = *((s32 (**)()) memsetSlot);
    (new_var2 = new_var3)(new_var4, 0, 0x258);
}
