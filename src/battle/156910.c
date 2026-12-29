#include "common.h"
#include "btl_actor.h"

typedef struct {
    u8 condition;
    s8 weight[5];
} Pattern;

typedef struct {
    u8 unk0[0xC4];
    Pattern patterns[4];
} Kind;

extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern s32 btlPartyLeft;
extern s32 btlEnemiesLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlEnemyCountAtStart;

Pattern *AiEnemySelectActionSet(Actor *actor) {
    Pattern *pattern;
    s32 i;

    for (i = 0, pattern = &((Kind *)actor->data)->patterns[3]; i < 3; i++, pattern--) {
        actor->level = 3 - i;
        switch ((s8)pattern->condition) {
        case 1:
            return pattern;
        case 2: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->life >= 0x40 && other->health < other->maxHealth / 2) {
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
                if (other->life >= 0x40 && other->status & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 5: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->life >= 0x40 && (other->boosts[0] < 0 || other->boosts[1] < 0 || other->boosts[2] < 0 || other->boosts[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 6:
            if (actor->health < actor->maxHealth / 2) {
                return pattern;
            }
            break;
        case 7:
            if (actor->status & ~0x80) {
                return pattern;
            }
            break;
        case 8:
            if (actor->boosts[0] < 0 || actor->boosts[1] < 0 || actor->boosts[2] < 0 || actor->boosts[3] < 0) {
                return pattern;
            }
            break;
        case 9:
            if (actor->boosts[0] > 0 || actor->boosts[1] > 0 || actor->boosts[2] > 0 || actor->boosts[3] > 0) {
                return pattern;
            }
            break;
        case 10: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && other->health < other->maxHealth / 2) {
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
                if (other->life >= 3 && other->status & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 13: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && (other->boosts[0] < 0 || other->boosts[1] < 0 || other->boosts[2] < 0 || other->boosts[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 14: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && (other->boosts[0] > 0 || other->boosts[1] > 0 || other->boosts[2] > 0 || other->boosts[3] > 0)) {
                    return pattern;
                }
            }
            break;
        }
        }
    }
    actor->level = 0;
    return pattern;
}
