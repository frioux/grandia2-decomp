#include "common.h"

extern u8 *D_00B72400;
extern u8 D_00B72400_end[] __asm__("D_00B72400");
extern s32 D_002E714C;
extern char D_003FDAF0[];
extern void func_002A6A80(const char *, s32, s32);

void *__th_get_poly3dpool_buffer(s32 n) {
    u8 *p = D_00B72400;

    D_00B72400 = p + n * 16;
    if ((s32)D_00B72400 >= (s32)D_00B72400_end) {
        D_002E714C += n;
        func_002A6A80(D_003FDAF0, 0x3A98, D_002E714C);
    }
    return p;
}
