/* score 95 - the copy of the table address lands in another register */
#include "common.h"

extern s32 gFldBgHeapBlock;
extern u32 gFldBgList;

u32 func_0021F500(u32 table) {
    u32 end = table;
    u32 aligned;

    gFldBgList = end;
    end += 0x25C;
    *(s32 *) table = 0;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    gFldBgHeapBlock = 0;
    return aligned;
}
