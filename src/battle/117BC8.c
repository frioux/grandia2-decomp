#include "common.h"

extern s32 func_0010F410(s32);
extern s32 func_00117B18();
extern s32 func_00117B58();

s32 func_00117BC8(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = func_00117B18();
    temp_v0 = func_0010F410(temp_v0_2 * 4);
    (*(s32 (**)(s32, s32, s32))0x1007B8)(temp_v0, arg0, temp_v0_2);
    return temp_v0;
}

s32 func_00117C28(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = func_00117B58();
    temp_v0 = func_0010F410(temp_v0_2 * 2);
    (*(s32 (**)(s32, s32, s32))0x1007B0)(temp_v0, arg0, temp_v0_2);
    return temp_v0;
}
