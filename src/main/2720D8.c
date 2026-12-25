#include "common.h"

extern u32 D_DBB540[];

void func_002720D8(void) {
    s32 i;
    u32 *p;

    for (i = 0, p = D_DBB540; i < 300; i++, p += 2) {
        *p = 0xFFFFFFFF;
    }
}
