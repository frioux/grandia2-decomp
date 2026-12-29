#include "common.h"
#include "field_debug.h"
#include "field_draw.h"

#define ITEM_COUNT 800

typedef struct {
    u32 playFrames;
    u32 gold;
    u32 skillPoints;
    u32 magicPoints;
    u32 encounters;
    u32 escapes;
    u32 defeats;
    u32 continues;
    u8 pad20[3];
    s8 ai;
    s8 itemCount[ITEM_COUNT];
} SaveStatus;

typedef struct {
    s32 line;
    s32 column;
} Cursor;

extern SaveStatus *gSaveData;
extern Cursor gDebugCursor;
extern s32 PlayTimeSessionSeconds(void); /* seconds since the save was loaded */

/* prints the save data's counters and play time, with the edit cursor */
void DebugSaveTotalsDraw(void) {
    SaveStatus *status = gSaveData;
    u32 seconds;

    seconds = status->playFrames + PlayTimeSessionSeconds() * 30;
    if (seconds > 0x66FF2E2) {
        seconds = 0x66FF2E2;
    }
    seconds /= 30;
    njPrint(0x20013, STR_0023DFF8, status->gold);
    njPrint(0x20014, STR_0023E010, status->skillPoints);
    njPrint(0x20015, STR_0023E028, status->magicPoints);
    njPrint(0x20016, STR_0023E040, status->ai);
    njPrint(0x20017, STR_0023E058, status->encounters);
    njPrint(0x20018, STR_0023E070, status->escapes);
    njPrint(0x20019, STR_0023E088, status->defeats);
    njPrint(0x2001A, STR_0023E0A0, status->continues);
    njPrint(0x2001B, STR_0023E0B8, seconds / 3600, seconds / 60 % 60, seconds % 60);
    njPrintColor(0xFFC0C000);
    if (gDebugCursor.line != 8) {
        njPrintC((((gDebugCursor.column + 0x10) << 16) | (gDebugCursor.line + 0x13)) + 1, STR_0023E0D8);
    } else if (gDebugCursor.column < 3) {
        njPrintC((((gDebugCursor.column + 0x10) << 16) | 0x1B) + 1, STR_0023E0D8);
    } else if (gDebugCursor.column < 5) {
        njPrintC((((gDebugCursor.column + 0x11) << 16) | 0x1B) + 1, STR_0023E0D8);
    } else if (gDebugCursor.column < 7) {
        njPrintC((((gDebugCursor.column + 0x12) << 16) | 0x1B) + 1, STR_0023E0D8);
    }
    njPrintColor(0xFFC0C0C0);
}

/* One item of the item file; the two offsets are from the file's start. */
typedef struct {
    u8 pad0[0x3A];
    s8 type;
    s8 rare;
    u8 icon;
    u8 pad3D[3];
    s32 gold;
    u32 equip; /* offset of its EquipData, or -1 */
    u32 use;   /* offset of its UseData, or -1 */
    u8 pad4C[4];
} Item;

typedef struct {
    u8 pad0[2];
    s16 attack;
    s16 defence;
    s16 action;
    s16 move;
    s8 antiKind;
    s8 resistFire;
    s8 resistWind;
    s8 resistEarth;
    s8 resistThunder;
    s8 resistIce;
    s8 status;
    s8 statusRate;
    s8 fire;
    s8 wind;
    s8 earth;
    s8 thunder;
    s8 blizzard;
    s8 water;
    s8 bomb;
    s8 forest;
    u8 effect;
} EquipData;

typedef struct {
    s8 type;
    s8 target;
    s16 power;
    s16 scope;
    s16 ipSpeed0;
    s16 ipSpeed1;
    s8 effect;
    u8 padB;
    s8 antiKind;
    s8 down;
    s16 ipDamage;
    s16 ipCancel;
    s16 knockBack;
    s8 attackType;
    s8 attackPower;
    s8 status;
    s8 statusRate;
    s8 attack;
    s8 defence;
    s8 action;
    s8 move;
    s8 destroy;
    u8 useEffect;
} UseData;

