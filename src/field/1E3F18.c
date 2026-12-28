#include "common.h"

extern s32 occEndTable;
extern s32 occForwardStartTable;

void OccEnd(void *arg0) {
    s32 (*temp_v0)();
    temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&occEndTable))));
    if (temp_v0 != 0) {
        temp_v0();
    }
    *((s16 *) (((u8 *) arg0) + 2)) = 0;
    *((u16 *) (((u8 *) arg0) + 0x16)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x16))) & 0xFFCF);
}

void OccCallForwardStart(void *arg0) {
    s32 (*temp_v0)();
    temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&occForwardStartTable))));
    if (temp_v0 != 0) {
        temp_v0(arg0);
    }
}
