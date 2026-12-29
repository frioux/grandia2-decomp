#include "common.h"
#include "field_text.h"
#include "field_member.h"
#include "field_save.h"
#include "field_skill.h"

typedef struct {
    u8 pad0[0x38];
    s16 need[6]; /* points needed for each rank */
    u8 name[0x28];
} Entry;

extern Entry *gSkillTable;
extern u16 gMenuPage;
extern u8 gMsgTextColor; /* text colour */
extern s32 gMenuEmptySkillTexts[];
extern s32 gMenuTextTexList;
extern s32 gMenuLockedSkillHelpText;
extern s32 gMenuHeadingTexList;

void MenuDrawItemName(s16 item, s32 row);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);
void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member);

/* draws the names of the six things `member` wears */
void MenuDrawEquipment(s32 member, s32 row) {
    SaveMember *m = &gMembers[member];

    MenuDrawItemName(m->equip[0], row++);
    MenuDrawItemName(m->equip[1], row++);
    MenuDrawItemName(m->equip[2], row++);
    MenuDrawItemName(m->equip[3], row++);
    MenuDrawItemName(m->equip[4], row++);
    MenuDrawItemName(m->equip[5], row);
}

/* Draws the name of entry `index`, or a placeholder while variable 8 does not
 * pass the comparison with `value`. */
void MenuDrawSkillName(s32 index, u16 value) {
    Entry *entry = gSkillTable;

    entry += index;
    if (ScriptVarCompare(1, 8, value, 4) != 0) {
        TextDrawSjisProportional(gMenuLockedSkillHelpText, &gMenuHeadingTexList, 0, 0x200);
    } else {
        TextRender r;

        r.texture = &gMenuHeadingTexList;
        r.page = 0;
        r.width = 0x1E0;
        r.height = 0x18;
        r.x = 0;
        r.y = 0;
        r.stride = 0x200;
        r.text = entry->name;
        TextRenderSjisString(&r, 0x28);
    }
}

/* Lists the six skills of `member` from text line `line` on, greying the ones
 * whose next rank costs more than the points held. */
void MenuDrawSkills(s32 member, s32 line) {
    MemberSkillSet *row = gMemberSkillTable;
    SaveStatus *save = gSaveData;
    s32 i;

    row += member + 1;
    for (i = 0; i < 6; i++) {
        Entry *entry = gSkillTable;

        entry += row->skill[i].skill;
        if (gMenuPage == 0x4010) {
            s32 rank = row->skill[i].rank;

            if (save->skillPoints < entry->need[rank]) {
                gMsgTextColor = 0xE;
            } else if (rank < 5) {
                gMsgTextColor = 0xF;
            } else {
                gMsgTextColor = 0xE;
            }
        } else {
            gMsgTextColor = 0xE;
        }
        if (row->skill[i].skill == 0 || ScriptVarCompare(1, 8, row->skill[i].unlock, 4) != 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[1], &gMenuTextTexList, line++, 0x100);
        } else if (row->skill[i].rank == 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line++, 0x100);
        } else {
            MenuDrawSlotEntry(-1, row->skill[i].skill, line++, member);
        }
    }
    gMsgTextColor = 0xF;
}
