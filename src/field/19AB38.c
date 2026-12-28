#include "common.h"

extern void PartyPickInput();
extern void PartyPickDrawCursor(s32);
extern void PartyPickRunMessage();
extern void PartyPickAnimate(s32);
extern s8 D_0023718D;

void PartyPickTick(s32 arg0) {
    if (D_0023718D != 0) {
        PartyPickInput();
        PartyPickDrawCursor(arg0);
        PartyPickRunMessage();
        PartyPickAnimate(arg0);
    }
}
