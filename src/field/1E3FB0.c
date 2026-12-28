#include "common.h"

extern s32 D_00239188;
extern s32 D_00239220;

void OccCallForward(void *arg0) {
    void *new_var3;
    s32 new_var2;
    s32 (*temp_v0)();
    new_var3 = arg0;
    new_var2 = *((s16 *) (((u8 *) new_var3) + 0x18));
    new_var2 = *((s32 *) ((new_var2 * 4) + ((u8 *) (&D_00239188))));
    temp_v0 = new_var2;
    if (new_var2 != 0) {
        temp_v0();
    }
}

void OccCallBackwardStart(void *arg0) {
    s32 (*temp_v0)();
    s32 *new_var;
    new_var = (s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&D_00239220)));
    if (arg0) {
        temp_v0 = *new_var;
    } else {
        temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&D_00239220))));
    }
    if (temp_v0 != 0) {
        temp_v0();
    }
}
