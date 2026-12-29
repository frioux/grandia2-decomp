#include "common.h"
#include "slots.h"

void TitleHeapAlloc(void) {
    (*(void (**)(void))memAllocSlot)();
}

void TitleHeapFree(void) {
    (*(void (**)(void))memFreeSlot)();
}
