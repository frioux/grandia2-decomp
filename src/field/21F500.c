#include "common.h"

extern s32 gFldBgHeapBlock;
extern u32 gFldBgList;

/* starts the background list at `table`; returns the address after it, 32-byte aligned */
u32 func_0021F500(s32 *table) {
    u32 next = 0;
    u32 end = (u32) table;

    do {
    } while (0); /* matching quirk */
    gFldBgList = end;
    end += 0x25C;
    *table = 0;
    next = (end & 0x1F) ? (end & ~0x1F) + 0x20 : end;
    gFldBgHeapBlock = 0;
    return next;
}
