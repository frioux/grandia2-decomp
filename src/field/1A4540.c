#include "common.h"
#include "field_party.h"

typedef struct {
    s16 unk0;
    s16 count;
} Party;

extern s32 gMenuMemberCount; /* entries in the list */
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern Party gParty;

s32 EvtScnrFlagGet(s32 flag);
s32 ScriptVarRead(s32 kind, s32 index);

/* lists the members the menu shows: the party, or the one a shop is for */
void MenuBuildPartyOrder(void) {
    s32 i;
    s32 seen;
    FieldActor *member;

    gMenuMemberCount = 0;
    if (EvtScnrFlagGet(0x8DF)) {
        gMenuMembers[gMenuMemberCount] = ScriptVarRead(0, 0x11C) + 6;
        gMenuMemberStates[gMenuMemberCount] = 0;
        gMenuMemberCount++;
        return;
    }
    seen = 0;
    for (i = 0; seen < gParty.count; i++) {
        member = PartyMemberGet(i);
        if (member != NULL) {
            seen++;
            if (!EvtScnrFlagGet((u16)(member->chrNo + 0x84F))) {
                gMenuMembers[gMenuMemberCount] = member->chrNo - 1;
                if (member->chrNo == 7) {
                    gMenuMemberStates[gMenuMemberCount] = 3;
                } else {
                    gMenuMemberStates[gMenuMemberCount] = member->chrNo - 1;
                }
                gMenuMemberCount++;
            }
        }
    }
}
