#include "common.h"

void dbgWidgetDisable(u8 *p) {
    *(s32 *)(p + 0x28) = 0;
}
