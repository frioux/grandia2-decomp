/* Parked: score 315. */
#pragma nosched
#include "common.h"

extern u8 *titleTextWork;
extern u8 *D_0018BA90;
extern u8 *D_0018BA94;
extern u8 *D_0018EFA4;
extern u8 D_0018BAA8;
extern void *func_00185278(s32 size);
extern void func_0017F1C0(void *p, s32 c, s32 size);

void func_0017E368(void) {
    u8 *block = func_00185278(0x2A000);

    D_0018BA90 = block + 0x20000;
    D_0018BA94 = D_0018BA90 + 0x2000;
    D_0018EFA4 = D_0018BA94 + 0x8000;
    titleTextWork = block;
    func_0017F1C0(block, 0, 0x20000);
    func_0017F1C0(D_0018BA90, 0, 0x2000);
    func_0017F1C0(D_0018BA94, 0, 0x8000);
    D_0018BAA8 = 0xF;
}
