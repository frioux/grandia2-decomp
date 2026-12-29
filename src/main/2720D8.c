#include "common.h"

extern u32 thTexManEntries[];

void thTexMan_Init(void) {
    s32 i;
    u32 *p;

    for (i = 0, p = thTexManEntries; i < 300; i++, p += 2) {
        *p = 0xFFFFFFFF;
    }
}
