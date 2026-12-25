#include "common.h"

extern void func_0010F570(void *);
extern s32 D_16F278;

void func_0012F3B0(s32 arg0) {
    void **temp_s0;
    void *temp_v0;
    if (arg0 >= 0) {
        temp_s0 = (s32 *) ((arg0 * 4) + ((u8 *) (&D_16F278)));
        temp_v0 = *temp_s0;
        if (temp_v0 != 0) {
            func_0010F570(*((void **) (((u8 *) temp_v0) + 0x1C)));
            func_0010F570(*temp_s0);
            *temp_s0 = 0;
        }
    }
}
