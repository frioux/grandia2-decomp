#include "common.h"

typedef struct {
    s8 kind;
    s8 used;
    u8 pad2;
    s8 count;
    u8 pad4[0x18];
} Entry;

typedef struct {
    u8 pad0[2];
    u16 count;
    s32 members[4];
} Party;

typedef struct {
    u8 pad0[2];
    s16 id;
} Member;

extern Entry gFieldPartyModelSlots[];
extern Party gParty;
extern s32 PartyGetCount(void);
extern Member *PartyMemberGet(s32);
extern s32 FieldPartyModelSlotFind(s32);

/* takes the party member `id` out of the list */
s32 FieldPartyRemove(s32 id) {
    s32 index = FieldPartyModelSlotFind(id);

    if (index != -1) {
        s32 count;
        s32 i;

        Entry *entry = &gFieldPartyModelSlots[index];

        entry->count = 0;
        count = PartyGetCount();
        for (i = 0; i < count; i++) {
            Member *member = PartyMemberGet(i);

            if (member == 0) {
                break;
            }
            if (member->id == id) {
                s32 j;

                for (j = i; j < count - 1; j++) {
                    gParty.members[j] = gParty.members[j + 1];
                }
                gParty.members[count - 1] = 0;
                gParty.count--;
            }
        }
        return 0;
    }
    return 0;
}
