#include "common.h"
#include "slots.h"

/* the main executable's table of functions for overlays, at 0x100000 */

void func_00179ED8(void) {
    njWaitVSync();
}

extern void *gCardPorts;
extern s32 D_0018EF88;
extern s32 CardSetCallbacks(s32);
extern void *func_00185278(s32 size);

void CardInit(void) {
    void *block;

    gCardPorts = block = func_00185278(0xB8);
    (*(void (**)(void *, s32, s32))memsetSlot)(gCardPorts, 0, 0xB8);
    D_0018EF88 = (*(s32 (**)(s32, s32, s32, s32 (*)(s32)))func_002530E0Slot)(0x7A, 0xFF, 0, CardSetCallbacks);
}
