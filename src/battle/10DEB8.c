#include "common.h"
#include "slots.h"

void BtlDrawTriangle2D(void) {
    (*(void (**)(void))njDrawTriangle2DSlot)();
}
