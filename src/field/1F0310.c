#include "common.h"

void OccLightBackwardStart(void *arg0) {
    *(u16 *)((u8 *)(arg0) + 0) = (u16) *(u16 *)((u8 *)(arg0) + 0x2A);
}

void OccUvScrollForwardStart(s16 *arg0) {
    *arg0 = 1;
}
