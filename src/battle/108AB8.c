#include "common.h"
#include "slots.h"

extern s32 D_00161800;
extern s32 D_001657C8;

void func_00108AB8(void) {
    if (D_00161800 != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_001657C8);
    }
}
