#include "common.h"
#include "slots.h"

void BtlDrawScroll(void) {
    (*(void (**)(void))njDrawScrollSlot)();
}
