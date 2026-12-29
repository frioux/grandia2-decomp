#include "common.h"
#include "slots.h"

extern s32 gMessageTextures;

void MessageExit(void) {
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&gMessageTextures);
}
