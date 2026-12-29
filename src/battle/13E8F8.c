#include "common.h"
#include "slots.h"

typedef struct {
    s8 id;
    s8 level;
    s16 unk2;
} Learned;

typedef struct {
    Learned basic[6];
    Learned more[6];
    Learned last[6];
} EnemyMoves;

typedef struct {
    Learned moves[6];
} MoveSet;

typedef struct {
    u8 unk0[0x44];
    s32 users;
    s32 target;
    u8 unk4C[4];
} Item;

typedef struct {
    u8 unk0[0x14];
    s16 cost;
    u8 unk16[0x56];
} Move;

typedef struct {
    s32 index;
    u8 unk4[0x60];
    s32 flags;
    u8 unk68[0xB8];
    s32 *record;
    u8 unk124[0x18];
    s32 sp;
    s32 unk140;
    s32 mp;
    u8 unk148[0x18];
    s32 items[5];
    s32 kind;
    u8 unk178[0x48];
    s32 status;
} Actor;

typedef struct {
    u8 unk0[0x10];
    Actor *actor;
    u8 unk14[0x16C];
    s32 list[200];
    s32 count[200];
} Menu;

typedef struct {
    s32 kind;
    s32 page;
} MenuPlace;

extern Menu *btlUnitInfo;
extern MenuPlace btlSelectMenuMemory;
extern Item *gItems;
extern Move *gPartyMoves;
extern s8 btlItemCounts[];
extern MoveSet *btlChrSkills;
extern EnemyMoves *btlEggSpells;
extern s32 gSpecialBattle;
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitMpCostRate[];

/* Lists the entries of the page that is open; 0x100 is added to the count of
 * those that cannot be used. */
void BtlCmdListBuild(void) {
    Menu *menu = btlUnitInfo;
    s32 *counts = menu->count;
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
            s32 *list = menu->list;
            s32 *items = menu->actor->items;

            for (j = 0; j < 6; j++) {
                if (items[j] > 0) {
                    *list++ = items[j];
                    menu->count[n] = 1;
                    if (gItems[items[j]].target == 0xFFFFFFFF) {
                        menu->count[n] = 0x101;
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
            held = &btlItemCounts[first];
            for (; first <= last; first++, held++) {
                if (*held > 0) {
                    menu->list[n] = first;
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
            held = &btlItemCounts[first];
            for (; first <= last; first++, held++) {
                if (*held > 0 && (((u8 *)gItems)[gItems[first].users] >> (*menu->actor->record - 1)) & 1) {
                    menu->list[n] = first;
                    counts[n] = 1;
                    n++;
                }
            }
        }
    } else {
        s32 n = 0;

        switch (btlSelectMenuMemory.page) {
        case 0: {
            s32 *list = menu->list;
            Learned *move = btlChrSkills[*menu->actor->record].moves;

            if (gSpecialBattle >= 0x65 && gSpecialBattle < 0x6A) {
                if (gSpecialBattle < 0x68) {
                    move = btlChrSkills[gSpecialBattle - 93].moves;
                } else {
                    move = btlChrSkills[gSpecialBattle - 92].moves;
                }
            }
            for (i = 0; i < 6; i++, move++) {
                if (move->id > 0) {
                    if (move->level > 0) {
                        *list++ = move->id;
                        counts[n] = move->level;
                        if ((s32)((f32 (*)(f32)) * (s32 *)floorfSlot)(
                                gPartyMoves[move->id].cost * btlUnitSpCostRate[menu->actor->index] + 0.001f) >
                                menu->actor->mp ||
                            (menu->actor->status & 0x40)) {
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
            if (menu->actor->kind >= 700) {
                Learned *move = btlEggSpells[menu->actor->kind - 700].basic;
                s32 *list = menu->list;

                if (btlSelectMenuMemory.page == 2) {
                    move += 6;
                }
                if (btlSelectMenuMemory.page == 3) {
                    move += 12;
                }
                for (i = 0; i < 6; i++, move++) {
                    if (move->id > 0) {
                        if (move->level > 0) {
                            *list++ = move->id;
                            menu->count[n] = move->level;
                            if ((s32)((f32 (*)(f32)) * (s32 *)floorfSlot)(
                                    gPartyMoves[move->id].cost * btlUnitMpCostRate[menu->actor->index] + 0.001f) >
                                    menu->actor->sp ||
                                (menu->actor->status & 0x20) || (menu->actor->flags & 0x800)) {
                                menu->count[n] += 0x100;
                            }
                        } else {
                            *list++ = 0;
                            menu->count[n] = 0x100;
                        }
                        n++;
                    }
                }
            }
            break;
        }
    }
}
