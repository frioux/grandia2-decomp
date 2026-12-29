#include "common.h"

extern s32 FldObjGet(s16);

void OccScaleBackwardStart(void *arg0) {
    void *temp_s0;
    temp_s0 = arg0 + 0x20;
    if (FldObjGet(*((s16 *) (((u8 *) temp_s0) + 4))) == 0) {
        *((s16 *) (((u8 *) arg0) + 2)) = 0;
        *((u16 *) (((u8 *) arg0) + 0x16)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x16))) & 0xFFCF);
    } else {
        *((u16 *) (((u8 *) arg0) + 0)) = (u16) (*((u16 *) (((u8 *) temp_s0) + 0xA)));
        if ((*((s16 *) (((u8 *) temp_s0) + 2))) == 0) {
            *((u16 *) (((u8 *) temp_s0) + 0x3C)) = (u16) (*((u16 *) (((u8 *) temp_s0) + 0x18)));
        }
    }
}
