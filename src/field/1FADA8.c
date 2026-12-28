#include "common.h"
#include "slots.h"

extern s32 D_0023A238;

void func_001FADA8(void) {
    if (D_0023A238 != 0) {
        (*(s32 (**)(s32))memFreeSlot)(D_0023A238);
    }
}
