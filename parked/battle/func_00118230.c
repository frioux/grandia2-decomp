/* Parked: score 20 (decomp-permuter's best; its temporaries are not the source's). */
#include "common.h"

typedef struct  {
    u8 pad0[0x20];
    s32 root;
    u8 pad24[0x24];
    s32 used;
    u8 pad4C[0x208];
} Unit00118230;
extern s32 D_16CC30[];
extern void *D_16CC60[];
extern Unit00118230 D_00161B18[];
extern s32 D_00164ED0;
extern void func_001181D8(s32, s32 *);
extern void *func_0010F410(s32);

void func_00118230(void) {
    s32 i;
    s32 j;
    s32 count;
    int new_var;
    s32 *loaded;
    Unit00118230 *unit;
    void **out;
    loaded = D_16CC30;
    i = 11;
    count++;
    count--;
    do {
        *(loaded++) = 0;
    }
    while ((--i) >= 0);
    unit = D_00161B18;
    out = D_16CC60;
    for (j = 11; j >= 0; j--) {
        out++;
        out--;
        if (unit->used != 0) {
            count = 0;
            func_001181D8(unit->root, &count);
            *out = func_0010F410((count + 1) * 16);
        } else {
            new_var = 0;
            *out = new_var;
        }
        out++;
        unit++;
    }
    D_00164ED0 = -1;
}
