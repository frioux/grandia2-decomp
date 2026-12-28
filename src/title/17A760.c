#include "common.h"
#include "slots.h"
extern void EvtScnrInputUpdate(void);

void func_0017A760(void) {
    EvtScnrInputUpdate();
}

extern u8 *D_0018BA80;
extern u8 *D_00187B2C;
extern u8 *D_00187B30;
extern u8 *D_00187B34;
extern u8 *D_0018EF90;
extern void *func_00185278(s32 size);

void func_0017A768(void) {
    D_0018EF90 = func_00185278(0xC000);
    (*(void *(**)(void *, s32, s32))memsetSlot)(D_0018EF90, 0, 0xC000);
    {
        u8 *p = D_0018EF90;

        D_0018BA80 = p;
        p += 0x568;
        D_00187B2C = p;
        p += 0x2404;
        D_00187B30 = p;
        p += 0xE88;
        D_00187B34 = p;
    }
}
