#include "common.h"
#include "slots.h"

void BtlSetScreen(void) {
    (*(void (**)(void))njSetScreenSlot)();
}
