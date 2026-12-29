#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x18];
    s32 page;
    u8 unk1C[8];
    s32 count[7];
    u8 window[8];
    u8 help[0x138];
    s32 list[0x190];
    s32 unk7C0;
} Menu;
typedef struct {
    s32 mode;
    s32 character;
    s32 scroll[5];
    s32 cursor[5];
} Selection;
typedef struct {
    u8 name[0x12];
    u8 text[0x28];
    u8 unk3A[0x16];
} Item;
typedef struct {
    u8 unk0[2];
    u8 name[0x42];
    u8 text[0x28];
} Move;
extern Selection btlSelectMenuMemory;
extern Item *gItems;
extern Move *gPartyMoves;
extern u8 D_00169318[];
extern s32 btlCmdListTextLong;
extern void TextRender(u8 *text, s32 line, s32 flags);
extern s32 TextLineFit(u8 *text, s32 length, s32 width);
extern Menu *btlUnitInfo;

/* Renders the page of six names that is in view and the chosen one's text. */
void BtlCmdListTextRender(void) {
    Menu *menu = btlUnitInfo;
    s32 *list;
    s32 end;
    s32 i;

    menu->unk7C0 = 4;
    menu->page ^= 1;
    ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)(menu->help);
    i = menu->page * 6;
    list = &menu->list[btlSelectMenuMemory.scroll[btlSelectMenuMemory.character]];
    end = menu->count[btlSelectMenuMemory.character] - btlSelectMenuMemory.scroll[btlSelectMenuMemory.character] <= 5
              ? menu->count[btlSelectMenuMemory.character] - btlSelectMenuMemory.scroll[btlSelectMenuMemory.character] + i
              : i + 6;
    if (btlSelectMenuMemory.mode == 0) {
        for (; i < end; i++, list++) {
            TextRender(gItems[*list].name, i, 0x112);
        }
    } else {
        for (; i < end; i++, list++) {
            if (*list == 0) {
                TextRender(D_00169318, i, 0x14);
            } else {
                TextRender(gPartyMoves[*list].name, i, 0x112);
            }
        }
    }
    ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)(menu->window);
    if (btlSelectMenuMemory.mode == 0) {
        Item *item = &gItems[menu->list[btlSelectMenuMemory.cursor[btlSelectMenuMemory.character]]];
        s32 split = TextLineFit(item->text, 40, 240);
        s32 length;
        s32 trim;

        TextRender(item->text, menu->page * 2, (item->text[split - 1] != '|' ? split : split - 1) | 0x100);
        TextRender(&item->text[split], (menu->page * 2) | 1, (40 - split) | 0x100);
        for (trim = 0; item->text[39 - trim] <= ' '; trim++) {
        }
        length = 40 - trim;
        length -= split;
        if (TextLineFit(&item->text[split], length, 240) < length) {
            btlCmdListTextLong = 1;
        } else {
            btlCmdListTextLong = 0;
        }
    } else {
        s32 index = menu->list[btlSelectMenuMemory.cursor[btlSelectMenuMemory.character]];

        if (index > 0) {
            Move *move = &gPartyMoves[index];
            s32 split = TextLineFit(move->text, 40, 240);
            s32 length;
            s32 trim;

            TextRender(move->text, menu->page * 2, (move->text[split - 1] != '|' ? split : split - 1) | 0x100);
            TextRender(&move->text[split], (menu->page * 2) | 1, (40 - split) | 0x100);
            for (trim = 0; move->text[39 - trim] <= ' '; trim++) {
            }
            length = 40 - trim;
            length -= split;
            if (TextLineFit(&move->text[split], length, 240) < length) {
                btlCmdListTextLong = 1;
            } else {
                btlCmdListTextLong = 0;
            }
        }
    }
}
