#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
extern s32 D_00246748;

void SndLimitClear(void);

void SndManagerReset(void) {
    gSndManager.slotCount = 0x40;
    D_00246748 = 1;
    gSndManager.emitterCount = 0;
    SndLimitClear();
}
