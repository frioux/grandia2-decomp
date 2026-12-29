#include "common.h"

typedef struct {
    u8 pad[0xFF10];
    s16 unk0[8];
    s16 unk10[8];
} MapPathData;

extern MapPathData *mapPathWork;


extern s32 *occTable;

void MapPathClearSlots(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        mapPathWork->unk0[i] = 0;
        mapPathWork->unk10[i] = 0;
    }
}

void OccClearCount(void) {
    *occTable = 0;
}

void OccSetCount(s32 arg0) {
    *occTable = arg0;
}
