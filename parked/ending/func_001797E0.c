/* Parked: score 120. Order of the store of the block's address. */
#include "common.h"

extern u8 *D_00182870;
extern u8 *D_00182874;
extern u8 *D_00182878;
extern u8 *D_00183188;
extern u8 D_0018288C;

u8 *func_0017D180(s32);
void func_0017A5D8(void *, u16, s32);

void func_001797E0(void) {
    u8 *base = func_0017D180(0x2A000);
    u8 *a = base + 0x20000;
    u8 *b = a + 0x2000;
    u8 *c = b + 0x8000;

    D_00182874 = a;
    D_00182878 = b;
    D_00183188 = c;
    D_00182870 = base;
    func_0017A5D8(D_00182870, 0, 0x20000);
    func_0017A5D8(D_00182874, 0, 0x2000);
    func_0017A5D8(D_00182878, 0, 0x8000);
    D_0018288C = 0xF;
}
