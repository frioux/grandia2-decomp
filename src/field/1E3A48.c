#include "common.h"

typedef struct {
    u8 pad[0xFF10];
    s16 unk0[8];
    s16 unk10[8];
} MapPathData;

extern MapPathData *D_002390EC;


extern s32 *D_00238F68;

void MapPathClearSlots(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_002390EC->unk0[i] = 0;
        D_002390EC->unk10[i] = 0;
    }
}

void OccClearCount(void) {
    *D_00238F68 = 0;
}

void OccSetCount(s32 arg0) {
    *D_00238F68 = arg0;
}
