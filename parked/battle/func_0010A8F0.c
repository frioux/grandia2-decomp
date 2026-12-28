/* Parked: score 925. The raw level byte is not kept apart from its signed value. */
#include "common.h"

typedef struct {
    s32 experience;         /* +0x0 */
    s16 gain4;
    s16 gain[8];            /* +0x6 */
    u8 gainLevel;           /* +0x16 */
} Level0010A8F0;

typedef struct {
    u8 pad0[0x12];
    u8 level;               /* +0x12, signed */
    u8 pad13;
    s32 experience;         /* +0x14 */
    s32 toNext;             /* +0x18 */
    s16 maxHp;              /* +0x1C */
    s16 hp;                 /* +0x1E */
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
    s8 special;             /* +0x4C */
    u8 pad4D[0x1F];
} Member0010A8F0;

typedef struct {
    u8 pad0[0x1E8];
    Member0010A8F0 *members;
} Party0010A8F0;

extern Party0010A8F0 *D_00161804;
extern s32 D_00165680;
extern Level0010A8F0 (*D_00161B08)[99];

#define RAISE(field, add, most) \
    member->field += add; \
    if (member->field < 0) { \
        member->field = 0; \
    } else if (member->field > most) { \
        member->field = most; \
    }

/* Hands out the battle's experience and applies the levels gained. */
void func_0010A8F0(void) {
    Member0010A8F0 *member = D_00161804->members;
    Level0010A8F0 *next;
    s32 experience;
    s32 i;
    u8 level;

    for (i = 0; i < 7; i++, member++) {
        if (member->hp > 0) {
            RAISE(experience, D_00165680, 9999999);
            level = member->level;
            if ((s8)level < 99) {
                experience = member->experience;
                next = D_00161B08[0] + (s8)level + i * 99;
                while (experience >= next->experience) {
                    member->level = level + 1;
                    RAISE(maxHp, next->gain4, 9999);
                    RAISE(stat20, next->gain[0], 999);
                    RAISE(stat24, next->gain[1], 999);
                    RAISE(stat28, next->gain[2], 999);
                    RAISE(stat2A, next->gain[3], 999);
                    RAISE(stat2C, next->gain[4], 999);
                    RAISE(stat2E, next->gain[5], 999);
                    RAISE(stat30, next->gain[6], 999);
                    RAISE(stat32, next->gain[7], 999);
                    RAISE(special, next->gainLevel, 6);
                    level = member->level;
                    next++;
                    if ((s8)level >= 99) {
                        break;
                    }
                }
                if ((s8)level < 99) {
                    member->toNext = next->experience - experience;
                } else {
                    member->toNext = 0;
                }
            }
        }
    }
}
