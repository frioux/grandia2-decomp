#include "common.h"

extern u32 D_00840380;
extern u8 D_0082CB00[];
extern char D_003FDE40[];
extern void func_002A6A80(char *, ...);

u8 *__th_get_polyvtx_buff_pt(u32 size) {
    u32 used = D_00840380;

    if (used + size > 0x1387F) {
        func_002A6A80(D_003FDE40, used, size, 0x13880);
        for (;;) {
        }
    }
    D_00840380 += size;
    return &D_0082CB00[D_00840380 - size];
}
