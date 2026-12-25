#include "common.h"

extern void func_0010F570(void *);
extern void func_0012F3B0(s32);
extern s32 D_16F2B8;

void func_0012F5B8(s32 arg0) {
    void **temp_s1;
    void *temp_s0;
    temp_s1 = (s32 *) ((arg0 * 4) + ((u8 *) (&D_16F2B8)));
    temp_s0 = *temp_s1;
    if (temp_s0 != 0) {
        func_0012F3B0(*((s32 *) (((u8 *) temp_s0) + 0x24)));
        func_0012F3B0(*((s32 *) (((u8 *) temp_s0) + 0x28)));
        func_0010F570(*temp_s1);
        *temp_s1 = 0;
    }
}
