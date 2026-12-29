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
extern s32 D_0023A8E0;
extern s32 D_0023A8E4;
extern void FieldPartyModelAdd(s32);
extern void PartyAddMember(s32);

/* loads the party's models one a call; 1 when done */
s32 FieldPartyLoadStep(void) {
    if (D_0023A8E0 == 0) {
        gParty.count = (D_0023A8E4 = 0);
        D_0023A8E0 = 1;
    }
    if ((gSaveData->members >> (7 - D_0023A8E4)) & 1) {
        s32 id = D_0023A8E4 + 1;

        FieldPartyModelAdd(id);
        PartyAddMember(id);
    }
    D_0023A8E4++;
    if (gParty.count >= 4 || D_0023A8E4 == 8) {
        do {
            D_0023A8E0 = 0;
        } while (0);
        return 1;
    }
    return 0;
}
