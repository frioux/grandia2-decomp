#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x78];
    s32 choice;
    s32 flags;
} ChoiceActor;

typedef struct {
    s32 unk0[4];
    s32 type;
} Info;

typedef struct {
    u8 unk0[0x3C];
    s32 equip[6];
} Sheet;

typedef struct {
    s32 index;
    u8 unk4[0x74];
    s32 choice;
    s32 choiceFlags;
    u8 unk80[0xA0];
    Info *info;
    Sheet sheet;
} Member;

/* A state word; as a union its stores keep their place among the others. */
typedef union {
    s32 value;
    u8 bytes[4];
} StateWord;

typedef struct {
    StateWord state;
    s32 time;
    u8 unk8[8];
    Member *actor;
    s32 buffer;
    u8 unk18[4];
    s32 unk1C;
    s32 unk20;
    s32 counts[5];
    u8 texture0[8];
    u8 texture1[8];
    u8 texture2[8];
    u8 unk50[0xE8];
    f32 unk138;
    u8 unk13C[0x28];
    f32 unk164;
    u8 unk168[0x18];
    s32 items[200];
    s32 flags[200];
    s32 delay;
    s32 unk7C4;
    s32 width;
} Select;

typedef struct {
    s32 mode;
    s32 page;
    s32 top[5];
    s32 cursor[5];
} Cursor;

typedef struct {
    u8 unk0[0x10];
    s32 held;
} Pad;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];
} Save;

typedef struct {
    u8 unk0[0x3A];
    u8 kind;
    u8 unk3B[0x15];
} Item;

extern Select *btlUnitInfo;
extern Cursor btlSelectMenuMemory;
extern Pad btlPads;
extern Save btlOptions;
extern s32 btlUnitHeldItem[];
extern char D_00169260[][0x14];
extern char D_001692B0[][0x14];
extern Item *gItems;
extern void BattleFree(void *);
extern s32 SePlay(s32, s32);
extern void TextRender(char *, s32, s32);
extern s32 TextWidth(char *, s32);
extern void BtlCmdListTextRender(void);
extern void ActorCalcPartySheet(Member *, Sheet *, s32);

#define RELEASE (*(s32(**)(void *))njReleaseTextureSlot)

#define GIVE_BACK(slot)                                                                                                \
    {                                                                                                                  \
        if (sheet->slot > 0) {                                                                                         \
            btlOptions.counts[sheet->slot]++;                                                                          \
            if (btlOptions.counts[sheet->slot] < 0) {                                                                  \
                btlOptions.counts[sheet->slot] = 0;                                                                    \
            } else if (btlOptions.counts[sheet->slot] >= 0x64) {                                                       \
                btlOptions.counts[sheet->slot] = 0x63;                                                                 \
            }                                                                                                          \
        }                                                                                                              \
        sheet->slot = item;                                                                                            \
    }

s32 ListWindowUpdate(void) {
    Select *menu = btlUnitInfo;
    Member *actor;
    Sheet *sheet;
    s32 result;
    s32 cursor;
    s32 top;
    s32 count;
    s32 item;
    s32 type;

    if (menu->state.value == 0xFF) {
        RELEASE(menu->texture0);
        RELEASE(menu->texture1);
        RELEASE(menu->texture2);
        if (menu->time <= 0) {
            result = -1;
        } else if (btlSelectMenuMemory.mode == 0) {
            actor = menu->actor;
            actor->choice = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
            if ((u32)(btlSelectMenuMemory.page - 2) < 2) {
                type = actor->info->type;
                sheet = &actor->sheet;
                item = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
                btlOptions.counts[item]--;
                result = 3;
                switch ((s8)(gItems[item].kind - 4)) {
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
                    btlOptions.counts[actor->choice]--;
                    btlUnitHeldItem[menu->actor->index] = menu->actor->choice;
                }
            }
        } else {
            result = 1;
            menu->actor->choice = menu->items[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
            menu->actor->choiceFlags = menu->flags[btlSelectMenuMemory.cursor[btlSelectMenuMemory.page]];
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
            if (menu->time < 2) {
                return 0;
            }
            SePlay(5, 0);
            if (btlPads.held & 0x20000) {
                do {
                    if (--btlSelectMenuMemory.page < 0) {
                        btlSelectMenuMemory.page = btlSelectMenuMemory.mode == 0 ? 4 : 3;
                    }
                } while (menu->counts[btlSelectMenuMemory.page] <= 0);
            } else {
                do {
                    btlSelectMenuMemory.page++;
                    if (btlSelectMenuMemory.page >= (btlSelectMenuMemory.mode == 0 ? 5 : 4)) {
                        btlSelectMenuMemory.page = 0;
                    }
                } while (menu->counts[btlSelectMenuMemory.page] <= 0);
            }
            menu->state.value = 0x30;
            menu->unk138 = menu->unk164 = 0.0f;
            njSetTexture(menu->texture0);
            menu->buffer ^= 1;
            if (btlSelectMenuMemory.mode == 0) {
                TextRender(D_001692B0[btlSelectMenuMemory.page], menu->buffer, 0x14);
                menu->width = TextWidth(D_001692B0[btlSelectMenuMemory.page], 0xC);
            } else {
                TextRender(D_00169260[btlSelectMenuMemory.page], menu->buffer, 0x14);
                menu->width = TextWidth(D_00169260[btlSelectMenuMemory.page], 0xC);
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
            menu->unk1C = 0;
            menu->unk20 = 0;
        }
        if (btlPads.held & 6) {
            if (btlPads.held & 2) {
                SePlay(3, 0);
                menu->time = 0;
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
