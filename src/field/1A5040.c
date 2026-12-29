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

extern Entry *D_0023A37C;
extern Row *D_0023A380;
extern Save *gSaveData;
extern u16 gMenuPage;
extern u8 gMsgTextColor; /* text colour */
extern s32 D_002388E0[];
extern s32 gMenuTextTexList;
extern s32 D_002388EC;
extern s32 gMenuHeadingTexList;

void MenuDrawItemName(s16 item, s32 row);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void TextDrawProportional(TextRender *render, s32 length);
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
    Entry *entry = D_0023A37C;

    entry += index;
    if (ScriptVarCompare(1, 8, value, 4) != 0) {
        TextDrawSjisProportional(D_002388EC, &gMenuHeadingTexList, 0, 0x200);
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
        TextDrawProportional(&r, 0x28);
    }
}

/* Lists the six skills of `member` from text line `line` on, greying the ones
 * whose next rank costs more than the points held. */
void MenuDrawSkills(s32 member, s32 line) {
    Row *row = D_0023A380;
    Save *save = gSaveData;
    s32 i;

    row += member + 1;
    for (i = 0; i < 6; i++) {
        Entry *entry = D_0023A37C;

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
            TextDrawSjisProportional(D_002388E0[1], &gMenuTextTexList, line++, 0x100);
        } else if (row->slot[i].rank == 0) {
            TextDrawSjisProportional(D_002388E0[0], &gMenuTextTexList, line++, 0x100);
        } else {
            MenuDrawSlotEntry(-1, row->slot[i].entry, line++, member);
        }
    }
    gMsgTextColor = 0xF;
}
