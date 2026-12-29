#include "common.h"
#include "slots.h"
extern void EvtScnrInputUpdate(void);

void CardClosePort(void) {
    EvtScnrInputUpdate();
}

extern u8 *D_0018BA80;
extern u8 *D_00187B2C;
extern u8 *D_00187B30;
extern u8 *D_00187B34;
extern u8 *gCardBuffers;
extern void *func_00185278(s32 size);

void CardAllocBuffers(void) {
    gCardBuffers = func_00185278(0xC000);
    (*(void *(**)(void *, s32, s32))memsetSlot)(gCardBuffers, 0, 0xC000);
    {
        u8 *p = gCardBuffers;

        D_0018BA80 = p;
        p += 0x568;
        D_00187B2C = p;
        p += 0x2404;
        D_00187B30 = p;
        p += 0xE88;
        D_00187B34 = p;
    }
}
