/* Parked: score 170. */
#include "common.h"

#pragma nosched
extern u8 *titleTextWork;
extern s32 *D_0018BA90;
extern u8 *D_0018BA94;
extern u8 *D_0018EFA4;
extern u8 D_0018BAA8;
extern void *func_00185278(s32 size);
extern void func_0017F1C0(void *p, s32 c, s32 size);

void func_0017E368(void) {
    u8 *block = func_00185278(0x2A000);
    s32 temp_new;
    D_0018BA90 = block + 0x20000;
    D_0018BA94 = D_0018BA90 + 0x2000;
    temp_new = D_0018BA94 + 0x8000;
    D_0018EFA4 = temp_new;
    titleTextWork = block;
    do {
    }
    while (0);
    func_0017F1C0(block, 0, 0x20000);
    func_0017F1C0(D_0018BA90, 0, 0x2000);
    func_0017F1C0(D_0018BA94, 0, 0x8000);
    D_0018BAA8 = 0xF;
}
