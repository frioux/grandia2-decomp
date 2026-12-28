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

extern Actor D_00161B18[];
extern Actor D_00162468[];
extern s32 D_00164AC8;
extern s32 D_00164ACC;
extern s32 D_00164AD0;
extern s32 D_00164AD4;

Pattern *func_00156910(Actor *actor) {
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

            for (j = 0, other = D_00162468; j < 8; j++, other++) {
                if (other->state >= 0x40 && other->hp < other->max_hp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 3:
            if (D_00164ACC < D_00164AD4) {
                return pattern;
            }
            break;
        case 4: {
            Actor *other;
            s32 j;

            for (j = 0, other = D_00162468; j < 8; j++, other++) {
                if (other->state >= 0x40 && other->ailments & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 5: {
            Actor *other;
            s32 j;

            for (j = 0, other = D_00162468; j < 8; j++, other++) {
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

            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
                if (other->state >= 3 && other->hp < other->max_hp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 11:
            if (D_00164AC8 < D_00164AD0) {
                return pattern;
            }
            break;
        case 12: {
            Actor *other;
            s32 j;

            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
                if (other->state >= 3 && other->ailments & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 13: {
            Actor *other;
            s32 j;

            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
                if (other->state >= 3 && (other->stats[0] < 0 || other->stats[1] < 0 || other->stats[2] < 0 || other->stats[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 14: {
            Actor *other;
            s32 j;

            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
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
