/* The window of skills, spells and items: opening it, building its pages and its input (include/btl_list.h). */
#include "common.h"
#include "btl_list.h"
#include "btl_panel.h"
#include "slots.h"

#define RELEASE (*(s32(**)(void *))njReleaseTextureSlot)
#define GIVE_BACK(slot)                                                                                                \
    {                                                                                                                  \
        if (sheet->slot > 0) {                                                                                         \
            btlSaveStatus.counts[sheet->slot]++;                                                                          \
            if (btlSaveStatus.counts[sheet->slot] < 0) {                                                                  \
                btlSaveStatus.counts[sheet->slot] = 0;                                                                    \
            } else if (btlSaveStatus.counts[sheet->slot] >= 0x64) {                                                       \
                btlSaveStatus.counts[sheet->slot] = 0x63;                                                                 \
            }                                                                                                          \
        }                                                                                                              \
        sheet->slot = item;                                                                                            \
    }

typedef struct {
    u8 data[0x30];
} TexInfo;

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    TexName *names;
    u32 count;
} TexList;

typedef struct {
    s32 n[5];
} PageCounts;

typedef struct {
    u8 unk0[0x3C];
    s32 equip[6];
} Sheet;

typedef struct {
    u8 unk0[0x10];
    s32 held;
} Pad;

extern Actor btlUnits[];
extern s32 btlUnitHeldItem[];
extern s8 btlSaveItemCounts[];
extern u8 btlListMoveTitles[][20];
extern u8 btlListItemTitles[][20];
extern u8 btlListMarkText[];
extern void *BattleAlloc(s32);
extern void TextRender(u8 *, s32, s32);
extern s32 TextWidth(u8 *, s32);
extern s32 gSpecialBattle;
extern s8 btlItemCounts101[];
extern s8 btlItemCounts201[];
extern s8 btlItemCounts301[];
extern s8 btlItemCounts701[];
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitMpCostRate[];
extern u8 btlListEmptyRowText[];
extern s32 btlCmdListTextLong;
extern s32 TextLineFit(u8 *text, s32 length, s32 width);
extern Pad btlPads;
extern void BattleFree(void *);
extern s32 SePlay(s32, s32);
extern void ActorCalcPartySheet(Actor *, Sheet *, s32);

void ListWindowCount(void);

void BtlUnitInfoInit(void) {
    btlUnitInfo = 0;
    btlSelectMenuMemory.kind = -1;
}

/* Opens the window of the skills or items: `kind` is the list (1 items), 0x10
 * to start at its top. */
