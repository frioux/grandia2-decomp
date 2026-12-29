#include "common.h"

extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 SoundPlayOnce(s32);

s32 SoundRestartSaved(void) {
    if (gSavedStream == 0) {
        return 0;
    }
    gSavedStreamSlot = SoundPlayOnce(gSavedStream);
}
