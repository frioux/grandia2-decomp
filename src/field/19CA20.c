#include "common.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    s16 quietStream; /* 1: the stream plays quieter */
    s16 soundControl; /* what sdControl command 1 takes */
} Entry;

extern s32 gSndBackgroundDucked;
extern s32 gSndSoundControl;
extern s32 gSndEmittersEnabled;

Entry *FldCamConfigGet(void);

/* takes up the sound settings of the map's camera config */
s32 SndApplyMapSettings(void) {
    Entry *entry;
    s32 handle;
    s32 value;

    gSndEmittersEnabled = 1;
    entry = FldCamConfigGet();
    value = entry->soundControl;
    gSndSoundControl = value;
    sdControl(1, &gSndSoundControl);
    gSndBackgroundDucked = 0;
    handle = SndGetStreamHandle();
    if (handle >= 0) {
        if (entry->quietStream == 1) {
            SndSetVolume(handle, 0xEB, 0xF5);
        }
    }
    return 1;
}

/* Hands a bank already in memory to the sound driver. */
void SndBankFlush(s16 *bank) {
    SndSendBank(bank);
}
