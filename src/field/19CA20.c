#include "common.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
} Entry;

extern s32 D_00237230;
extern s32 D_00246738;
extern s32 gSndEmittersEnabled;

Entry *FldCamConfigGet(void);

s32 SndApplyMapSettings(void) {
    Entry *entry;
    s32 handle;
    s32 value;

    gSndEmittersEnabled = 1;
    entry = FldCamConfigGet();
    value = entry->unkA;
    D_00246738 = value;
    sdControl(1, &D_00246738);
    D_00237230 = 0;
    handle = SndGetStreamHandle();
    if (handle >= 0) {
        if (entry->unk8 == 1) {
            SndSetVolume(handle, 0xEB, 0xF5);
        }
    }
    return 1;
}

/* Hands a bank already in memory to the sound driver. */
void SndBankFlush(s16 *bank) {
    SndSendBank(bank);
}
