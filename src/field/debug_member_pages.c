/*
 * Debug pages for the object manager, windows, the save totals, item counts,
 * and the members' numbers and status.
 */
#include "common.h"
#include "field_debug.h"
#include "snd_manager.h"
#include "slots.h"
#include "field_pad.h"
#include "field_save.h"
#include "field_draw.h"
#include "field_item.h"
#include "field_member.h"

typedef struct {
    s8 digits[10];
} DigitCounts;

typedef struct {
    s32 use; /* show the UseData, not the EquipData */
} ItemView;

extern s32 gDebugSoMgrFirst;
extern s8 gDebugWindowSwitch;
extern s32 gDebugItem; /* the item shown */
extern ItemView gDebugItemView;
extern s8 gDebugItemViewOpen;
extern u8 *gItemTable; /* the item file */
extern NJS_TEXLIST gMenuTextTexList;
extern s32 gDebugMemberCursor[];
extern s32 gDebugStatusMember; /* member shown */
extern u16 gMenuPage;

extern SndManager *SndGetManager(void);
extern s32 PlayTimeSessionSeconds(void); /* seconds since the save was loaded */
void MenuDrawWindow(MenuWindow *window, s32 style);
void MenuDrawItemName(s32 item, s32 page);

extern void DebugSaveTotalsInput(void);
extern void DebugItemCountsInput(void);
extern void DebugMemberStatsInput(void);
extern void DebugSaveTotalsDraw(void);
extern void DebugItemCountsDraw(void);
extern void DebugMemberStatsDraw(void);

/* the sound manager page: 32 of the 64 sound slots */
void DebugSoMgrPage(void) {
    SndManager *work;
    s32 i;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugSoMgrFirst -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugSoMgrFirst += 1;
        }
        if (gDebugSoMgrFirst < 0) {
            gDebugSoMgrFirst = 0;
        }
    }
    i = 0;
    work = SndGetManager();
    DebugPuts(0x20002, STR_0023DEF0);
    for (; i < 32; i++) {
        s32 n;
        SndSlot *slot;

        if (gDebugSoMgrFirst + i >= 64) {
            break;
        }
        n = gDebugSoMgrFirst + i;
        slot = &work->slots[n];
        DebugPrintf((i + 3) | 0x20000, STR_0023DF18, n, work->slots[n].used, (s8)slot->flags, work->slots[n].sound,
                    (s8)slot->state, (u16)slot->position, (s8)slot->bank);
    }
}

/* the window page: switches the window debug flag */
void DebugWindowPage(void) {
    DebugColor(0xFFC00000);
    DebugPrintf(0x20002, STR_0023DF40);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugWindowSwitch = 0;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugWindowSwitch = 1;
        }
    }
    if (gDebugWindowSwitch != 0) {
        DebugPuts(0x140002, STR_0023DF58);
    } else {
        DebugPuts(0x140002, STR_0023DF70);
    }
    DebugColor(0xFFC0C0C0);
}

/* 10 to the power of n: the step for the digit under the cursor. */
static inline s32 Pow10(s32 n) {
    s32 p = 1;
    for (; n != 0; n--) {
        p *= 10;
    }
    return p;
}

