#include "common.h"

extern void PartyPickInput();
extern void PartyPickDrawCursor(s32);
extern void PartyPickRunMessage();
extern void PartyPickAnimate(s32);
extern s8 gPartyPickOpen;

void PartyPickTick(s32 arg0) {
    if (gPartyPickOpen != 0) {
        PartyPickInput();
        PartyPickDrawCursor(arg0);
        PartyPickRunMessage();
        PartyPickAnimate(arg0);
    }
}
