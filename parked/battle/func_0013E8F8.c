/* Parked: score 7440. Builds the battle menu's list; the frame is 16 bytes too large (two constants get hoisted). */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 character;
} CharacterData;
typedef struct  {
    s32 index;
    u8 unk4[0x60];
    u32 flags;
    u8 unk68[0xB8];
    CharacterData *data;
    u8 unk124[0x18];
    s32 sp;
    u8 unk140[4];
    s32 mp;
    u8 unk148[0x18];
    s32 equipment[5];
    s32 monster;
    u8 unk178[0x48];
    u32 status;
} Actor;
typedef struct  {
    u8 unk0[0x10];
    Actor *actor;
    u8 unk14[0x16C];
    s32 list[200];
    s32 entry[200];
} Menu;
typedef struct  {
    s32 mode;
    s32 category;
} Selection;
typedef struct  {
    u8 unk0[0x44];
    u32 mask;
    u32 kind;
    u8 unk4C[4];
} Item;
typedef struct  {
    u8 unk0[0x14];
    s16 cost;
    u8 unk16[0x56];
} Move;
typedef struct  {
    s8 move;
    s8 level;
    u8 unk2[2];
} Learned;
typedef struct  {
    Learned learned[6];
} LearnedList;
typedef struct  {
    Learned group[3][6];
} MonsterMoves;
extern Selection btlSelectMenuMemory;
extern Item *gItems[];
extern Move *gPartyMoves;
extern s8 btlItemCounts[];
extern LearnedList *btlChrSkills;
extern MonsterMoves *btlEggSpells;
extern s32 gSpecialBattle;
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitMpCostRate[];

inline s8 inline_fn(Learned *arg0) {
    return arg0->move;
}

void BtlCmdListBuild(void) {
    Menu *menu;
    s32 *entries = menu->entry;
    Item *new_var;
    s32 i;
    u16 n;

    menu = *((Menu **) 0x1703C0);
    {
        s32 *p = entries;
        i = 200;
        do {
            *(p++) = 0;
        }
        while ((--i) > 0);
    }
    n = 0;
    if (btlSelectMenuMemory.mode == 0) {
        if (btlSelectMenuMemory.category == 4) {
            s32 *entry = entries;
            s32 *list = menu->list;
            s32 *equipment = menu->actor->equipment;
            for (i = 0; i < 6; i++, equipment++) {
                if ((*equipment) > 0) {
                    *list = *equipment;
                    *entry = 1;
                    if ((new_var = gItems[0])[*equipment].kind == (-1)) {
                        *entry = 0x101;
                    }
                    list++;
                    entry++;
                }
            }
        } else
            if (btlSelectMenuMemory.category < 2) {
            s32 first;
            s32 last;
            s32 *list;
            s32 *entry;
            s8 *count;
            switch (btlSelectMenuMemory.category) {
                case 0:
                    first = 0x65;
                    last = 0xC8;
                    break;
                case 1:
                    first = 0xC9;
                    last = 0x12C;
                    break;
            }
            list = menu->list;
            entry = &entries[n];
            for (count = &btlItemCounts[first]; first <= last; first++, count++) {
                if ((*count) > 0) {
                    *(list++) = first;
                    *(entry++) = 1;
                }
            }
        } else {
            s32 first;
            s32 last;
            s32 *list;
            s32 *entry;
            s8 *count;
            switch (btlSelectMenuMemory.category) {
                case 2:
                    first = 0x12D;
                    last = 0x1F4;
                    break;
                case 3:
                    first = 0x2BD;
                    last = 0x320;
                    break;
            }
            entry = &entries[n];
            list = menu->list;
            for (count = &btlItemCounts[first]; first <= last; first++, count++) {
                if ((*count) > 0) {
                    if (((*(((u8 *) gItems[0]) + new_var[first].mask)) >> (menu->actor->data->character - 1)) & 1) {
                        *(list++) = first;
                        *(entry++) = 1;
                    }
                }
            }
        }
    } else
        if (btlSelectMenuMemory.category == 0) {
        Actor *actor = menu->actor;
        Learned *learned = btlChrSkills[actor->data->character].learned;
        s32 *list;
        s32 *entry;
        if (((u32) (gSpecialBattle - 0x65)) < 5) {
            if (gSpecialBattle < 0x68) {
                learned = btlChrSkills[gSpecialBattle - 93].learned;
            } else {
                learned = btlChrSkills[gSpecialBattle - 92].learned;
            }
        }
        list = menu->list;
        entry = &entries[n];
        for (i = 0; i < 6; i++, learned++) {
            if (inline_fn(learned) > 0) {
                if (learned->level > 0) {
                    *(list++) = inline_fn(learned);
                    *entry = learned->level;
                    if ((((s32) floorf((btlUnitSpCostRate[actor->index] * gPartyMoves[inline_fn(learned)].cost) + 0.001f)) > actor->mp) || (actor->status & 0x40)) {
                        *entry += 0x100;
                    }
                } else {
                    *(list++) = 0;
                    *entry = 0x100;
                }
                entry++;
            }
        }
    } else
        if ((btlSelectMenuMemory.category > 0) && (btlSelectMenuMemory.category < 4)) {
        Actor *actor = menu->actor;
        Learned *learned;
        s32 *list;
        if (actor->monster >= 700) {
            list = menu->list;
            learned = btlEggSpells[actor->monster - 700].group[0];
            if (btlSelectMenuMemory.category == 2) {
                learned = btlEggSpells[actor->monster - 700].group[1];
            }
            if (btlSelectMenuMemory.category == 3) {
                learned = btlEggSpells[actor->monster - 700].group[2];
            }
            for (i = 0; i < 6; i++, learned++) {
                if (inline_fn(learned) > 0) {
                    if (learned->level > 0) {
                        *(list++) = inline_fn(learned);
                        entries[n] = learned->level;
                        if (((((s32) floorf((gPartyMoves[learned->move].cost * btlUnitMpCostRate[actor->index]) + 0.001f)) > actor->sp) || (actor->status & 0x20)) || (actor->flags & 0x800)) {
                            entries[n] += 0x100;
                        }
                    } else {
                        *(list++) = 0;
                        entries[n] = 0x100;
                    }
                    n++;
                }
            }
        }
    }
}
