#include "common.h"

extern s32 *D_0024945C;

s32 func_0021A460(void) {
    return *D_0024945C;
}

s32 func_0021A470(s32 arg0) {
    *D_0024945C = arg0;
    return arg0;
}

void *FldPointLightGet(s32 arg0) {
    s8 *temp_v1;
    temp_v1 = *((s32 **) 0x24945C);
    if ((arg0 >= (*(*((s32 **) 0x24945C)))) || (arg0 < 0)) {
        return 0;
    }
    return temp_v1 + ((arg0 * 0x48) + 8);
}

typedef struct {
    s32 count;
    u8 pad4[4];
    s16 id;
    u8 padA[0x3E];
} S24945C;

#define TABLE ((S24945C *)D_0024945C)

s16 *func_0021A4C0(s32 arg0) {
    s32 i;

    for (i = 0; i < TABLE->count; i++) {
        if (TABLE[i].id == arg0) {
            return &TABLE[i].id;
        }
    }
    return 0;
}
