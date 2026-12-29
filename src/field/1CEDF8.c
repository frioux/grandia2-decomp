#include "common.h"

extern s32 gPartyMoveFlags;

void PartyMoveFlagWrite(s32 arg0) {
    s32 temp_a1;
    temp_a1 = 1 << (arg0 >> 1);
    if ((1 & arg0) == 1) {
        gPartyMoveFlags |= temp_a1;
        return;
    }
    gPartyMoveFlags &= ~temp_a1;
}
