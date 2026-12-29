#include "common.h"

void LightSetColorTenant(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x28)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x2C)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x30)) = fparg2;
}
