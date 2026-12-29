#include "common.h"

typedef struct  {
    u8 pad[0x6C];
} Member1C8878;
extern Member1C8878 *gMembers;
extern Member1C8878 *MemberEquip(Member1C8878 *member, s8 slot, s32 item, s32 mode);
extern Member1C8878 *MemberRecalcStats(Member1C8878 *member, s16 slot, s32 item, s32 arg3, s32 mode);

void MemberUnequipSlots(s32 mode, s32 index) {
    Member1C8878 *p = gMembers;
    s32 i;

    p += index;
    switch (mode) {
    case 1:
        for (i = 1; i < 6; i++) {
            p = MemberEquip(p, i, 0, 1);
        }
        break;
    case 2:
        for (i = 4; i < 6; i++) {
            p = MemberEquip(p, i, 0, 1);
        }
        break;
    }
    p = gMembers;
    p += index;
    if (mode != 0) {
        for (i = 0; i < 6; i++) {
            p = MemberRecalcStats(p, i, 0, 0, 1);
        }
    }
}
