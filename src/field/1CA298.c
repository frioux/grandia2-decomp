#include "common.h"

void LightSetDirectionXYZParty(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x14)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x18)) = fparg2;
}
