#include "common.h"

void OccRotateBackwardStart(u16 *arg0) {
    void *temp_a1;
    temp_a1 = (u16 *) (((u8 *) arg0) + 0x20);
    *arg0 = *((u16 *) (((u8 *) temp_a1) + 0xA));
    if ((*((s16 *) (((u8 *) temp_a1) + 2))) == 0) {
        *((u16 *) (((u8 *) temp_a1) + 0x3C)) = (u16) (*((u16 *) (((u8 *) temp_a1) + 0x18)));
    }
}