void BtlUnitInfoOpen(s32 kind, Actor *actor) {
    ListWindow *menu;
    Panel *panel;
    TexInfo info;
    TexName *name;
    u32 *pixels;
    s32 i;
    s32 n;

    btlUnitInfo = BattleAlloc(0x7CC);
    menu = btlUnitInfo;
    menu->actor = actor;
    *(s32 *)&menu->state = 0;
    menu->open = 0;
    menu->age = 0;
    menu->delay = 0;
    for (i = 0; i < 4; i++) {
        if (btlUnitHeldItem[i] > 0) {
            if (btlUnits[i].life != 0xA3 && (btlUnits[i].life >= 0x80 || btlUnits[i].queued != 0xA3)) {
                if (++btlSaveItemCounts[btlUnitHeldItem[i]] >= 100) {
                    btlSaveItemCounts[btlUnitHeldItem[i]] = 99;
                }
                btlUnitHeldItem[i] = 0;
            }
        }
    }
    if (kind & 0x10) {
        btlSelectMenuMemory.page = -1;
    }
    if ((kind & 0xF) == 1) {
        if (btlSelectMenuMemory.kind != 0) {
            btlSelectMenuMemory.kind = 0;
            btlSelectMenuMemory.page = -1;
        }
    } else {
        if (btlSelectMenuMemory.kind != 1) {
            btlSelectMenuMemory.kind = 1;
            btlSelectMenuMemory.page = -1;
        }
    }
    ListWindowCount();
    if (menu->total <= 0) {
        *(s32 *)&menu->state = 0xFF;
    } else {
        PageCounts *counts = &menu->counts;

        if (btlSelectMenuMemory.page < 0) {
            s32 k;

            btlSelectMenuMemory.page = 0;
            for (k = 0; k < 5; k++) {
                btlSelectMenuMemory.cursor[k] = 0;
                btlSelectMenuMemory.top[k] = 0;
            }
        }
        /* matching quirk: a loop round the loop */
        do {
            while (counts->n[btlSelectMenuMemory.page] <= 0) {
                btlSelectMenuMemory.page++;
                if (btlSelectMenuMemory.page >= 5) {
                    btlSelectMenuMemory.page = 0;
                }
            }
        } while (0);
        panel = &menu->name;
        panel->width = 256.0f;
        panel->height = 80.0f;
        panel->z = -2.0f;
        panel->kind = 5;
        panel->alpha = 0.0f;
        panel->top[0].color = panel->top[1].color = 0xE0000020;
        panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
        panel = &menu->list;
        panel->width = 272.0f;
        panel->height = 176.0f;
        panel->z = -1.8f;
        panel->kind = 5;
        panel->alpha = 0.0f;
        panel->top[0].color = panel->top[1].color = 0xE0000020;
        panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    }
    pixels = ((u32 * (*)(s32)) * (s32 *)memAllocSlot)(0x4000);
    *pixels = 0;
    ((void (*)(TexInfo *, u32 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(&info, pixels, 0x8902, 0x100, 0x20);
    name = menu->names;
    menu->nameList.names = name;
    menu->nameList.count = 2;
    for (n = 2; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x100, 0x40800000);
    }
    name = menu->icons;
    menu->iconList.names = name;
    menu->iconList.count = 4;
    for (n = 4; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x102, 0x40800000);
    }
    name = menu->marks;
    menu->markList.names = name;
    menu->markList.count = 12;
    for (n = 12; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x110, 0x40800000);
    }
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->nameList);
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->iconList);
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->markList);
    ((void (*)(void *)) * (s32 *)memFreeSlot)(pixels);
    ((s32 (*)(TexList *)) * (s32 *)njSetTextureSlot)(&menu->nameList);
    menu->unk14 = 0;
    if (btlSelectMenuMemory.kind == 0) {
        TextRender(btlListItemTitles[btlSelectMenuMemory.page], 0, 20);
        menu->titleWidth = TextWidth(btlListItemTitles[btlSelectMenuMemory.page], 12);
    } else {
        TextRender(btlListMoveTitles[btlSelectMenuMemory.page], 0, 20);
        menu->titleWidth = TextWidth(btlListMoveTitles[btlSelectMenuMemory.page], 12);
    }
    menu->markWidth = TextWidth(btlListMarkText, 9) - TextWidth(btlListMarkText, 1) - 3;
}

void ListWindowCount(void) {
    ListWindow *menu = btlUnitInfo;
    s32 i;
    s32 k;
    s32 r;
    s32 t;

    for (r = 4; r >= 0; r--) {
        menu->counts[r] = 0;
    }
    if (btlSelectMenuMemory.kind == 0) {
        {
            s32 *list = menu->actor->sheet.equip;

            for (i = 5; i >= 0; i--) {
                if (*list++ > 0) {
                    menu->counts[4]++;
                }
            }
        }
        {
            s8 *list = btlItemCounts101;

            for (k = 99; k >= 0; k--) {
                if (*list++ > 0) {
                    menu->counts[0]++;
                }
            }
        }
        {
            s8 *list = btlItemCounts201;

            for (k = 99; k >= 0; k--) {
                if (*list++ > 0) {
                    menu->counts[1]++;
                }
            }
        }
        {
            s32 n;
            s8 *list = btlItemCounts301;

            for (n = 0; n < 200; n++) {
                if (*list++ > 0 && ((((u8 *)gItems)[gItems[n + 301].equip] >> (((MemberData *)menu->actor->data)->character - 1)) & 1)) {
                    menu->counts[2]++;
                }
            }
        }
        menu->counts[3] = 0;
        {
            s32 n;
            s8 *list = btlItemCounts701;

            for (n = 0; n < 100; n++) {
                if (*list++ > 0 && ((((u8 *)gItems)[gItems[n + 701].equip] >> (((MemberData *)menu->actor->data)->character - 1)) & 1)) {
                    menu->counts[3]++;
                }
            }
        }
    } else {
        ListSpell *move;
        s32 points;

        if (menu->actor->sheet.egg >= 700) {
            move = btlEggSpells[menu->actor->sheet.egg - 700].spells;
            for (i = 0; i < 6; i++) {
                if ((move++)->id > 0) {
                    menu->counts[1]++;
                }
            }
            for (; i < 12; i++) {
                if ((move++)->id > 0) {
                    menu->counts[2]++;
                }
            }
            for (; i < 18; i++) {
                if ((move++)->id > 0) {
                    menu->counts[3]++;
                }
            }
        }
        move = btlChrSkills[((MemberData *)menu->actor->data)->character].moves;
        points = (btlSaveStatus.points[0] << 8) + btlSaveStatus.points[1];
        if (gSpecialBattle >= 0x65 && gSpecialBattle < 0x6A) {
            if (gSpecialBattle < 0x68) {
                move = btlChrSkills[gSpecialBattle - 93].moves;
            } else {
                move = btlChrSkills[gSpecialBattle - 92].moves;
            }
        }
        for (i = 5; i >= 0; i--, move++) {
            if (move->id > 0 && (points >= move->cost || move->count > 0)) {
                menu->counts[0]++;
            }
        }
    }
    menu->total = 0;
    for (t = 0; t < 5; t++) {
        if (menu->counts[t] > 0) {
            menu->total++;
        }
    }
}

