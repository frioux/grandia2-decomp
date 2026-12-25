#include "common.h"

extern s32 D_00187C28;
extern void *D_0018BA80;

void func_0017AD90(void) {
    if (D_00187C28 != 0) {
        (*(void (**)(void *, s32, s32))0x10199C)(D_0018BA80, 0, 0x564);
    } else {
        (*(void (**)(void *, s32, s32))0x10199C)(D_0018BA80, 0, 0x258);
    }
}
