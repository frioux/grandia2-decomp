#include "common.h"

extern void *evtAreas;

s32 func_001E1B18(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(evtAreas) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(evtAreas) + 4) + (arg0 * 0x70);
}
