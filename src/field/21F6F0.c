#include "common.h"

extern s32 *gFldBgList;

s32 FldBgGetCount(void) {
    return *gFldBgList;
}

void *FldBgGet(s32 arg0) {
    s32 *temp_v1;
    s32 temp_new;
    temp_v1 = gFldBgList;
    temp_new = *temp_v1;
    if ((arg0 < 0) || (arg0 >= temp_new)) {
        return 0;
    }
    return (s32 *) (((u8 *) temp_v1) + ((arg0 * 0x3C) + 4));
}
