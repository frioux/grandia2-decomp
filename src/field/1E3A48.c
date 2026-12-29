#include "common.h"

extern s32 mapPathWork;
extern s32 *occTable;

void MapPathClearSlots(void) {
    s32 var_v0;
    void *var_v1;

    var_v0 = 7;
    var_v1 = mapPathWork + 0xFF20;
    do {
        *(s16 *)((u8 *)(var_v1) + -0x10) = 0;
        var_v0 -= 1;
        *(s16 *)((u8 *)(var_v1) + 0) = 0;
        var_v1 += 2;
    } while (var_v0 >= 0);
}

void OccClearCount(void) {
    *occTable = 0;
}

void OccSetCount(s32 arg0) {
    *occTable = arg0;
}
