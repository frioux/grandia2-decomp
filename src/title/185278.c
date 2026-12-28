#include "common.h"
#include "slots.h"

void func_00185278(void) {
    (*(void (**)(void))memAllocSlot)();
}

void func_001852A0(void) {
    (*(void (**)(void))memFreeSlot)();
}
