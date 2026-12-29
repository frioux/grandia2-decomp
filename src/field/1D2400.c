#include "common.h"

void LightSetPositionXYZTenant(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 4)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 8)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg2;
}
