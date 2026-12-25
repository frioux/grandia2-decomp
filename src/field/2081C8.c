#include "common.h"

extern void *func_00208180();

void FieldReadFree(void) {
    *(s8 *)((u8 *)(func_00208180()) + 1) = 0;
}
