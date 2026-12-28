/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u64 testa;
    u64 testaaddr;
    u64 prim;
    u64 primaddr;
    u64 rgbaq;
    u64 rgbaqaddr;
    u64 xyz2a;
    u64 xyz2aaddr;
    u64 xyz2b;
    u64 xyz2baddr;
    u64 testb;
    u64 testbaddr;
} Clear;



s32 sceGsSetDefClear(Clear *clear, s16 ztest, s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b, u8 a, u32 z) {
    clear->testaaddr = 0x47;
    clear->testa = 0x30000;
    clear->primaddr = 0;
    clear->prim = 6;
    clear->rgbaqaddr = 1;
    clear->rgbaq = (u64)r | ((u64)g << 8) | ((u64)b << 16) | ((u64)a << 24) | ((u64)0x3F800000 << 32);
    clear->xyz2a = (u64)(x << 4) | ((u64)(y << 4) << 16) | ((u64)z << 32);
    clear->xyz2aaddr = 5;
    clear->xyz2baddr = 5;
    clear->xyz2b = (u64)((x + w) << 4) | ((u64)((y + h) << 4) << 16) | ((u64)z << 32);
    clear->testbaddr = 0x47;
    if (ztest) {
        clear->testb = ((u64)(ztest & 3) << 17) | 0x10000;
    } else {
        clear->testb = 0x30000;
    }
    __asm__ volatile("sync");
    return 6;
}
