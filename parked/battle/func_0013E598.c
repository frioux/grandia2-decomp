/* Parked: score 1350. Counts the entries of each battle command list; loop register assignment and increment scheduling differ. */
#include "common.h"

typedef struct  {
    s8 id;
    u8 unk1[3];
} Spell;
typedef struct  {
    Spell spells[18];
} SpellBook;
typedef struct  {
    s8 id;
    s8 free;
    u16 cost;
} Trick;
typedef struct  {
    Trick tricks[6];
} TrickBook;
typedef struct  {
    s32 users;
    u8 unk4[0x4C];
} Item;
typedef struct  {
    s32 *record;
} Unused;
typedef struct  {
    u8 unk0[0x120];
    s32 *record;
    u8 unk124[0x3C];
    s32 learned[6];
    u8 unk178[0];
} Actor;
typedef struct  {
    u8 unk0[0x174];
    s32 kind;
    s32 *learned;
    s8 *bag;
} ActorKind;
typedef struct  {
    s32 state;
    s32 total;
    u8 unk8[8];
    Actor *actor;
    u8 unk14[0x10];
    s32 counts[5];
} Menu;
typedef struct  {
    u8 unk0[0x89];
    s8 bag0[100];
    s8 bag1[100];
    s8 bag2[200];
    s8 bag3[100];
} Bags;
extern u8 btlOptions[];
extern u8 *gItems;
extern SpellBook *btlEggSpells;
extern TrickBook *btlChrSkills;
extern s32 gSpecialBattle;
extern s8 D_00164FD9[];
extern s8 D_0016503D[];
extern s8 D_001650A1[];
extern s8 D_00165231[];
extern Menu *btlUnitInfo;
extern s32 btlSelectMenuMemory;

void ListWindowCount(void) {
    Menu *m;
    Item *item;
    Spell *spell;
    Trick *trick;
    s32 kind;
    s32 *learned;
    s8 *bag;
    s32 points;
    s32 i;
    s32 i_n5;
    s32 i_n1;
    s32 i_n3;
    s32 i_n4;
    s32 i_n2;
    s32 i_n10;
    u32 i_n8;
    s32 i_n7;
    m = btlUnitInfo;
    for (i = 4; i >= 0; i--) {
        m->counts[i] = 0;
    }
    if (btlSelectMenuMemory == 0) {
        for (learned = m->actor->learned, i_n1 = 5; i_n1 >= 0; i_n1--) {
            if ((*(learned++)) > 0) {
                m->counts[4]++;
            }
        }
        for (i_n2 = 99, bag = D_00164FD9; i_n2 >= 0; i_n2--) {
            if ((*(bag++)) > 0) {
                m->counts[0]++;
            }
        }
        for (i_n3 = 99, bag = D_0016503D; i_n3 >= 0; i_n3--) {
            if ((*(bag++)) > 0) {
                m->counts[1]++;
            }
        }
        item = (Item *) (gItems + 0x5E54);
        for (i_n4 = 199, bag = D_001650A1; i_n4 >= 0; i_n4--, item++) {
            if (((*(bag++)) > 0) && ((gItems[item->users] >> ((*m->actor->record) - 1)) & 1)) {
                m->counts[2]++;
            }
        }
        m->counts[3] = 0;
        item = (Item *) (gItems + 0xDB54);
        for (i_n5 = 99, bag = D_00165231; i_n5 >= 0; i_n5--, item++) {
            if (((*(bag++)) > 0) && ((gItems[item->users] >> ((*m->actor->record) - 1)) & 1)) {
                m->counts[3]++;
            }
        }
    } else {
        kind = ((ActorKind *) m->actor)->kind;
        if (kind >= 700) {
            spell = btlEggSpells[kind - 700].spells;
            for (i = 5; i >= 0; i--, spell++) {
                if (spell->id > 0) {
                    m->counts[1]++;
                }
            }
            for (i_n7 = 5; i_n7 >= 0; i_n7--, spell++) {
                if (spell->id > 0) {
                    m->counts[2]++;
                }
            }
            for (i_n8 = 12; i_n8 < 18; i_n8++, spell++) {
                if (spell->id > 0) {
                    m->counts[3]++;
                }
            }
        }
        trick = btlChrSkills[*m->actor->record].tricks;
        points = (btlOptions[0x42C] << 8) + btlOptions[0x42D];
        if (((u32) (gSpecialBattle - 0x65)) < 5) {
            trick = btlChrSkills[(gSpecialBattle < 0x68) ? (gSpecialBattle - 93) : (gSpecialBattle - 92)].tricks;
        }
        for (i = 5; i >= 0; i--, trick++) {
            if ((trick->id > 0) && ((points >= trick->cost) || (trick->free > 0))) {
                m->counts[0]++;
            }
        }
    }
    m->total = 0;
    for (i_n10 = 0; i_n10 < 5; i_n10++) {
        if (m->counts[i_n10] > 0) {
            m->total++;
        }
    }
}
