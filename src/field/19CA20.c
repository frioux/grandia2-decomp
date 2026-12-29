#include "common.h"
#include "field_msg.h"
#include "slots.h"
#include "field_map.h"

extern s32 gSndBackgroundDucked;
extern s32 gSndSoundControl;
extern s32 gSndEmittersEnabled;


/* takes up the sound settings of the map's camera config */
s32 SndApplyMapSettings(void) {
    MapConfig *map;
    s32 handle;
    s32 value;

    gSndEmittersEnabled = 1;
    map = FldCamConfigGet();
    value = map->soundControl;
    gSndSoundControl = value;
    sdControl(1, &gSndSoundControl);
    gSndBackgroundDucked = 0;
    handle = SndGetStreamHandle();
    if (handle >= 0) {
        if (map->quietStream == 1) {
            SndSetVolume(handle, 0xEB, 0xF5);
        }
    }
    return 1;
}

/* Hands a bank already in memory to the sound driver. */
void SndBankFlush(s16 *bank) {
    SndSendBank(bank);
}
