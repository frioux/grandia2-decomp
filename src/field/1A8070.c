#include "common.h"

typedef struct {
    s8 id;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

/* where the cursor is on each page of the menu */
typedef struct {
    u8 pad0[0x60];
    s32 member;
    s32 slot;
    s32 set;
    s32 skill;
    s32 item;
    s32 part;
} MenuState;

extern MenuState D_002372C0;
extern s32 D_002373A0[]; /* the party's members */
extern u16 D_002397EC;   /* the page shown */
extern Row *D_0023A380;  /* by member, after a header of the same size */
extern s32 D_002468C0[]; /* the items listed */
extern s32 D_00246908[]; /* the skill sets listed */

void MenuDrawItemName(s32 item, s32 page);
void MenuDrawItemHelp(s32 item, s32 page);
void func_001A4E50(s32 item, s32 index);
void MenuDrawSlotColumn(s32 item, s32 page, s32 count, s32 arg);
void MenuDrawSkillName(s8 id, u16 arg1);
void MenuDrawSkills(s32 member, s32 page);
void MenuDrawSetSkillName(s32 set, s32 index);
void func_001A5818(s32 set, s32 group, s32 first);

/* Draws the texts of whatever the cursor is on: a member's skill, a skill set
 * or an item. */
void func_001A8070(void) {
    s32 part = D_002372C0.part;
    s32 set = D_002372C0.set;
    s32 skill = D_002372C0.skill;
    s32 member = D_002373A0[D_002372C0.member];
    s32 item = D_002372C0.item;
    Row *row = D_0023A380;
    s32 slot = D_002372C0.slot;
    s32 page;

    row += member + 1;
    switch (D_002397EC) {
    case 0x4010:
        MenuDrawSkills(member, 4);
        MenuDrawSkillName(row->slots[slot].id, row->slots[slot].unk2);
        break;
    case 0x4110:
        MenuDrawItemName(D_00246908[set], 2);
        func_001A5818(D_00246908[set], 0, 4);
        /* matching quirk: a test of set after the calls, both ways alike */
        if (set == 0) {
            page = 0xE;
        } else {
            page = 0xE;
        }
        MenuDrawItemHelp(D_00246908[set], page);
        MenuDrawSetSkillName(D_00246908[set], skill);
        break;
    case 0x4210:
        MenuDrawItemName(D_002468C0[item], 2);
        MenuDrawSlotColumn(D_002468C0[item], part / 6, 4, -1);
        MenuDrawItemHelp(D_002468C0[item], 0xE);
        func_001A4E50(D_002468C0[item], part);
        break;
    }
}
