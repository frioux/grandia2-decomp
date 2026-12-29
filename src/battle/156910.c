#include "common.h"

typedef struct {
    u8 condition;
    s8 weight[5];
} Pattern;

typedef struct {
    u8 unk0[0xC4];
    Pattern patterns[4];
} Kind;

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x30];
    s32 pattern;
    u8 unk80[0xA0];
    Kind *kind;
    u8 unk124[0xC];
    s32 max_hp;
    s32 hp;
    u8 unk138[0x88];
    s32 ailments;
    u8 unk1C4[0x44];
    s32 stats[4];
    u8 unk218[0x3C];
} Actor;

extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern s32 btlPartyLeft;
extern s32 btlEnemiesLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlEnemyCountAtStart;

Pattern *AiEnemySelectActionSet(Actor *actor) {
    Pattern *pattern;
    s32 i;

    for (i = 0, pattern = &actor->kind->patterns[3]; i < 3; i++, pattern--) {
        actor->pattern = 3 - i;
        switch ((s8)pattern->condition) {
        case 1:
            return pattern;
        case 2: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->state >= 0x40 && other->hp < other->max_hp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 3:
            if (btlEnemiesLeft < btlEnemyCountAtStart) {
                return pattern;
            }
            break;
        case 4: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->state >= 0x40 && other->ailments & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 5: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->state >= 0x40 && (other->stats[0] < 0 || other->stats[1] < 0 || other->stats[2] < 0 || other->stats[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 6:
            if (actor->hp < actor->max_hp / 2) {
                return pattern;
            }
            break;
        case 7:
            if (actor->ailments & ~0x80) {
                return pattern;
            }
            break;
        case 8:
            if (actor->stats[0] < 0 || actor->stats[1] < 0 || actor->stats[2] < 0 || actor->stats[3] < 0) {
                return pattern;
            }
            break;
        case 9:
            if (actor->stats[0] > 0 || actor->stats[1] > 0 || actor->stats[2] > 0 || actor->stats[3] > 0) {
                return pattern;
            }
            break;
        case 10: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->state >= 3 && other->hp < other->max_hp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 11:
            if (btlPartyLeft < btlPartyCountAtStart) {
                return pattern;
            }
            break;
        case 12: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->state >= 3 && other->ailments & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 13: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->state >= 3 && (other->stats[0] < 0 || other->stats[1] < 0 || other->stats[2] < 0 || other->stats[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 14: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->state >= 3 && (other->stats[0] > 0 || other->stats[1] > 0 || other->stats[2] > 0 || other->stats[3] > 0)) {
                    return pattern;
                }
            }
            break;
        }
        }
    }
    actor->pattern = 0;
    return pattern;
}
