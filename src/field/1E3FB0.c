#include "common.h"

extern s32 occForwardTable;
extern s32 occBackwardStartTable;

void OccCallForward(void *arg0) {
    void *new_var3;
    s32 new_var2;
    s32 (*temp_v0)();
    new_var3 = arg0;
    new_var2 = *((s16 *) (((u8 *) new_var3) + 0x18));
    new_var2 = *((s32 *) ((new_var2 * 4) + ((u8 *) (&occForwardTable))));
    temp_v0 = new_var2;
    if (new_var2 != 0) {
        temp_v0();
    }
}

void OccCallBackwardStart(void *arg0) {
    s32 (*temp_v0)();
    s32 *new_var;
    new_var = (s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&occBackwardStartTable)));
    if (arg0) {
        temp_v0 = *new_var;
    } else {
        temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&occBackwardStartTable))));
    }
    if (temp_v0 != 0) {
        temp_v0();
    }
}
