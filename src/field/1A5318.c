#include "common.h"
#include "field_text.h"
#include "field_item.h"
#include "field_save.h"

typedef struct {
    s8 entry;
    s8 rank;
    s8 limit;
    u8 unk3;
} Skill;

typedef struct {
    Skill skill[6];
} Set;

typedef struct {
    u8 name[0x12];
    s8 kind;
    u8 pad13[0x34 - 0x13];
    s16 need[0x1A];
} Entry;

extern ItemRecord *gItemTable;
extern Entry *gSetSkillTable;
extern Set *gSetSkillBookTable;
extern u16 gMenuPage;
extern u8 gMsgTextColor;
extern s32 gMenuEmptySkillTexts[];
extern s32 gMenuTextTexList;

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

/* draws the name of a skill of set `id`'s book, greyed when it cannot be raised */
void MenuDrawSetSkill(s32 id, s32 index, s32 line) {
    SaveStatus *save = gSaveData;
    ItemRecord *item = gItemTable;
    Set *set = gSetSkillBookTable;
    Entry *entry = gSetSkillTable;
    s32 total;
    s32 i;

    if (id != -1) {
        item += id;
        if (item->equip == ITEM_NONE) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
        }
        set += ((ItemEquipData *) ((u8 *) gItemTable + item->equip))->effect;
        total = 0;
        for (i = 0; i < 6; i++) {
            total += set->skill[i].rank;
        }
        entry += set->skill[index].entry;
    } else if (index != id) {
        entry += index;
    }
    if (gMenuPage == 0x4110) {
        gMsgTextColor = 0xF;
        if (total < set->skill[index].limit) {
            gMsgTextColor = 0xE;
        }
        if (entry->kind == 1) {
            if (save->skillPoints < entry->need[set->skill[index].rank]) {
                gMsgTextColor = 0xE;
            }
        }
        if (entry->kind == 2) {
            if (save->magicPoints < entry->need[set->skill[index].rank]) {
                gMsgTextColor = 0xE;
            }
        }
        if (set->skill[index].rank >= 5) {
            gMsgTextColor = 0xE;
        }
    }
    if (gMenuPage == 0x5200 && set->skill[index].rank == 0) {
        gMsgTextColor = 0xE;
    }
    if (id != -1 || index != id) {
        if (id != -1 && set->skill[index].rank == 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
        } else {
            TextRender r;
    
            r.texture = &gMenuTextTexList;
            r.page = line;
            r.width = 0xD8;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x100;
            r.text = entry;
            TextRenderSjisString(&r, 0x12);
        }
    } else {
        TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
    }
    gMsgTextColor = 0xF;
}
