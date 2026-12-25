#include "common.h"

extern s32 *D_0024945C;

s32 func_0021A460(void) {
    return *D_0024945C;
}

s32 func_0021A470(s32 arg0) {
    *D_0024945C = arg0;
    return arg0;
}

void *func_0021A488(s32 arg0) {
    s8 *temp_v1;
    temp_v1 = *((s32 **) 0x24945C);
    if ((arg0 >= (*(*((s32 **) 0x24945C)))) || (arg0 < 0)) {
        return 0;
    }
    return temp_v1 + ((arg0 * 0x48) + 8);
}
