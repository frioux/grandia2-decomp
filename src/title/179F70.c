#include "common.h"
#include "slots.h"

extern void TitleHeapFree(s32);
extern s32 gCardPorts;

void CardExit(void) {
    TitleHeapFree(gCardPorts);
    do {

    } while (mcCheckSync() != 0);
}
