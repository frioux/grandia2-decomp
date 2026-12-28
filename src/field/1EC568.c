#include "common.h"

void OccAlphaBackwardStart(void *arg0) {
    *(u16 *)((u8 *)(arg0) + 0) = (u16) *(u16 *)((u8 *)(arg0) + 0x2A);
}