/* Lists the entries of the page that is open; 0x100 is added to the count of
 * those that cannot be used. */
void BtlCmdListBuild(void) {
    ListWindow *menu = btlUnitInfo;
    s32 *counts = menu->flags;
    s32 i;

    {
        s32 *p = counts;
        s32 k;

        for (k = 200; k > 0; k--) {
            *p++ = 0;
        }
    }
    if (btlSelectMenuMemory.kind == 0) {
        s32 n = 0;

        if (btlSelectMenuMemory.page == 4) {
            s32 j;
            s32 *list = menu->items;
            s32 *items = menu->actor->sheet.equip;

            for (j = 0; j < 6; j++) {
                if (items[j] > 0) {
                    *list++ = items[j];
                    menu->flags[n] = 1;
                    if (gItems[items[j]].use == 0xFFFFFFFF) {
                        menu->flags[n] = 0x101;
                    }
                    n++;
                }
            }
        } else if (btlSelectMenuMemory.page < 2) {
            s32 first;
            s32 last;
            s8 *held;

            switch (btlSelectMenuMemory.page) {
            case 0:
                first = 101;
                last = 200;
                break;
            case 1:
                first = 201;
                last = 300;
                break;
            }
            held = &btlSaveItemCounts[first];
            for (; first <= last; first++, held++) {
                if (*held > 0) {
                    menu->items[n] = first;
                    counts[n] = 1;
                    n++;
                }
            }
        } else {
            s32 first;
            s32 last;
            s8 *held;

            switch (btlSelectMenuMemory.page) {
            case 2:
                first = 301;
                last = 500;
                break;
            case 3:
                first = 701;
                last = 800;
                break;
            }
            held = &btlSaveItemCounts[first];
            for (; first <= last; first++, held++) {
                if (*held > 0 && (((u8 *)gItems)[gItems[first].equip] >> (((MemberData *)menu->actor->data)->character - 1)) & 1) {
                    menu->items[n] = first;
                    counts[n] = 1;
                    n++;
                }
            }
        }
    } else {
        s32 n = 0;

        switch (btlSelectMenuMemory.page) {
        case 0: {
            s32 *list = menu->items;
            ListSpell *move = btlChrSkills[((MemberData *)menu->actor->data)->character].moves;

            if (gSpecialBattle >= 0x65 && gSpecialBattle < 0x6A) {
                if (gSpecialBattle < 0x68) {
                    move = btlChrSkills[gSpecialBattle - 93].moves;
                } else {
                    move = btlChrSkills[gSpecialBattle - 92].moves;
                }
            }
            for (i = 0; i < 6; i++, move++) {
                if (move->id > 0) {
                    if (move->count > 0) {
                        *list++ = move->id;
                        counts[n] = move->count;
                        if ((s32)((f32 (*)(f32)) * (s32 *)floorfSlot)(
                                gPartyMoves[move->id].cost * btlUnitSpCostRate[menu->actor->index] + 0.001f) >
                                menu->actor->sheet.sp ||
                            (menu->actor->sheet.status & 0x40)) {
                            counts[n] += 0x100;
                        }
                    } else {
                        *list++ = 0;
                        counts[n] = 0x100;
                    }
                    n++;
                }
            }
            break;
        }
        case 1:
        case 2:
        case 3:
            if (menu->actor->sheet.egg >= 700) {
                ListSpell *move = btlEggSpells[menu->actor->sheet.egg - 700].spells;
                s32 *list = menu->items;

                if (btlSelectMenuMemory.page == 2) {
                    move += 6;
                }
                if (btlSelectMenuMemory.page == 3) {
                    move += 12;
                }
                for (i = 0; i < 6; i++, move++) {
                    if (move->id > 0) {
                        if (move->count > 0) {
                            *list++ = move->id;
                            menu->flags[n] = move->count;
                            if ((s32)((f32 (*)(f32)) * (s32 *)floorfSlot)(
                                    gPartyMoves[move->id].cost * btlUnitMpCostRate[menu->actor->index] + 0.001f) >
                                    menu->actor->sheet.mp ||
                                (menu->actor->sheet.status & 0x20) || (menu->actor->options & 0x800)) {
                                menu->flags[n] += 0x100;
                            }
                        } else {
                            *list++ = 0;
                            menu->flags[n] = 0x100;
                        }
                        n++;
                    }
                }
            }
            break;
        }
    }
}

