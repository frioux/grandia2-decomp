#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 item[6];
    u8 pad4C[0x20];
} Member;

extern Member *gMembers;

typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} TextRender;

typedef struct {
    u8 pad0[0x38];
    s16 need[6]; /* points needed for each rank */
    u8 name[0x28];
} Entry;

typedef struct {
    s8 entry;
    s8 rank;
    u16 value;
} Slot;

typedef struct {
    Slot slot[6];
} Row;

typedef struct {
    u8 pad0[8];
    s32 points;
} Save;

extern Entry *gSkillTable;
extern Row *gMemberSkillTable;
extern Save *gSaveData;
extern u16 gMenuPage;
extern u8 gMsgTextColor; /* text colour */
extern s32 gMenuEmptySkillTexts[];
extern s32 gMenuTextTexList;
extern s32 gMenuLockedSkillHelpText;
extern s32 gMenuHeadingTexList;

void MenuDrawItemName(s16 item, s32 row);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void TextRenderSjisString(TextRender *render, s32 length);
void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);
void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member);

void MenuDrawEquipment(s32 member, s32 row) {
    Member *m = &gMembers[member];

    MenuDrawItemName(m->item[0], row++);
    MenuDrawItemName(m->item[1], row++);
    MenuDrawItemName(m->item[2], row++);
    MenuDrawItemName(m->item[3], row++);
    MenuDrawItemName(m->item[4], row++);
    MenuDrawItemName(m->item[5], row);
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
    Row *row = gMemberSkillTable;
    Save *save = gSaveData;
    s32 i;

    row += member + 1;
    for (i = 0; i < 6; i++) {
        Entry *entry = gSkillTable;

        entry += row->slot[i].entry;
        if (gMenuPage == 0x4010) {
            s32 rank = row->slot[i].rank;

            if (save->points < entry->need[rank]) {
                gMsgTextColor = 0xE;
            } else if (rank < 5) {
                gMsgTextColor = 0xF;
            } else {
                gMsgTextColor = 0xE;
            }
        } else {
            gMsgTextColor = 0xE;
        }
        if (row->slot[i].entry == 0 || ScriptVarCompare(1, 8, row->slot[i].value, 4) != 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[1], &gMenuTextTexList, line++, 0x100);
        } else if (row->slot[i].rank == 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line++, 0x100);
        } else {
            MenuDrawSlotEntry(-1, row->slot[i].entry, line++, member);
        }
    }
    gMsgTextColor = 0xF;
}
