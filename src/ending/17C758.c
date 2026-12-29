#include "common.h"

extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 SoundPlayOnce(s32);

s32 func_0017C758(void) {
    if (gSavedStream == 0) {
        return 0;
    }
    gSavedStreamSlot = SoundPlayOnce(gSavedStream);
}
