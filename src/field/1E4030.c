#include "common.h"

extern s32 occBackwardTable;

void OccCallBackward(void *arg0) {
    s32 (*temp_v0)();
    temp_v0 = *((s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&occBackwardTable))));
    if (temp_v0 == 0) {
        *((s16 *) (((u8 *) arg0) + 2)) = 0;
        *((u16 *) (((u8 *) arg0) + 0x16)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x16))) & 0xFFCF);
        return;
    }
    temp_v0();
}
