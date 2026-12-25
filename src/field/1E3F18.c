#include "common.h"

extern s32 D_00239058;
extern s32 D_002390F0;

void func_001E3F18(void *arg0) {
    s32 (*temp_v0)();
    temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&D_00239058))));
    if (temp_v0 != 0) {
        temp_v0();
    }
    *((s16 *) (((u8 *) arg0) + 2)) = 0;
    *((u16 *) (((u8 *) arg0) + 0x16)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x16))) & 0xFFCF);
}

void func_001E3F70(void *arg0) {
    s32 (*temp_v0)();
    temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&D_002390F0))));
    if (temp_v0 != 0) {
        temp_v0(arg0);
    }
}
