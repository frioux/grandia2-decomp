#include "common.h"

extern void func_00263FA0(s32);

void func_002658A0(s32 *items, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        func_00263FA0(items[i]);
    }
}