/* moves the status page's cursor and steps the counter digit under it */
void DebugSaveTotalsInput(void) {
    DigitCounts counts = {STR_0023DF88};
    SaveStatus *save;
    s32 step;
    s32 n;
    s32 column;
    save = gSaveData;
    if (!(gFieldPad->held & PAD_Y)) {
        if (gFieldPad->pressed & PAD_X) {
            gDebugCursor.line--;
        }
        if (gDebugCursor.line < 0) {
            gDebugCursor.line = 8;
        }
        if (gDebugCursor.line > 8) {
            gDebugCursor.line = 0;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugCursor.column++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugCursor.column--;
        }
        if (gDebugCursor.column < 0) {
            gDebugCursor.column = 0;
        }
        if (gDebugCursor.column >= counts.digits[gDebugCursor.line]) {
            gDebugCursor.column = counts.digits[gDebugCursor.line] - 1;
        }
        column = gDebugCursor.column + 1;
        n = counts.digits[gDebugCursor.line] - column;
        step = Pow10(n);

        if (gFieldPad->pressed & PAD_DOWN) {
            switch (gDebugCursor.line) {
                case 0:
                    save->gold -= step;
                    break;

                case 1:
                    save->skillPoints -= step;
                    break;

                case 2:
                    save->magicPoints -= step;
                    break;

                case 3:
                    save->ai -= step;
                    break;

                case 4:
                    save->encounters -= step;
                    break;

                case 5:
                    save->escapes -= step;
                    break;

                case 6:
                    save->defeats -= step;
                    break;

                case 7:
                    save->continues -= step;
                    break;

                case 8:
                    if (step == 1) {
                        save->playFrames -= 30;
                    } else if (step == 10) {
                        save->playFrames -= 300;
                    } else if (step == 100) {
                        save->playFrames -= 1800;
                    } else if (step == 1000) {
                        save->playFrames -= 18000;
                    } else if (step == 10000) {
                        save->playFrames -= 108000;
                    } else if (step == 100000) {
                        save->playFrames -= 1080000;
                    } else if (step == 1000000) {
                        save->playFrames -= 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (gFieldPad->pressed & PAD_UP) {
            switch (gDebugCursor.line) {
                case 0:
                    save->gold += step;
                    break;

                case 1:
                    save->skillPoints += step;
                    break;

                case 2:
                    save->magicPoints += step;
                    break;

                case 3:
                    save->ai += step;
                    break;

                case 4:
                    save->encounters += step;
                    break;

                case 5:
                    save->escapes += step;
                    break;

                case 6:
                    save->defeats += step;
                    break;

                case 7:
                    save->continues += step;
                    break;

                case 8:
                    if (step == 1) {
                        save->playFrames += 30;
                    } else if (step == 10) {
                        save->playFrames += 300;
                    } else if (step == 100) {
                        save->playFrames += 1800;
                    } else if (step == 1000) {
                        save->playFrames += 18000;
                    } else if (step == 10000) {
                        save->playFrames += 108000;
                    } else if (step == 100000) {
                        save->playFrames += 1080000;
                    } else if (step == 1000000) {
                        save->playFrames += 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (save->gold > 9999999) {
            save->gold = 9999999;
        }
        if (save->gold < 0) {
            save->gold = 0;
        }
        if (save->skillPoints > 99999) {
            save->skillPoints = 99999;
        }
        if (save->skillPoints < 0) {
            save->skillPoints = 0;
        }
        if (save->magicPoints > 99999) {
            save->magicPoints = 99999;
        }
        if (save->magicPoints < 0) {
            save->magicPoints = 0;
        }
        if (save->ai < 0) {
            save->ai = 0;
        }
        if (save->encounters > 9999999) {
            save->encounters = 9999999;
        }
        if (save->encounters < 0) {
            save->encounters = 0;
        }
        if (save->escapes > 9999999) {
            save->escapes = 9999999;
        }
        if (save->escapes < 0) {
            save->escapes = 0;
        }
        if (save->defeats > 9999999) {
            save->defeats = 9999999;
        }
        if (save->defeats < 0) {
            save->defeats = 0;
        }
        if (save->continues > 9999999) {
            save->continues = 9999999;
        }
        if (save->continues < 0) {
            save->continues = 0;
        }
        if (save->playFrames > 107999970) {
            save->playFrames = 107999970;
        }
        if (save->playFrames < 0) {
            save->playFrames = 0;
        }
    }
}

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
            gDebugItemViewOpen = 0;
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
        gDebugItem = SAVE_ITEM_COUNT - 1;
    }
    if (gDebugItem >= SAVE_ITEM_COUNT) {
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
    ItemRecord *item = (ItemRecord *)gItemTable;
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
        ItemEquipData *equip = (ItemEquipData *)(gItemTable + item->equip);

        DebugColor(0xFFC0C000);
        DebugPuts((line++) | 0x20000, STR_0023E1B8);
        DebugColor(0xFFC0C0C0);
        line++;
        if (item->equip != ITEM_NONE) {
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
        ItemUseData *use = (ItemUseData *)(gItemTable + item->use);

        DebugColor(0xFFC0C000);
        DebugPuts((line++) | 0x20000, STR_0023E380);
        DebugColor(0xFFC0C0C0);
        line++;
        if (item->use != ITEM_NONE) {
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

/* moves the status page's cursor, steps the chosen value and keeps every one in range */
void DebugMemberStatsInput(void) {
    s8 widths[23] = STR_0023E4F0;
    SaveMember *members = gMembers;
    SaveMember *member;
    s32 place;
    s32 digit;
    s32 i;
    s32 column;
    member = members;
    if (gFieldPad->pressed & PAD_A) {
        gDebugMemberCursor[0]++;
    }
    if (gFieldPad->pressed & PAD_X) {
        gDebugMemberCursor[0]--;
    }
    if (gDebugMemberCursor[0] < 0) {
        gDebugMemberCursor[0] = 0;
    }
    if (((u32) gDebugMemberCursor[0]) >= 0x17) {
        gDebugMemberCursor[0] = 0x16;
    }
    if (gFieldPad->pressed & PAD_RIGHT) {
        gDebugMemberCursor[1]++;
    }
    if (gFieldPad->pressed & PAD_LEFT) {
        gDebugMemberCursor[1]--;
    }
    if (gDebugMemberCursor[1] < 0) {
        gDebugMemberCursor[1] = 0;
    }
    if (gDebugMemberCursor[1] >= widths[gDebugMemberCursor[0]]) {
        gDebugMemberCursor[1] = widths[gDebugMemberCursor[0]] - 1;
    }
    if (gFieldPad->pressed & PAD_TRIGGER_L) {
        gDebugMemberCursor[2]--;
    }
    if (gFieldPad->pressed & PAD_TRIGGER_R) {
        gDebugMemberCursor[2]++;
    }
    if (gDebugMemberCursor[2] < 0) {
        gDebugMemberCursor[2] = 0xC;
    }
    if (gDebugMemberCursor[2] >= 0xD) {
        gDebugMemberCursor[2] = 0;
    }
    column = gDebugMemberCursor[1] + 1;
    digit = widths[gDebugMemberCursor[0]] - column;
    place = Pow10(digit);
    member += gDebugMemberCursor[2];
    if (gFieldPad->pressed & PAD_DOWN) {
        switch (gDebugMemberCursor[0]) {
            case 0:
                member->level -= place;
                break;
            case 1:
                member->exp -= place;
                break;
            case 2:
                member->nextExp -= place;
                break;
            case 3:
                member->status &= ~(1 << digit);
                break;
            case 4:
                member->maxHp -= place;
                break;
            case 5:
                member->hp -= place;
                break;
            case 6:
                member->maxMp -= place;
                break;
            case 7:
                member->mp -= place;
                break;
            case 8:
                member->maxSp -= place;
                break;
            case 9:
                member->sp -= place;
                break;
            case 10:
                member->str -= place;
                break;
            case 11:
                member->sta -= place;
                break;
            case 12:
                member->agi -= place;
                break;
            case 13:
                member->run -= place;
                break;
            case 14:
                member->mgp -= place;
                break;
            case 15:
                member->mrg -= place;
                break;
            case 16:
                member->skillMax -= place;
                break;
            case 17:
                member->resistFire -= place;
                break;
            case 18:
                member->resistIce -= place;
                break;
            case 19:
                member->resistWind -= place;
                break;
            case 20:
                member->resistEarth -= place;
                break;
            case 21:
                member->resistThunder -= place;
                break;
            case 22:
                member->resistStatus &= ~(1 << digit);
                break;
        }
    }
    if (gFieldPad->pressed & PAD_UP) {
        switch (gDebugMemberCursor[0]) {
            case 0:
                member->level += place;
                break;
            case 1:
                member->exp += place;
                break;
            case 2:
                member->nextExp += place;
                break;
            case 3:
                member->status |= 1 << digit;
                break;
            case 4:
                member->maxHp += place;
                break;
            case 5:
                member->hp += place;
                break;
            case 6:
                member->maxMp += place;
                break;
            case 7:
                member->mp += place;
                break;
            case 8:
                member->maxSp += place;
                break;
            case 9:
                member->sp += place;
                break;
            case 10:
                member->str += place;
                break;
            case 11:
                member->sta += place;
                break;
            case 12:
                member->agi += place;
                break;
            case 13:
                member->run += place;
                break;
            case 14:
                member->mgp += place;
                break;
            case 15:
                member->mrg += place;
                break;
            case 16:
                member->skillMax += place;
                break;
            case 17:
                member->resistFire += place;
                break;
            case 18:
                member->resistIce += place;
                break;
            case 19:
                member->resistWind += place;
                break;
            case 20:
                member->resistEarth += place;
                break;
            case 21:
                member->resistThunder += place;
                break;
            case 22:
                member->resistStatus |= 1 << digit;
                break;
        }
    }
    if (member->level < 0) {
        member->level = 0;
    }
    if (member->level >= 100) {
        member->level = 99;
    }
    if (member->exp < 0) {
        member->exp = 0;
    }
    if (member->exp > 9999999) {
        member->exp = 9999999;
    }
    if (member->nextExp < 0) {
        member->nextExp = 0;
    }
    if (member->nextExp > 9999999) {
        member->nextExp = 9999999;
    }
    if (member->maxHp < 0) {
        member->maxHp = 0;
    }
    if (member->maxHp >= 10000) {
        member->maxHp = 9999;
    }
    if (member->hp < 0) {
        member->hp = 0;
    }
    if (member->hp >= 10000) {
        member->hp = 9999;
    }
    if (member->maxMp < 0) {
        member->maxMp = 0;
    }
    if (member->maxMp >= 1000) {
        member->maxMp = 999;
    }
    if (member->mp < 0) {
        member->mp = 0;
    }
    if (member->mp >= 1000) {
        member->mp = 999;
    }
    if (member->maxSp < 0) {
        member->maxSp = 0;
    }
    if (member->maxSp >= 1000) {
        member->maxSp = 999;
    }
    if (member->sp < 0) {
        member->sp = 0;
    }
    if (member->sp >= 1000) {
        member->sp = 999;
    }
    if (member->str < 0) {
        member->str = 0;
    }
    if (member->str >= 1000) {
        member->str = 999;
    }
    if (member->sta < 0) {
        member->sta = 0;
    }
    if (member->sta >= 1000) {
        member->sta = 999;
    }
    if (member->agi < 0) {
        member->agi = 0;
    }
    if (member->agi >= 1000) {
        member->agi = 999;
    }
    if (member->run < 0) {
        member->run = 0;
    }
    if (member->run >= 1000) {
        member->run = 999;
    }
    if (member->mgp < 0) {
        member->mgp = 0;
    }
    if (member->mgp >= 1000) {
        member->mgp = 999;
    }
    if (member->mrg < 0) {
        member->mrg = 0;
    }
    if (member->mrg >= 1000) {
        member->mrg = 999;
    }
    if (member->ofe < 0) {
        member->ofe = 0;
    }
    if (member->ofe >= 1000) {
        member->ofe = 999;
    }
    if (member->def < 0) {
        member->def = 0;
    }
    if (member->def >= 1000) {
        member->def = 999;
    }
    if (member->act < 0) {
        member->act = 0;
    }
    if (member->act >= 1000) {
        member->act = 999;
    }
    if (member->mov < 0) {
        member->mov = 0;
    }
    if (member->mov >= 1000) {
        member->mov = 999;
    }
    if (member->equip[0] < 0) {
        member->equip[0] = 0;
    }
    if (member->equip[0] >= 800) {
        member->equip[0] = 799;
    }
    if (member->equip[1] < 0) {
        member->equip[1] = 0;
    }
    if (member->equip[1] >= 800) {
        member->equip[1] = 799;
    }
    if (member->equip[2] < 0) {
        member->equip[2] = 0;
    }
    if (member->equip[2] >= 800) {
        member->equip[2] = 799;
    }
    if (member->equip[3] < 0) {
        member->equip[3] = 0;
    }
    if (member->equip[3] >= 800) {
        member->equip[3] = 799;
    }
    if (member->equip[4] < 0) {
        member->equip[4] = 0;
    }
    if (member->equip[4] >= 800) {
        member->equip[4] = 799;
    }
    if (member->equip[5] < 0) {
        member->equip[5] = 0;
    }
    if (member->equip[5] >= 800) {
        member->equip[5] = 799;
    }
    if (member->skillMax < 0) {
        member->skillMax = 0;
    }
    if (member->skillMax >= 8) {
        member->skillMax = 7;
    }
    for (i = 0; i < 6; i++) {
        if (member->skillNo[i] < 0) {
            member->skillNo[i] = 0;
        }
        if (member->skillNo[i] >= 8) {
            member->skillNo[i] = 7;
        }
    }
    if (member->resistFire < (-10)) {
        member->resistFire = -10;
    }
    if (member->resistFire >= 11) {
        member->resistFire = 10;
    }
    if (member->resistIce < (-10)) {
        member->resistIce = -10;
    }
    if (member->resistIce >= 11) {
        member->resistIce = 10;
    }
    if (member->resistWind < (-10)) {
        member->resistWind = -10;
    }
    if (member->resistWind >= 11) {
        member->resistWind = 10;
    }
    if (member->resistEarth < (-10)) {
        member->resistEarth = -10;
    }
    if (member->resistEarth >= 11) {
        member->resistEarth = 10;
    }
    if (member->resistThunder < (-10)) {
        member->resistThunder = -10;
    }
    if (member->resistThunder >= 11) {
        member->resistThunder = 10;
    }
    if (member->ai < 0) {
        member->ai = 0;
    }
    if (member->ai >= 8) {
        member->ai = 7;
    }
}

/* prints one party member's saved data */
void DebugMemberStatsDraw(void) {
    SaveMember *member = gMembers;
    s32 line = 0x14;
    s32 i;

    member += gDebugStatusMember;

    njPrint(0x30004, STR_0023E5D0, member->level);
    njPrint(0x170004, STR_0023E5E0, member->ai);
    njPrint(0x30005, STR_0023E5F8, member->exp);
    njPrint(0x170005, STR_0023E608, member->nextExp);
    njPrint(0x30006, STR_0023E618);
    njPrintB(0xF0006, member->status, 8);
    njPrint(0x30007, STR_0023E628, member->maxHp);
    njPrint(0x170007, STR_0023E638, member->hp);
    njPrint(0x30008, STR_0023E648, member->maxMp);
    njPrint(0x170008, STR_0023E658, member->mp);
    njPrint(0x30009, STR_0023E668, member->maxSp);
    njPrint(0x170009, STR_0023E678, member->sp);
    njPrintColor(0xFFC0C000);
    njPrint(0x3000A, STR_0023E688, member->str);
    njPrint(0x3000B, STR_0023E698, member->sta);
    njPrint(0x3000C, STR_0023E6A8, member->agi);
    njPrint(0x3000D, STR_0023E6B8, member->run);
    njPrint(0x3000E, STR_0023E6C8, member->mgp);
    njPrint(0x3000F, STR_0023E6D8, member->mrg);
    njPrint(0x17000A, STR_0023E6E8, member->ofe);
    njPrint(0x17000B, STR_0023E6F8, member->def);
    njPrint(0x17000C, STR_0023E708, member->act);
    njPrint(0x17000D, STR_0023E718, member->mov);
    njPrint(0x17000E, STR_0023E728, member->mofs);
    njPrint(0x17000F, STR_0023E738, member->mdef);
    njPrintColor(0xFFC0C0C0);
    njPrint(0x30010, STR_0023E748, member->equip[0]);
    njPrint(0x30011, STR_0023E760, member->equip[1]);
    njPrint(0x30012, STR_0023E778, member->equip[2]);
    njPrint(0x170010, STR_0023E790, member->equip[3]);
    njPrint(0x170011, STR_0023E7A8, member->equip[4]);
    njPrint(0x170012, STR_0023E7C0, member->equip[5]);
    njPrintColor(0xFFC0C000);
    njPrint(0x30013, STR_0023E7D8, member->skillMax);
    for (i = 0; i < 5; i++) {
        njPrint(line | 0x30000, STR_0023E7F0, i, member->skillItem[i]);
        njPrint(line++ | 0x170000, STR_0023E808, i, member->skillNo[i]);
    }
    njPrintColor(0xFFC0C0C0);
    njPrint(line++ | 0x30000, STR_0023E820, member->resistFire);
    njPrint(line++ | 0x30000, STR_0023E838, member->resistWind);
    njPrint(line++ | 0x30000, STR_0023E850, member->resistEarth);
    njPrint(line++ | 0x30000, STR_0023E868, member->resistThunder);
    njPrint(line++ | 0x30000, STR_0023E880, member->resistIce);
    njPrint(line | 0x30000, STR_0023E898);
    njPrintB(line++ | 0xF0000, member->resistStatus, 8);
    line -= 6;
    njPrint(line++ | 0x170000, STR_0023E8A8, member->fire);
    njPrint(line++ | 0x170000, STR_0023E8C0, member->wind);
    njPrint(line++ | 0x170000, STR_0023E8D8, member->earth);
    njPrint(line++ | 0x170000, STR_0023E8F0, member->thunder);
    njPrint(line++ | 0x170000, STR_0023E908, member->blizzard);
    njPrint(line++ | 0x170000, STR_0023E920, member->water);
    njPrint(line++ | 0x170000, STR_0023E938, member->bomb);
    njPrint(line++ | 0x170000, STR_0023E950, member->forest);
    njPrintColor(0xFFC0C000);
    njPrintColor(0xFFC0C0C0);
}

void DebugStatusEditInput(void) {
    switch (gMenuPage) {
    case 0xFFFF:
        DebugSaveTotalsInput();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        DebugItemCountsInput();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        DebugMemberStatsInput();
        break;
    }
}

s32 DebugStatusEditPageCheck(void) {
    s32 last = 0x130;
    u16 key = gMenuPage;

    if (key != 0xFFFF && key != 0x100 && key != 0x110 && key != 0x120 && key != last) {
        return 0x1000;
    }
}

void DebugStatusEditDraw(void) {
    switch (gMenuPage) {
    case 0xFFFF:
        DebugSaveTotalsDraw();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        DebugItemCountsDraw();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        DebugMemberStatsDraw();
        break;
    }
}
