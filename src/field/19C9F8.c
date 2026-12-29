#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
extern s32 gSndEmittersEnabled;

void SndLimitClear(void);

void SndManagerReset(void) {
    gSndManager.slotCount = 0x40;
    gSndEmittersEnabled = 1;
    gSndManager.emitterCount = 0;
    SndLimitClear();
}
