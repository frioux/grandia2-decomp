#include "common.h"

extern s32 D_00236CE8;

void func_00194118(void) {
    if ((*(u8 *)((u8 *)(&D_00236CE8) + 0) != 0xFF) && (*(u16 *)((u8 *)(&D_00236CE8) + 2) & 0x80)) {
        *(u16 *)((u8 *)(&D_00236CE8) + 2) = (u16) (*(u16 *)((u8 *)(&D_00236CE8) + 2) & 0xFF7F);
    }
}
