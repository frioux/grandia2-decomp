#include "common.h"
#include "slots.h"

extern s32 D_170418;

void func_00142D40(void) {
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_170418);
}
