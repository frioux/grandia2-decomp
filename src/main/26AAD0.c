#include "common.h"

extern f32 func_0026AA10(f32);
extern u32 D_00840380;
extern u8 D_0082CB00[];
extern char D_003FDE40[];
extern void func_002A6A80(char *, ...);

void func_0026AAD0(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    if (arg1 > 0) {
        var_s1 = arg1;
        do {
            var_s1 -= 1;
            *(f32 *)((u8 *)(var_s0) + 8) = func_0026AA10(*(f32 *)((u8 *)(var_s0) + 8));
            var_s0 += 0x10;
        } while (var_s1 != 0);
    }
}

u8 *__th_get_polyvtx_buff_pt(u32 size) {
    u8 *start;
    u32 used = D_00840380;
    if ((used + size) > 0x1387F) {
        func_002A6A80(D_003FDE40, used, size, 0x13880);
        for (;;) {
        }
    }
    D_00840380 += size;
    start = &D_0082CB00[D_00840380 - size];
    D_00840380 = D_00840380; /* needed to match */
    return start;
}
