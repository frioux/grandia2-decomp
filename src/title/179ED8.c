#include "common.h"
#include "slots.h"

/* the main executable's table of functions for overlays, at 0x100000 */

void TitleRetryWait(void) {
    njWaitVSync();
}

extern void *gCardPorts;
extern s32 D_0018EF88;
extern s32 CardSetCallbacks(s32);
extern void *TitleHeapAlloc(s32 size);

void CardInit(void) {
    void *block;

    gCardPorts = block = TitleHeapAlloc(0xB8);
    (*(void (**)(void *, s32, s32))memsetSlot)(gCardPorts, 0, 0xB8);
    D_0018EF88 = (*(s32 (**)(s32, s32, s32, s32 (*)(s32)))mcInitSlot)(0x7A, 0xFF, 0, CardSetCallbacks);
}
