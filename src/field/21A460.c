#include "common.h"

extern s32 *gFldPointLights;

s32 FldPointLightGetCount(void) {
    return *gFldPointLights;
}

s32 FldPointLightSetCount(s32 arg0) {
    *gFldPointLights = arg0;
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

#define TABLE ((S24945C *)gFldPointLights)

s16 *FldPointLightFindById(s32 arg0) {
    s32 i;

    for (i = 0; i < TABLE->count; i++) {
        if (TABLE[i].id == arg0) {
            return &TABLE[i].id;
        }
    }
    return 0;
}
