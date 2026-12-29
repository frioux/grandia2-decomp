#include "common.h"
#include "field_menu_state.h"

typedef struct {
    s8 id;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 gMenuMembers[]; /* the party's members */
extern u16 gMenuPage;   /* the page shown */
extern Row *gMemberSkillTable;  /* by member, after a header of the same size */
extern s32 gMenuListedItemIds[]; /* the items listed */
extern s32 gOwnedSetSkillIds[]; /* the skill sets listed */

void MenuDrawItemName(s32 item, s32 page);
void MenuDrawItemHelp(s32 item, s32 page);
void MenuDrawSlotSkillHelp(s32 item, s32 index);
void MenuDrawSlotColumn(s32 item, s32 page, s32 count, s32 arg);
void MenuDrawSkillName(s8 id, u16 arg1);
void MenuDrawSkills(s32 member, s32 page);
void MenuDrawSetSkillName(s32 set, s32 index);
void MenuDrawSetSkillColumn(s32 set, s32 group, s32 first);

/* Draws the texts of whatever the cursor is on: a member's skill, a skill set
 * or an item. */
void MenuSetSkillSetupHelp(void) {
    s32 part = gMenuState.upgrade.part;
    s32 set = gMenuState.upgrade.set;
    s32 skill = gMenuState.upgrade.skill;
    s32 member = gMenuMembers[gMenuState.upgrade.member];
    s32 item = gMenuState.upgrade.item;
    Row *row = gMemberSkillTable;
    s32 slot = gMenuState.upgrade.slot;
    s32 page;

    row += member + 1;
    switch (gMenuPage) {
    case 0x4010:
        MenuDrawSkills(member, 4);
        MenuDrawSkillName(row->slots[slot].id, row->slots[slot].unk2);
        break;
    case 0x4110:
        MenuDrawItemName(gOwnedSetSkillIds[set], 2);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[set], 0, 4);
        /* matching quirk: a test of set after the calls, both ways alike */
        if (set == 0) {
            page = 0xE;
        } else {
            page = 0xE;
        }
        MenuDrawItemHelp(gOwnedSetSkillIds[set], page);
        MenuDrawSetSkillName(gOwnedSetSkillIds[set], skill);
        break;
    case 0x4210:
        MenuDrawItemName(gMenuListedItemIds[item], 2);
        MenuDrawSlotColumn(gMenuListedItemIds[item], part / 6, 4, -1);
        MenuDrawItemHelp(gMenuListedItemIds[item], 0xE);
        MenuDrawSlotSkillHelp(gMenuListedItemIds[item], part);
        break;
    }
}
