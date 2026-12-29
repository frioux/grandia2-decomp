/* Parked: score 705. The raw level byte is not kept apart from its signed value. */
#include "common.h"

typedef struct  {
    s32 experience;
    s16 gain4;
    s16 gain[8];
    u8 gainLevel;
} Level0010A8F0;
typedef struct  {
    u8 pad0[0x12];
    u8 level;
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
typedef struct  {
    u8 pad0[0x1E8];
    Member0010A8F0 *members;
} Party0010A8F0;
extern Party0010A8F0 *btlHandoff;
extern s32 btlReward;
extern Level0010A8F0 (*gLevelTables)[99];

void func_0010A8F0(void) {
    Member0010A8F0 *member = btlHandoff->members;
    Level0010A8F0 *next;
    s32 experience;
    s32 i;
    u8 level;
    for (i = 0; i < 7; i++, member++) {
        do {
        }
        while (0);
        if (member->hp > 0) {
            member->experience += btlReward;
            if (member->experience < 0) {
                member->experience = 0;
            } else
                if (member->experience > 9999999) {
                member->experience = 9999999;
            }
            ;
            level = member->level;
            if (((s8) level) < 99) {
                experience = member->experience;
                next = (gLevelTables[0] + ((s16) level)) + (i * 99);
                while (experience >= next->experience) {
                    member->level = level + 1;
                    member->maxHp += next->gain4;
                    if (member->maxHp < 0) {
                        member->maxHp = 0;
                    } else
                        if (member->maxHp > 9999) {
                        member->maxHp = 9999;
                    }
                    ;
                    member->stat20 += next->gain[0];
                    if (member->stat20 < 0) {
                        member->stat20 = 0;
                    } else
                        if (member->stat20 > 999) {
                        member->stat20 = 999;
                    }
                    ;
                    member->stat24 += next->gain[1];
                    if (member->stat24 < 0) {
                        member->stat24 = 0;
                    } else
                        if (member->stat24 > 999) {
                        member->stat24 = 999;
                    }
                    ;
                    member->stat28 += next->gain[2];
                    if (member->stat28 < 0) {
                        member->stat28 = 0;
                    } else
                        if (member->stat28 > 999) {
                        member->stat28 = 999;
                    }
                    ;
                    member->stat2A += next->gain[3];
                    if (member->stat2A < 0) {
                        member->stat2A = 0;
                    } else
                        if (member->stat2A > 999) {
                        member->stat2A = 999;
                    }
                    ;
                    member->stat2C += next->gain[4];
                    if (member->stat2C < 0) {
                        member->stat2C = 0;
                    } else
                        if (member->stat2C > 999) {
                        member->stat2C = 999;
                    }
                    ;
                    member->stat2E += next->gain[5];
                    if (member->stat2E < 0) {
                        member->stat2E = 0;
                    } else
                        if (member->stat2E > 999) {
                        member->stat2E = 999;
                    }
                    ;
                    member->stat30 += next->gain[6];
                    if (member->stat30 < 0) {
                        member->stat30 = 0;
                    } else
                        if (member->stat30 > 999) {
                        member->stat30 = 999;
                    }
                    ;
                    member->stat32 += next->gain[7];
                    if (member->stat32 < 0) {
                        member->stat32 = 0;
                    } else
                        if (member->stat32 > 999) {
                        member->stat32 = 999;
                    }
                    ;
                    member->special += next->gainLevel;
                    if (member->special < 0) {
                        member->special = 0;
                    } else
                        if (member->special > 6) {
                        member->special = 6;
                    }
                    ;
                    level = member->level;
                    next++;
                    if (((s8) level) >= 99) {
                        break;
                    }
                }
                if (((s8) level) < 99) {
                    member->toNext = next->experience - experience;
                } else {
                    member->toNext = 0;
                }
            }
        }
    }
}
