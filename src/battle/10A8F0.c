#include "common.h"

typedef struct {
    s32 experience;
    s16 gain4;
    s16 gain[8];
    u8 gainLevel;
} Level0010A8F0;
typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13;
    s32 experience;
    s32 toNext;
    s16 maxHp;
    s16 hp;
    s16 stat20;
    u8 pad22[2];
    s16 stat24;
    u8 pad26[2];
    s16 stat28;
    s16 stat2A;
    s16 stat2C;
    s16 stat2E;
    s16 stat30;
    s16 stat32;
    u8 pad34[0x18];
    s8 special;
    u8 pad4D[0x1F];
} Member0010A8F0;
typedef struct {
    u8 pad0[0x1E8];
    Member0010A8F0 *members;
} Party0010A8F0;
extern Party0010A8F0 *btlHandoff;
extern s32 btlReward;
extern Level0010A8F0 (*gLevelTables)[99];

/* Adds n to v, which stays within 0 and max. */
#define ADD(v, n, max)  \
    v += n;             \
    if (v < 0) {        \
        v = 0;          \
    } else if (v > max) { \
        v = max;        \
    }


/* Gives the party its experience and raises the levels it reaches. */
void BtlPartyLevelUp(void) {
    Member0010A8F0 *member = btlHandoff->members;
    Level0010A8F0 *next;
    s32 i;

    for (i = 0; i < 7; i++, member++) {
        if (member->hp > 0) {
            ADD(member->experience, btlReward, 9999999);
            if (member->level < 99) {
                next = gLevelTables[0] + member->level + i * 99;
                while (member->level < 99 && member->experience >= next->experience) {
                    member->level++;
                    ADD(member->maxHp, next->gain4, 9999);
                    ADD(member->stat20, next->gain[0], 999);
                    ADD(member->stat24, next->gain[1], 999);
                    ADD(member->stat28, next->gain[2], 999);
                    ADD(member->stat2A, next->gain[3], 999);
                    ADD(member->stat2C, next->gain[4], 999);
                    ADD(member->stat2E, next->gain[5], 999);
                    ADD(member->stat30, next->gain[6], 999);
                    ADD(member->stat32, next->gain[7], 999);
                    ADD(member->special, next->gainLevel, 6);
                    next++;
                }
                if (member->level < 99) {
                    member->toNext = next->experience - member->experience;
                } else {
                    member->toNext = 0;
                }
            }
        }
    }
}