typedef struct {
    s32 use; /* show the UseData, not the EquipData */
} ItemView;

extern s32 gDebugItem; /* the item shown */
extern ItemView gDebugItemView;
extern s8 D_00246600;
extern u8 *gItemTable; /* the item file */
extern NJS_TEXLIST gMenuTextTexList;

void MenuDrawWindow(MenuWindow *window, s32 style);
void MenuDrawItemName(s32 item, s32 row);

/* Picks the item and changes how many of it the save has. */
void DebugItemCountsInput(void) {
    SaveStatus *save = gSaveData;

    if (gFieldPad->pressed & PAD_LEFT) {
        gDebugItem--;
    }
    if (gFieldPad->pressed & PAD_RIGHT) {
        gDebugItem++;
    }
    if (gFieldPad->pressed & PAD_UP) {
        save->itemCount[gDebugItem]++;
    }
    if (gFieldPad->pressed & PAD_DOWN) {
        save->itemCount[gDebugItem]--;
    }
    if (save->itemCount[gDebugItem] < 0) {
        save->itemCount[gDebugItem] = 0;
    }
    if (save->itemCount[gDebugItem] >= 100) {
        save->itemCount[gDebugItem] = 99;
    }
    if (gFieldPad->pressed & PAD_X) {
        gDebugItemView.use ^= 1;
    }
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_TRIGGER_L) {
            D_00246600 = 0;
        }
    } else {
        if (gFieldPad->pressed & PAD_TRIGGER_R) {
            gDebugItem += 50;
        }
        if (gFieldPad->pressed & PAD_TRIGGER_L) {
            gDebugItem -= 50;
        }
    }
    if (gDebugItem < 0) {
        gDebugItem = ITEM_COUNT - 1;
    }
    if (gDebugItem >= ITEM_COUNT) {
        gDebugItem = 0;
    }
    if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT | PAD_TRIGGER_R)) {
        MenuDrawItemName(gDebugItem, 0);
    }
}

