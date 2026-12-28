#include "common.h"

void func_0028C360(s32 *, s32, s32, s32, s32);
u32 func_0028CC38(s32);
s32 func_0028B660(void);
void func_0028C568(s32 *, s32 *, s32, s32, s32, s32, s32);
s32 func_0028C830(s32);
void func_0028C568(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code, motion_residual;

    motion_code = func_0028C830(2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? func_0028CC38(h_r_size) : 0;
    func_0028C360(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv)
        dmvector[0] = func_0028B660();

    motion_code = func_0028C830(2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? func_0028CC38(v_r_size) : 0;
    if (mvscale)
        PMV[1] >>= 1;
    func_0028C360(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale)
        PMV[1] <<= 1;
    if (dmv)
        dmvector[1] = func_0028B660();
}
