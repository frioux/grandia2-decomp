#include "common.h"
#include "slots.h"

void BtlDrawPolygon2D(void) {
    (*(void (**)(void))njDrawPolygon2DSlot)();
}
