#include "common.h"

u32 func_0028CC38(s32);
void func_0028C568(s32 *, s32 *, s32, s32, s32, s32, s32);
void func_0028C3E8(s32 PMV[2][2][2], s32 *dmvector, s32 motion_vertical_field_select[2][2], s32 s, s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale) {
    if (motion_vector_count == 1) {
        if (mv_format == 0 && !dmv) {
            motion_vertical_field_select[1][s] = motion_vertical_field_select[0][s] = func_0028CC38(1);
        }
        func_0028C568(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        motion_vertical_field_select[0][s] = func_0028CC38(1);
        func_0028C568(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        motion_vertical_field_select[1][s] = func_0028CC38(1);
        func_0028C568(PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}
