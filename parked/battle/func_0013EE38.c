/* Parked: score 130 (permuter). */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0x18];
    s32 page;
    u8 unk1C[8];
    s32 count[7];
    u8 window[8];
    u8 help[0x138];
    s32 list[0x190];
    s32 unk7C0;
} Menu;
typedef struct  {
    s32 mode;
    s32 character;
    s32 scroll[5];
    s32 cursor[5];
} Selection;
typedef struct  {
    u8 name[0x12];
    u8 text[0x28];
    u8 unk3A[0x16];
} Item;
typedef struct  {
    u8 unk0[2];
    u8 name[0x42];
    u8 text[0x28];
} Move;
extern Selection btlSelectMenuMemory;
extern Item *gItems;
extern Move *gPartyMoves;
extern u8 D_00169318[];
extern s32 D_00165DF8;
extern void TextRender(u8 *text, s32 line, s32 flags);
extern s32 TextLineFit(u8 *text, s32 length, s32 width);
extern Menu *btlUnitInfo;

void BtlCmdListTextRender(void) {
    Menu *menu = btlUnitInfo;
    s32 i;
    s32 end;
    int new_var;
    s32 count;
    s32 *list;
    s32 temp_new;
    menu->unk7C0 = 4;
    do {
        if (menu) {
            menu->page ^= 1;
        } else {
            menu->page ^= 1;
        }
        do {
        }
        while (0);
        ((void (**)()) njSetTextureSlot)[0](menu->help);
        i = menu->page * 6;
        count = menu->count[btlSelectMenuMemory.character] - btlSelectMenuMemory.scroll[btlSelectMenuMemory.character];
        list = &menu->list[btlSelectMenuMemory.scroll[btlSelectMenuMemory.character]];
        temp_new = i + 6;
        end = (count > 5) ? (temp_new) : ((menu->count[btlSelectMenuMemory.character] - btlSelectMenuMemory.scroll[btlSelectMenuMemory.character]) + i);
        if (btlSelectMenuMemory.mode == 0) {
            for (; i < end; i++, list++) {
                TextRender((u8 *) (&gItems[*list]), i, 0x112);
            }
        } else {
            for (; i < end; i++, list++) {
                if ((*list) == 0) {
                    TextRender(D_00169318, i, 0x14);
                } else {
                    TextRender(gPartyMoves[*list].name, i, 0x112);
                }
            }
        }
        ((void (**)(void *)) njSetTextureSlot)[0](menu->window);
    }
    while (0);
    if (btlSelectMenuMemory.mode == 0) {
        {
            Item *item = &gItems[menu->list[btlSelectMenuMemory.cursor[btlSelectMenuMemory.character]]];
            {
                s32 split = TextLineFit(item->text, 0x28, 0xF0);
                s32 trim;
                s32 length;
                s32 before = split - 1;
                TextRender(item->text, menu->page * 2, (item->text[before] != '|') ? (split | 0x100) : (before | 0x100));
                TextRender(&item->text[split], (menu->page * 2) | 1, (0x28 - split) | 0x100);
                for (trim = 0; item->text[0x27 - trim] <= ' '; trim++) {
                }
                length = 0x28 - trim;
                length -= split;
                if (TextLineFit(&item->text[split], length, 0xF0) < length) {
                    D_00165DF8 = 1;
                } else
                    if (menu->window) {
                    D_00165DF8 = 0;
                } else {
                    D_00165DF8 = 0;
                }
            }
            ;
        }
    } else {
        s32 move = menu->list[btlSelectMenuMemory.cursor[btlSelectMenuMemory.character]];
        if (move > 0) {
            Move *entry = &gPartyMoves[move];
            {
                s32 split = TextLineFit(entry->text, 0x28, 0xF0);
                s32 trim;
                s32 length;
                s32 before = split - 1;
                new_var = '|';
                TextRender(entry->text, menu->page * 2, (entry->text[before] != new_var) ? (split | 0x100) : (before | 0x100));
                TextRender(&entry->text[split], (menu->page * 2) | 1, (0x28 - split) | 0x100);
                for (trim = 0; entry->text[0x27 - trim] <= ' '; trim++) {
                }
                length = 0x28 - trim;
                length -= split;
                if (TextLineFit(&entry->text[split], length, 0xF0) < length) {
                    D_00165DF8 = 1;
                } else {
                    D_00165DF8 = 0;
                }
            }
            ;
        }
    }
}
