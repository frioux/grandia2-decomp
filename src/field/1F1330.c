#include "common.h"

void OccPartCollapseBackwardStart(void *arg0) {
    *(s16 *)((u8 *)(arg0) + 0) = (s16) (*(u8 *)((u8 *)(arg0) + 0x26) + 1);
}
