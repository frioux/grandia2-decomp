#include "common.h"

u32 *func_00259FA8(void *gbix, u32 *size, u8 *data) {
    u32 id;
    u32 *p = (u32 *)data;

    *size = -1;
    do {
        id = *p;
        if (id == 0x54525650) {
            break;
        }
        if (id != 0x58494247) {
            return 0;
        }
    } while (0);
    return p;
}
