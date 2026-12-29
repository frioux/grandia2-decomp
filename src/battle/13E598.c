#include "common.h"

typedef struct {
    s8 id;
    s8 free;
    u16 cost;
} Move;

typedef struct {
    Move basic[6];
    Move more[6];
    Move last[6];
} EnemyMoves;

typedef struct {
    Move moves[6];
} MoveSet;

typedef struct {
    u8 unk0[0x44];
    s32 users;
    u8 unk48[8];
} Item;

typedef struct {
    u8 unk0[0x120];
    s32 *record;
    u8 unk124[0x3C];
    s32 items[5];
    s32 kind;
} Actor;

typedef struct {
    s32 state;
    s32 total;
    u8 unk8[8];
    Actor *actor;
    u8 unk14[0x10];
    s32 counts[5];
} Menu;

typedef struct {
    u8 unk0[0x42C];
    u8 points[2];
} Options;

extern Options btlOptions;
extern Item *gItems;
extern EnemyMoves *btlEggSpells;
extern MoveSet *btlChrSkills;
extern s32 gSpecialBattle;
extern s8 D_00164FD9[];
extern s8 D_0016503D[];
extern s8 D_001650A1[];
extern s8 D_00165231[];
extern Menu *btlUnitInfo;
extern s32 btlSelectMenuMemory;

void ListWindowCount(void) {
    Menu *menu = btlUnitInfo;
    s32 i;
    s32 k;
    s32 r;
    s32 t;

    for (r = 4; r >= 0; r--) {
        menu->counts[r] = 0;
    }
    if (btlSelectMenuMemory == 0) {
        {
            s32 *list = menu->actor->items;

            for (i = 5; i >= 0; i--) {
                if (*list++ > 0) {
                    menu->counts[4]++;
                }
            }
        }
        {
            s8 *list = D_00164FD9;

            for (k = 99; k >= 0; k--) {
                if (*list++ > 0) {
                    menu->counts[0]++;
                }
            }
        }
        {
            s8 *list = D_0016503D;

            for (k = 99; k >= 0; k--) {
                if (*list++ > 0) {
                    menu->counts[1]++;
                }
            }
        }
        {
            s32 n;
            s8 *list = D_001650A1;

            for (n = 0; n < 200; n++) {
                if (*list++ > 0 && ((((u8 *)gItems)[gItems[n + 301].users] >> (*menu->actor->record - 1)) & 1)) {
                    menu->counts[2]++;
                }
            }
        }
        menu->counts[3] = 0;
        {
            s32 n;
            s8 *list = D_00165231;

            for (n = 0; n < 100; n++) {
                if (*list++ > 0 && ((((u8 *)gItems)[gItems[n + 701].users] >> (*menu->actor->record - 1)) & 1)) {
                    menu->counts[3]++;
                }
            }
        }
    } else {
        Move *move;
        s32 points;

        if (menu->actor->kind >= 700) {
            move = btlEggSpells[menu->actor->kind - 700].basic;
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
        move = btlChrSkills[*menu->actor->record].moves;
        points = (btlOptions.points[0] << 8) + btlOptions.points[1];
        if (gSpecialBattle >= 0x65 && gSpecialBattle < 0x6A) {
            if (gSpecialBattle < 0x68) {
                move = btlChrSkills[gSpecialBattle - 93].moves;
            } else {
                move = btlChrSkills[gSpecialBattle - 92].moves;
            }
        }
        for (i = 5; i >= 0; i--, move++) {
            if (move->id > 0 && (points >= move->cost || move->free > 0)) {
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
