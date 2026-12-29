#include "common.h"
#include "slots.h"

extern s32 btlStartMode;
extern s32 btlScreenTexList;

void BtlScreenTexRelease(void) {
    if (btlStartMode != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&btlScreenTexList);
    }
}
