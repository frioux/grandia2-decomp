#include "common.h"
#include "slots.h"

extern s32 btlStartMode;
extern s32 D_001657C8;

void func_00108AB8(void) {
    if (btlStartMode != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_001657C8);
    }
}
