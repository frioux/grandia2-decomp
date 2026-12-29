#include "common.h"

void dbgWidgetEnable(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0x28) = 1;
}
