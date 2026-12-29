#include "common.h"
#include "battle.h"

extern s32 *btlCaption;

void BtlCaptionClose(void) {
    if (btlCaption != 0) {
        *btlCaption = 0x20;
    }
}
