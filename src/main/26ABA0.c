#include "common.h"

extern s32 __th_get_polyvtx_buff_pt(s32);
extern void memcpy(s32, s32, s32);
extern s32 D_840388;
extern s32 D_00844E88;

void func_0026ABA0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    u8 *temp_new;
    if (arg1 != 0) {
        temp_s0 = arg2 * 0x18;
        temp_v0 = __th_get_polyvtx_buff_pt(temp_s0);
        *((s32 *) (((u8 *) arg0) + 4)) = temp_v0;
        memcpy(temp_v0, arg3, temp_s0);
        return;
    }
    temp_s0_2 = arg2 * 0x10;
    temp_v0_2 = __th_get_polyvtx_buff_pt(temp_s0_2);
    temp_new = (u8 *) ((s32 *) (((u8 *) (&D_840388)) - (-(D_00844E88 << 5))));
    *((s32 *) (temp_new + 4)) = temp_v0_2;
    memcpy(temp_v0_2, arg3, temp_s0_2);
}
