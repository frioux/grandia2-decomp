/* score 1015, 28 rows differ: 140 bytes against the disc's 144. */
#include "common.h"

typedef struct {
    u8 *pos;
    s32 size;
    s32 flags;
    s32 used;
} B;
extern B D_00B322A8[0x578];
extern s32 D_00B37A28;
extern u8 D_00855800[], D_00B37A80[];
extern u8 *D_00B72400;
extern void func_00269530(B *);

void func_00269548(void) {
    s32 i;
    B *b = D_00B322A8;

    for (i = 0x577; i >= 0; i--, b++) {
        func_00269530(b);
    }
    D_00B37A28 = 0;
    D_00B322A8[0].pos = D_00855800;
    D_00B322A8[0].flags = 2;
    D_00B322A8[0].size = 0x2DCAA8;
    D_00B322A8[0].used = 0;
    D_00B72400 = D_00B37A80;
}

