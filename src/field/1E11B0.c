#include "common.h"

typedef struct Area70 {
    u8 pad0[0x20];
    s32 move[3];
    u8 pad2C[0x44];
} Area70;

typedef struct Area70Table {
    s32 count;
    Area70 *areas;
} Area70Table;

extern Area70Table *D_00238EF8;

void EvtAreaClearAllMoves(void) {
    s32 i;
    s32 n = D_00238EF8->count;
    for (i = 0; i < n; i++) {
        s32 *v = (s32 *)((u8 *)D_00238EF8->areas + i * 0x70 + 0x20);
        *v++ = 0;
        *v++ = 0;
        *v = 0;
    }
}
