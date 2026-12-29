#include "common.h"
#include "slots.h"

void BtlDrawSprite2D(void) {
    (*(void (**)(void))njDrawSprite2DSlot)();
}
