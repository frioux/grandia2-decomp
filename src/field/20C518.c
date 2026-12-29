#include "common.h"

typedef struct {
    u8 pad0[2];
    s16 count;
} Party;

typedef struct {
    u8 pad0[0x524];
    u8 members;
} Save;

extern Party gParty;
extern Save *gSaveData;
extern s32 gFieldPartyLoadStarted;
extern s32 gFieldPartyLoadIndex;
extern void FieldPartyModelAdd(s32);
extern void PartyAddMember(s32);

/* loads the party's models one a call; 1 when done */
s32 FieldPartyLoadStep(void) {
    if (gFieldPartyLoadStarted == 0) {
        gParty.count = (gFieldPartyLoadIndex = 0);
        gFieldPartyLoadStarted = 1;
    }
    if ((gSaveData->members >> (7 - gFieldPartyLoadIndex)) & 1) {
        s32 id = gFieldPartyLoadIndex + 1;

        FieldPartyModelAdd(id);
        PartyAddMember(id);
    }
    gFieldPartyLoadIndex++;
    if (gParty.count >= 4 || gFieldPartyLoadIndex == 8) {
        do {
            gFieldPartyLoadStarted = 0;
        } while (0);
        return 1;
    }
    return 0;
}
