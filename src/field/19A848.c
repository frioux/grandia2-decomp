#include "common.h"

extern s8 gPartyPickOpen;
extern s8 gPartyPickCursor;
extern s8 gPartyPickCount;
extern s16 gPartyPickMessage;

void PartyPickReset(void) {
    gPartyPickOpen = 0;
    gPartyPickCursor = 0;
    gPartyPickCount = 0;
    gPartyPickMessage = 0;
}
