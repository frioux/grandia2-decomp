#include "common.h"

extern s32 func_00273CF8(void *);
extern s32 func_00273D48(void *);
extern s32 func_00273D98(s32, s32);

s32 func_00272630(s32 arg0) {
    s32 temp_s1;
    void *temp_s0;
    temp_s0 = arg0 + 0x18;
    temp_s1 = func_00273CF8(temp_s0);
    return func_00273D98(temp_s1 * func_00273D48(temp_s0), *((s32 *) (((u8 *) temp_s0) + 4)));
}

s32 func_00272678(s32 arg0, s32 arg1) {
    void *temp_s1;
    temp_s1 = arg0 + 0x18;
    return func_00273D98(func_00273CF8(temp_s1) * arg1, *((s32 *) (((u8 *) temp_s1) + 4)));
}
