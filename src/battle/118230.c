#include "common.h"

typedef struct {
    u8 pad0[0x20];
    s32 root;
    u8 pad24[0x24];
    s32 used;
    u8 pad4C[0x208];
} Unit00118230;

extern s32 D_16CC30[];
extern void *D_16CC60[];
extern Unit00118230 btlUnits[];
extern s32 D_00164ED0;
extern void func_001181D8(s32, s32 *);
extern void *func_0010F410(s32);

void func_00118230(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 *loaded = D_16CC30;
    Unit00118230 *unit;

    for (j = 0; j < 12; j++) {
        *loaded++ = 0;
    }
    unit = btlUnits;
    for (i = 0; i < 12; i++, unit++) {
        if (unit->used != 0) {
            count = 0;
            func_001181D8(unit->root, &count);
            D_16CC60[i] = func_0010F410((count + 1) * 16);
        } else {
            D_16CC60[i] = NULL;
        }
    }
    D_00164ED0 = -1;
}
