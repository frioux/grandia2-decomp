#include "common.h"

extern void PartyMemberGet(s32);
extern void PartyGetMemberById(s32);

void GuestAttachStep(void) {
    volatile unsigned int pad;
    PartyMemberGet(0);
    PartyGetMemberById(8);
    asm("");
}
