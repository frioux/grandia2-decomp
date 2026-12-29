#include "common.h"
#include "field_partypick.h"

extern void PartyPickInput(PartyPickScreen *screen);
extern void PartyPickDrawCursor(PartyPickScreen *screen);
extern void PartyPickRunMessage(void);
extern void PartyPickAnimate(PartyPickScreen *screen);
extern s8 gPartyPickOpen;

void PartyPickTick(PartyPickScreen *screen) {
    if (gPartyPickOpen != 0) {
        PartyPickInput(screen);
        PartyPickDrawCursor(screen);
        PartyPickRunMessage();
        PartyPickAnimate(screen);
    }
}