/* Renders the page of six names that is in view and the chosen one's text. */
void BtlCmdListTextRender(void) {
    ListWindow *menu = btlUnitInfo;
    s32 *list;
    s32 end;
    s32 i;

    menu->delay = 4;
    menu->bank ^= 1;
    ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)(&menu->markList);
    i = menu->bank * 6;
    list = &menu->items[btlSelectMenuMemory.top[btlSelectMenuMemory.page]];
    end = menu->counts[btlSelectMenuMemory.page] - btlSelectMenuMemory.top[btlSelectMenuMemory.page] <= 5
              ? menu->counts[btlSelectMenuMemory.page] - btlSelectMenuMemory.top[btlSelectMenuMemory.page] + i
              : i + 6;
    if (btlSelectMenuMemory.kind == 0) {
        for (; i < end; i++, list++) {
            TextRender(gItems[*list].name, i, 0x112);
        }
    } else {
        for (; i < end; i++, list++) {
            if (*list == 0) {
                TextRender(btlListEmptyRowText, i, 0x14);
            } else {
                TextRender(gPartyMoves[*list].name, i, 0x112);
            }
        }
    }
    ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)(&menu->iconList);
    if (btlSelectMenuMemory.kind == 0) {
        ItemRecord *item = &gItems[menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]]];
        s32 split = TextLineFit(item->help, 40, 240);
        s32 length;
        s32 trim;

        TextRender(item->help, menu->bank * 2, (item->help[split - 1] != '|' ? split : split - 1) | 0x100);
        TextRender(&item->help[split], (menu->bank * 2) | 1, (40 - split) | 0x100);
        for (trim = 0; item->help[39 - trim] <= ' '; trim++) {
        }
        length = 40 - trim;
        length -= split;
        if (TextLineFit(&item->help[split], length, 240) < length) {
            btlCmdListTextLong = 1;
        } else {
            btlCmdListTextLong = 0;
        }
    } else {
        s32 index = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];

        if (index > 0) {
            PartyMove *move = &gPartyMoves[index];
            s32 split = TextLineFit(move->text, 40, 240);
            s32 length;
            s32 trim;

            TextRender(move->text, menu->bank * 2, (move->text[split - 1] != '|' ? split : split - 1) | 0x100);
            TextRender(&move->text[split], (menu->bank * 2) | 1, (40 - split) | 0x100);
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

s32 ListWindowUpdate(void) {
    ListWindow *menu = btlUnitInfo;
    Actor *actor;
    Sheet *sheet;
    s32 result;
    s32 cursor;
    s32 top;
    s32 count;
    s32 item;
    s32 type;

    if (menu->state.value == 0xFF) {
        RELEASE(&menu->nameList);
        RELEASE(&menu->iconList);
        RELEASE(&menu->markList);
        if (menu->total <= 0) {
            result = -1;
        } else if (btlSelectMenuMemory.kind == 0) {
            actor = menu->actor;
            actor->command = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
            if ((u32)(btlSelectMenuMemory.page - 2) < 2) {
                type = ((MemberData *)actor->data)->record;
                sheet = (Sheet *)&actor->sheet.name;
                item = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
                btlSaveStatus.counts[item]--;
                result = 3;
                switch ((s8)(gItems[item].type - 4)) {
                case 0:
                    GIVE_BACK(equip[0]);
                    break;
                case 1:
                    GIVE_BACK(equip[1]);
                    break;
                case 2:
                    GIVE_BACK(equip[2]);
                    break;
                case 3:
                    GIVE_BACK(equip[3]);
                    break;
                case 4:
                    GIVE_BACK(equip[4]);
                    break;
                case 5:
                    GIVE_BACK(equip[5]);
                    break;
                }
                ActorCalcPartySheet(menu->actor, sheet, type);
            } else {
                result = 2;
                if (btlSelectMenuMemory.page < 4) {
                    btlSaveStatus.counts[actor->command]--;
                    btlUnitHeldItem[menu->actor->index] = menu->actor->command;
                }
            }
        } else {
            result = 1;
            menu->actor->command = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
            menu->actor->level = menu->flags[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
        }
        BattleFree(menu);
        btlUnitInfo = 0;
        return result;
    }
    if ((u32)(menu->state.value - 0x10) < 0x10) {
        if (menu->delay > 0) {
            menu->delay--;
            return 0;
        }
        cursor = btlSelectMenuMemory.cursor[btlSelectMenuMemory.page];
        top = btlSelectMenuMemory.top[btlSelectMenuMemory.page];
        if (btlPads.held & 0x30000) {
            if (menu->total < 2) {
                return 0;
            }
            SePlay(5, 0);
            if (btlPads.held & 0x20000) {
                do {
                    if (--btlSelectMenuMemory.page < 0) {
                        btlSelectMenuMemory.page = btlSelectMenuMemory.kind == 0 ? 4 : 3;
                    }
                } while (menu->counts[btlSelectMenuMemory.page] <= 0);
            } else {
                do {
                    btlSelectMenuMemory.page++;
                    if (btlSelectMenuMemory.page >= (btlSelectMenuMemory.kind == 0 ? 5 : 4)) {
                        btlSelectMenuMemory.page = 0;
                    }
                } while (menu->counts[btlSelectMenuMemory.page] <= 0);
            }
            menu->state.value = 0x30;
            menu->name.alpha = menu->list.alpha = 0.0f;
            njSetTexture(&menu->nameList);
            menu->unk14 ^= 1;
            if (btlSelectMenuMemory.kind == 0) {
                TextRender(btlListItemTitles[btlSelectMenuMemory.page], menu->unk14, 0x14);
                menu->titleWidth = TextWidth(btlListItemTitles[btlSelectMenuMemory.page], 0xC);
            } else {
                TextRender(btlListMoveTitles[btlSelectMenuMemory.page], menu->unk14, 0x14);
                menu->titleWidth = TextWidth(btlListMoveTitles[btlSelectMenuMemory.page], 0xC);
            }
            return 0;
        }
        if (btlPads.held & 0x10) {
            if (cursor > 0) {
                cursor--;
                if (cursor < top) {
                    top -= 6;
                    if (top < 0) {
                        top = 0;
                    }
                }
            }
        } else if (btlPads.held & 0x20) {
            count = menu->counts[btlSelectMenuMemory.page];
            if (cursor < count - 1) {
                cursor++;
                if (top + 5 < cursor) {
                    top += 6;
                    if (top >= count) {
                        top -= 6;
                    }
                }
            }
        } else if (btlPads.held & 0x40) {
            if (cursor > 0) {
                top -= 6;
                cursor -= 6;
                if (top < 0) {
                    top = 0;
                }
                if (cursor < 0) {
                    cursor = 0;
                }
            }
        } else if (btlPads.held & 0x80) {
            count = menu->counts[btlSelectMenuMemory.page];
            if (cursor < count - 1) {
                top += 6;
                cursor += 6;
                if (cursor >= count) {
                    cursor = count - 1;
                }
                if (top >= count) {
                    top -= 6;
                }
            }
        }
        if (cursor != btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]) {
            SePlay(1, 0);
            btlSelectMenuMemory.cursor[btlSelectMenuMemory.page] = cursor;
            btlSelectMenuMemory.top[btlSelectMenuMemory.page] = top;
            BtlCmdListTextRender();
            menu->open = 0;
            menu->age = 0;
        }
        if (btlPads.held & 6) {
            if (btlPads.held & 2) {
                SePlay(3, 0);
                menu->total = 0;
            } else {
                if (menu->counts[btlSelectMenuMemory.page] == 0 || (menu->flags[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]] & 0x100)) {
                    SePlay(8, 0);
                    return 0;
                }
                SePlay(2, 0);
            }
            menu->state.value = 0x20;
        }
    }
    return 0;
}
