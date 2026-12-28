/* score 95 - the end pointer is computed in a0 instead of a copy in v1 */
#include "common.h"

extern s32 D_00249508;
extern u32 D_0024950C;

u32 func_0021F500(s32 *table) {
    u32 end = (u32) table;
    u32 aligned;
    D_0024950C = end;
    end += 0x25C;
    *table = 0;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
