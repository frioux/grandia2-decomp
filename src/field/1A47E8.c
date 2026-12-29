#include "common.h"
#include "slots.h"
#include "field_item.h"
#include "field_member.h"
#include "field_msg.h"

#define LIST_ITEMS 8
#define LIST_SKILLS 10
#define ITEM_EGG 9
#define ITEM_SET_SKILL 12

typedef struct {
    u8 pad0[0x24];
    s8 count[800]; /* of each item */
} SaveData;

extern SaveData *gSaveData;
extern ItemRecord *gItemTable;
extern s32 gMenuListedItemCount;
extern s32 gMenuListedItemIds[LIST_ITEMS];
extern s32 gMenuListedItemMembers[LIST_ITEMS]; /* who has each of them on; -1: nobody */
extern s32 gOwnedSetSkillCount;
extern s32 gOwnedSetSkillIds[LIST_SKILLS];
extern s32 gMenuSetSkillMarks[LIST_SKILLS][8]; /* by set skill and slot: the member that has it there */
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];

void MenuSortInts(s32 count, s32 *list);

/* Lists the weapons and the set skills the party has, and who uses them. */
void MenuBuildOwnedSetSkills(void) {
    s32 *egg;
    s32 *skill;
    SaveData *save;
    ItemRecord *item;
    SaveMember *member;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    gOwnedSetSkillCount = 0;
    gMenuListedItemCount = 0;
    skill = gOwnedSetSkillIds;
    egg = gMenuListedItemIds;
    save = gSaveData;
    item = gItemTable;
    member = gMembers;
    sysMemset(gMenuListedItemIds, 0, sizeof(gMenuListedItemIds));
    sysMemset(gMenuListedItemMembers, -1, sizeof(gMenuListedItemMembers));
    sysMemset(gOwnedSetSkillIds, 0, sizeof(gOwnedSetSkillIds));
    sysMemset(gMenuSetSkillMarks, -1, sizeof(gMenuSetSkillMarks));
    for (i = 0; i < 800; i++, item++) {
        if (save->count[i] != 0) {
            if (item->type == ITEM_EGG && gMenuListedItemCount < LIST_ITEMS) {
                *egg++ = i;
                gMenuListedItemCount++;
            }
            if (item->type == ITEM_SET_SKILL && gOwnedSetSkillCount < LIST_ITEMS && item->equip != ITEM_NONE) {
                *skill++ = i;
                gOwnedSetSkillCount++;
            }
        }
    }
    for (i = 0, n = 0; i < gMenuMemberCount; i++, n++) {
        s32 id;

        member = gMembers;
        member += gMenuMembers[n];
        id = member->equip[5];
        if (id != 0 && gMenuListedItemCount < LIST_ITEMS) {
            *egg++ = id;
            gMenuListedItemCount++;
        }
    }
    member = gMembers;
    for (i = 0; i < 7; i++, member++) {
        for (j = 0; j < MEMBER_SKILL_SLOTS; j++) {
            for (k = 0; k < LIST_SKILLS; k++) {
                if (member->skillItem[j] == gOwnedSetSkillIds[k] && member->skillItem[j] != 0) {
                    gMenuSetSkillMarks[k][member->skillNo[j]] = i;
                }
            }
        }
    }
    MenuSortInts(gMenuListedItemCount, gMenuListedItemIds);
    MenuSortInts(gOwnedSetSkillCount, gOwnedSetSkillIds);
    for (i = 0, n = 0; i < gMenuMemberCount; i++, n++) {
        member = gMembers;
        member += gMenuMembers[n];
        if (member->equip[5] != 0) {
            for (j = 0; j < gMenuListedItemCount; j++) {
                if (gMenuListedItemIds[j] == member->equip[5]) {
                    gMenuListedItemMembers[j] = gMenuMembers[n];
                }
            }
        }
    }
}