/* The item page: one item's record and its equipment or use data. */
void DebugItemCountsDraw(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim[] = {{0x100, 0x18, 0, 0, 0, 0, 0xFF, 0xC0, 0, 0}};
    MenuWindow window = {1, 0x240, 0x18, 32.0f, 408.0f, 1.0f, -32.0f};
    s32 line = 12;
    Item *item = (Item *)gItemTable;
    SaveStatus *save = gSaveData;

    item += gDebugItem;
    sprite.ang = 0;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = anim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    DebugPrintf(0x20005, STR_0023E118, gDebugItem);
    DebugPrintf(0x160006, STR_0023E128, save->itemCount[gDebugItem]);
    DebugPrintf(0x20008, STR_0023E138, item->type);
    DebugPrintf(0x20009, STR_0023E148, item->rare);
    DebugPrintf(0x2000A, STR_0023E158, item->icon);
    DebugPrintf(0x2000B, STR_0023E168, item->icon);
    DebugPrintf(0x160008, STR_0023E178, item->gold);
    DebugPrintf(0x160009, STR_0023E188, item->equip);
    DebugPrintf(0x16000A, STR_0023E1A0, item->use);
    if (gDebugItemView.use == 0) {
        EquipData *equip = (EquipData *)(gItemTable + item->equip);

        DebugColor(0xFFC0C000);
        DebugPuts((line++) | 0x20000, STR_0023E1B8);
        DebugColor(0xFFC0C0C0);
        line++;
        if (item->equip != 0xFFFFFFFF) {
            DebugPrintf((line++) | 0x20000, STR_0023E1C8);
            DebugPrintf((line++) | 0x20000, STR_0023E1E0, equip->attack);
            DebugPrintf((line++) | 0x20000, STR_0023E1F8, equip->defence);
            DebugPrintf((line++) | 0x20000, STR_0023E210, equip->action);
            DebugPrintf((line++) | 0x20000, STR_0023E228, equip->move);
            DebugPrintf((line++) | 0x20000, STR_0023E240, equip->antiKind);
            DebugPrintf((line++) | 0x20000, STR_0023E258, equip->resistFire);
            DebugPrintf((line++) | 0x20000, STR_0023E270, equip->resistWind);
            DebugPrintf((line++) | 0x20000, STR_0023E288, equip->resistEarth);
            DebugPrintf((line++) | 0x20000, STR_0023E2A0, equip->resistThunder);
            DebugPrintf((line++) | 0x20000, STR_0023E2B8, equip->resistIce);
            line -= 12;
            DebugPrintf((line++) | 0x160000, STR_0023E2D0, equip->status);
            DebugPrintf((line++) | 0x160000, STR_0023E2E0, equip->statusRate);
            DebugPrintf((line++) | 0x160000, STR_0023E2F0, equip->fire);
            DebugPrintf((line++) | 0x160000, STR_0023E300, equip->wind);
            DebugPrintf((line++) | 0x160000, STR_0023E310, equip->earth);
            DebugPrintf((line++) | 0x160000, STR_0023E320, equip->thunder);
            DebugPrintf((line++) | 0x160000, STR_0023E330, equip->blizzard);
            DebugPrintf((line++) | 0x160000, STR_0023E340, equip->water);
            DebugPrintf((line++) | 0x160000, STR_0023E350, equip->bomb);
            DebugPrintf((line++) | 0x160000, STR_0023E360, equip->forest);
            DebugPrintf((line++) | 0x160000, STR_0023E370, equip->effect);
            line++;
        }
    }
    if (gDebugItemView.use != 0) {
        UseData *use = (UseData *)(gItemTable + item->use);

        DebugColor(0xFFC0C000);
        DebugPuts((line++) | 0x20000, STR_0023E380);
        DebugColor(0xFFC0C0C0);
        line++;
        if (item->use != 0xFFFFFFFF) {
            DebugPrintf((line++) | 0x20000, STR_0023E390, use->type);
            DebugPrintf((line++) | 0x20000, STR_0023E3A0, use->target);
            DebugPrintf((line++) | 0x20000, STR_0023E3B0, use->power);
            DebugPrintf((line++) | 0x20000, STR_0023E3C0, use->scope);
            DebugPrintf((line++) | 0x20000, STR_0023E3D0, use->ipSpeed0);
            DebugPrintf((line++) | 0x20000, STR_0023E3E0, use->ipSpeed1);
            DebugPrintf((line++) | 0x20000, STR_0023E3F0, use->effect);
            DebugPrintf((line++) | 0x20000, STR_0023E400, use->antiKind);
            DebugPrintf((line++) | 0x20000, STR_0023E410, use->down);
            DebugPrintf((line++) | 0x20000, STR_0023E420, use->ipDamage);
            DebugPrintf((line++) | 0x20000, STR_0023E430, use->ipCancel);
            line -= 12;
            DebugPrintf((line++) | 0x160000, STR_0023E440, use->knockBack);
            DebugPrintf((line++) | 0x160000, STR_0023E450, use->attackType);
            DebugPrintf((line++) | 0x160000, STR_0023E460, use->attackPower);
            DebugPrintf((line++) | 0x160000, STR_0023E470, use->status);
            DebugPrintf((line++) | 0x160000, STR_0023E480, use->statusRate);
            DebugPrintf((line++) | 0x160000, STR_0023E490, use->attack);
            DebugPrintf((line++) | 0x160000, STR_0023E4A0, use->defence);
            DebugPrintf((line++) | 0x160000, STR_0023E4B0, use->action);
            DebugPrintf((line++) | 0x160000, STR_0023E4C0, use->move);
            DebugPrintf((line++) | 0x160000, STR_0023E4D0, use->destroy);
            DebugPrintf((line++) | 0x160000, STR_0023E4E0, use->useEffect);
        }
    }
    sprite.p.x = 128.0f;
    sprite.p.y = 408.0f;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    MenuDrawWindow(&window, 0);
}
