#include "common.h"
#include "slots.h"

/* Parked: score 9785. What one hit does, as real C; one saved register too many and the order of loads differ. */

typedef struct {
    s32 offset0[17];
    s32 data;                   /* +0x44 */
    s32 use;                    /* +0x48 */
    u8 pad4C[4];
} Item0011E488;

typedef struct {
    s8 type;                    /* +0x0 */
    u8 pad1;
    s16 power;                  /* +0x2 */
    u8 pad4[6];
    s8 element;                 /* +0xA */
    s8 weight[5];               /* +0xB */
    s8 effects;                 /* +0x10 */
    s8 chance;                  /* +0x11 */
} Gear0011E488;

typedef struct {
    s8 type;                    /* +0x0 */
    u8 pad1;
    s16 power;                  /* +0x2 */
    u8 pad4[8];
    s8 kind;                    /* +0xC */
    s8 knock;                   /* +0xD */
    s16 push;                   /* +0xE */
    s16 stun;                   /* +0x10 */
    s16 force;                  /* +0x12 */
    s8 element;                 /* +0x14 */
    s8 share;                   /* +0x15 */
    s8 effects;                 /* +0x16 */
    s8 chance;                  /* +0x17 */
    s8 stats[4];                /* +0x18 */
    u8 pad1C;
    u8 action;                  /* +0x1D */
} Use0011E488;

typedef struct {
    u8 pad0[0x16];
    s8 type;                    /* +0x16 */
    s8 school;                  /* +0x17 */
    s16 power;                  /* +0x18 */
    s16 base;                   /* +0x1A */
    u8 pad1C[0xA];
    s8 kind;                    /* +0x26 */
    s8 knock;                   /* +0x27 */
    s16 push;                   /* +0x28 */
    s16 stun;                   /* +0x2A */
    s16 force;                  /* +0x2C */
    s8 element;                 /* +0x2E */
    s8 share;                   /* +0x2F */
    u8 effects;                 /* +0x30 */
    s8 chance;                  /* +0x31 */
    s8 stats[4];                /* +0x32 */
    u8 action;                  /* +0x36 */
    u8 pad37[0xB];
    s16 growth;                 /* +0x42 */
    u8 pad44[0x28];
} Skill0011E488;

typedef struct {
    u8 pad0[0x12];
    s16 push;                   /* +0x12 */
    u8 pad14[2];
    s16 push_big;               /* +0x16 */
    s16 stun_big;               /* +0x18 */
    u8 pad1A[0x2E];
    s16 force;                  /* +0x48 */
    s16 force_alt;              /* +0x4A */
    s16 force_big;              /* +0x4C */
    u8 pad4E[2];
} Move0011E488;

typedef struct {
    u8 pad0[0x12];
    s16 aimed;                  /* +0x12 */
    u8 pad14[3];
    s8 type;                    /* +0x17 */
    s16 power;                  /* +0x18 */
    s16 base;                   /* +0x1A */
    s16 rate;                   /* +0x1C */
    u8 pad1E[0xD];
    s8 knock;                   /* +0x2B */
    s16 push;                   /* +0x2C */
    s16 stun;                   /* +0x2E */
    s16 force;                  /* +0x30 */
    s8 element;                 /* +0x32 */
    s8 share;                   /* +0x33 */
    s8 effects;                 /* +0x34 */
    s8 chance;                  /* +0x35 */
    s8 stats[4];                /* +0x36 */
    u8 action;                  /* +0x3A */
    u8 pad3B;
} Attack0011E488;

typedef struct {
    s32 id;
    u8 pad4[0x75];
    s8 kind;                    /* +0x79 */
    u8 pad7A[0x62];
    Attack0011E488 attacks[1];  /* +0xDC */
} Model0011E488;

typedef struct {
    u8 pad0[4];
    s32 strength;               /* +0x4 */
    u8 pad8[0x1C];
    s32 spirit;                 /* +0x24 */
    s32 magic;                  /* +0x28 */
    s32 weapon;                 /* +0x2C */
    s32 defense;                /* +0x30 */
    u8 pad34[8];
    s32 gear;                   /* +0x3C */
    u8 pad40[0x44];
    s32 resist[5];              /* +0x84 */
    u8 pad98[8];
    s32 levels[8];              /* +0xA0 */
    u8 padC0[8];
    f32 weight;                 /* +0xC8 */
    u8 padCC[0x18];
    s32 buffs[4];               /* +0xE4 */
    u8 padF4[0x30];
    s32 side;                   /* +0x124 */
    u8 pad128[8];
} Vital0011E488;

typedef struct {
    s32 id;                     /* +0x0 */
    u8 pad4[0x44];
    s32 state;                  /* +0x48 */
    u8 pad4C[0x14];
    s32 flags60;                /* +0x60 */
    s32 flags64;                /* +0x64 */
    u8 pad68[0xC];
    s32 attack;                 /* +0x74 */
    s32 move;                   /* +0x78 */
    s32 level;                  /* +0x7C */
    u8 pad80[0xA0];
    Model0011E488 *models;      /* +0x120 */
    Vital0011E488 vital;        /* +0x124 */
} Unit0011E488;

typedef struct {
    Unit0011E488 *attacker;
    Unit0011E488 *target;       /* +0x4 */
    s32 facing;                 /* +0x8 */
    s32 damage;                 /* +0xC */
    s32 kind;                   /* +0x10 */
    s32 push;                   /* +0x14 */
    s32 stun;                   /* +0x18 */
    f32 force;                  /* +0x1C */
    s32 flags;                  /* +0x20 */
    s32 stats[4];               /* +0x24 */
    f32 chance;                 /* +0x34 */
    s32 effects;                /* +0x38 */
    s32 element;                /* +0x3C */
    s32 fixed;                  /* +0x40 */
    s32 action;                 /* +0x44 */
} Hit0011E488;

extern volatile s32 btlFlags;
extern Move0011E488 *btlChrParams;
extern s32 btlActingUnit;
extern f32 btlChar3Gauge;
extern s32 btlUnitSpecialPowerBonus[];
extern s32 btlUnitHitAttackDown[];
extern s32 btlUnitHitDefenseDown[];
extern s32 btlUnitHeavyHitBonus[];
extern s32 btlUnitSchool4StunBonus[];
extern f32 D_00167630[];
extern Item0011E488 *gItems;
extern Skill0011E488 *gPartyMoves;

#define RAND() syRand()
#define RANDF() ((f32) RAND() * 0.000030517578125f)

#define WEAKNESS(element_, base)                                        \
    hit->element = element_;                                            \
    if (defence->resist[element_] > 0) {                                \
        if (!(hit->flags & 0x1000)) {                                   \
            hit->flags |= 0x2000;                                       \
            if (attacker->models->id == 3) {                            \
                btlChar3Gauge += RANDF() * base + base;                    \
                attacker = hit->attacker;                               \
            }                                                           \
        }                                                               \
    } else if (defence->resist[element_] < 0) {                         \
        hit->flags |= 0x1000;                                           \
    }

/* Works out what one hit of an action does. */
void BtlHitCalc(Hit0011E488 *hit) {
    Unit0011E488 *attacker;
    Unit0011E488 *target;
    Vital0011E488 *offence;
    Vital0011E488 *defence;
    f32 damage;
    f32 guard;
    f32 apt;
    f32 apt_use;
    f32 rate;
    f32 guard2;
    s32 bonus;
    s32 bit;

    hit->kind = 0x41;
    attacker = hit->attacker;
    hit->element = -1;
    hit->fixed = (btlFlags >> 20) & 1;
    offence = &attacker->vital;
    hit->stun = 0;
    hit->push = 0;
    hit->stats[3] = 0;
    hit->stats[2] = 0;
    hit->stats[1] = 0;
    hit->stats[0] = 0;
    hit->effects = 0;
    hit->action = 0;
    damage = 0.0f;
    target = hit->target;
    defence = &target->vital;
    hit->force = 0.0f;
    hit->chance = 0.0f;
    if (attacker->id < 4) {
        if ((u32) (attacker->state - 0x85) < 2) {
            Move0011E488 *move;

            hit->flags = 5;
            guard = (f32) defence->defense * D_00167630[defence->buffs[1] + 5];
            if (offence->gear > 0) {
                Gear0011E488 *gear = (Gear0011E488 *) ((u8 *) gItems + gItems[offence->gear].data);

                if (gear->weight[0] != 0) {
                    damage = gear->weight[0] * defence->resist[0];
                    hit->element = 0;
                } else if (gear->weight[1] != 0) {
                    damage = gear->weight[1] * defence->resist[1];
                    hit->element = 1;
                } else if (gear->weight[2] != 0) {
                    damage = gear->weight[2] * defence->resist[2];
                    hit->element = 2;
                } else if (gear->weight[3] != 0) {
                    damage = gear->weight[3] * defence->resist[3];
                    hit->element = 3;
                } else if (gear->weight[4] != 0) {
                    damage = gear->weight[4] * defence->resist[4];
                    hit->element = 4;
                }
                if (gear->element == target->models->kind) {
                    guard = 0.0f;
                    hit->flags |= 0x1000;
                }
                hit->chance = gear->chance;
                hit->effects = gear->effects;
            }
            if (0.0f < damage) {
                if (!(hit->flags & 0x1000)) {
                    hit->flags |= 0x2000;
                    if (attacker->models->id == 3) {
                        guard2 = RANDF() * 5.0f + 5.0f;
                        btlChar3Gauge += guard2;
                        attacker = hit->attacker;
                    }
                }
            } else if (damage < 0.0f) {
                hit->flags |= 0x1000;
            }
            hit->stats[0] = -btlUnitHitAttackDown[attacker->id];
            hit->stats[1] = -btlUnitHitDefenseDown[attacker->id];
            damage = ((f32) offence->strength * 5.0f + (f32) offence->weapon * D_00167630[offence->buffs[0] + 5] - guard)
                     * ((100.0f - damage) * 0.01f);
            move = &btlChrParams[attacker->models->id - 1];
            if (attacker->state == 0x86) {
                hit->push = move->push_big + btlUnitHeavyHitBonus[attacker->id];
                damage *= 1.5f;
                hit->stun = move->stun_big + btlUnitHeavyHitBonus[attacker->id];
                hit->kind = 0x42;
                hit->force = (f32) move->force_big * defence->weight;
            } else {
                hit->push = move->push;
                if (offence->side != 0) {
                    hit->force = (f32) move->force * defence->weight;
                } else {
                    hit->force = (f32) move->force_alt * defence->weight;
                }
                if (attacker->vital.side > 0) {
                    hit->chance = 0.0f;
                    hit->stats[1] = 0;
                    hit->stats[0] = 0;
                }
            }
        } else if (attacker->state == 0xA3) {
            Use0011E488 *use = (Use0011E488 *) ((u8 *) gItems + gItems[attacker->move].use);

            apt_use = 0.0f;
            if (use->kind != target->models->kind) {
                apt_use = 1.0f;
            } else {
                hit->flags |= 0x1000;
            }
            hit->flags = use->type;
            switch (use->type) {
            case 5:
                damage = ((f32) use->power
                          - (f32) defence->defense * D_00167630[defence->buffs[1] + 5] * apt_use)
                         * ((f32) (100 - use->share * defence->resist[use->element]) * 0.01f);
                break;
            case 6:
                damage = ((f32) use->power - (f32) defence->magic * apt_use)
                         * ((f32) (100 - use->share * defence->resist[use->element]) * 0.01f);
                break;
            default:
                hit->fixed = 1;
                damage = use->power;
                break;
            }
            if (use->share > 0) {
                WEAKNESS(use->element, 10.0f)
            }
            hit->stats[0] = use->stats[0];
            hit->stats[1] = use->stats[1];
            hit->stats[2] = use->stats[2];
            hit->stats[3] = use->stats[3];
            hit->chance = use->chance;
            hit->effects = use->effects;
            if (use->knock != 0) {
                hit->kind = 0x42;
            }
            hit->push = use->push;
            hit->stun = use->stun;
            hit->force = (f32) use->force * defence->weight;
            hit->action = use->action;
        } else {
            Skill0011E488 *skill = &gPartyMoves[attacker->move];

            apt = 0.0f;
            if (skill->kind != target->models->kind) {
                apt = 1.0f;
            } else {
                hit->flags |= 0x1000;
            }
            hit->flags = skill->type;
            if (attacker->move < 0x29 && (target->flags64 & 0x800)) {
                goto done;
            }
            bonus = 0;
            if (attacker->move < 0x29) {
                if (attacker->move < 5) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[0]) * 0.01f;
                } else if (attacker->move < 10) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[1]) * 0.01f;
                } else if (attacker->move < 16) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[5]) * 0.01f;
                } else if (attacker->move < 21) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[2]) * 0.01f;
                } else if (attacker->move < 25) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[6]) * 0.01f;
                } else if (attacker->move < 30) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[3]) * 0.01f;
                } else if (attacker->move < 36) {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[7]) * 0.01f;
                } else {
                    rate = (f32) (skill->base + skill->growth * attacker->vital.levels[4]) * 0.01f;
                }
            } else {
                rate = (f32) (skill->base + skill->growth * attacker->level) * 0.01f;
                bonus = btlUnitSpecialPowerBonus[attacker->id];
            }
            switch (skill->type) {
            case 5:
                damage = ((f32) offence->strength * 5.0f
                          + (f32) (offence->weapon + skill->power + bonus) * D_00167630[offence->buffs[0] + 5]
                          - (f32) defence->defense * D_00167630[defence->buffs[1] + 5] * apt)
                         * rate * ((f32) (100 - skill->share * defence->resist[skill->element]) * 0.01f);
                break;
            case 6:
                damage = ((f32) offence->strength * 5.0f + (f32) (offence->spirit + skill->power + bonus)
                          - (f32) defence->magic * apt)
                         * rate * ((f32) (100 - skill->share * defence->resist[skill->element]) * 0.01f);
                break;
            case 1:
            case 2:
            case 3:
                damage = (f32) (offence->magic + skill->power) * rate;
                break;
            default:
                hit->fixed = 1;
                damage = skill->power;
                break;
            }
            if (skill->share > 0) {
                WEAKNESS(skill->element, 10.0f)
            }
            hit->stats[0] = skill->stats[0];
            hit->stats[1] = skill->stats[1];
            hit->stats[2] = skill->stats[2];
            hit->stats[3] = skill->stats[3];
            hit->chance = skill->chance;
            hit->effects = skill->effects;
            if (skill->knock != 0) {
                hit->kind = 0x42;
            }
            hit->push = skill->push;
            hit->stun = skill->stun;
            if (attacker->move < 0x29 && skill->school == 4) {
                hit->stun += btlUnitSchool4StunBonus[attacker->id];
            }
            hit->force = (f32) skill->force * defence->weight;
            hit->action = skill->action;
        }
    } else {
        Attack0011E488 *attack = &attacker->models->attacks[attacker->attack];

        hit->flags = attack->type;
        if (attack->aimed > 0 && (target->flags64 & 0x800)) {
            goto done;
        }
        switch (attack->type) {
        case 5:
            damage = ((f32) attack->power + (f32) attack->base * D_00167630[offence->buffs[0] + 5]
                      - (f32) defence->defense * D_00167630[defence->buffs[1] + 5])
                     * ((f32) (100 - attack->share * target->vital.resist[attack->element]) * 0.01f)
                     * ((f32) attack->rate * 0.01f);
            break;
        case 6:
            damage = ((f32) attack->power + (f32) attack->base - (f32) defence->magic)
                     * ((f32) (100 - attack->share * target->vital.resist[attack->element]) * 0.01f)
                     * ((f32) attack->rate * 0.01f);
            break;
        case 1:
        case 2:
        case 3:
            damage = attack->base;
            break;
        default:
            hit->fixed = 1;
            damage = attack->base;
            break;
        }
        if (attack->share > 0) {
            hit->element = attack->element;
            if (defence->resist[attack->element] > 0) {
                hit->flags |= 0x2000;
            } else if (defence->resist[attack->element] < 0) {
                hit->flags |= 0x1000;
            }
        }
        hit->stats[0] = attack->stats[0];
        hit->stats[1] = attack->stats[1];
        hit->stats[2] = attack->stats[2];
        hit->stats[3] = attack->stats[3];
        hit->chance = attack->chance;
        hit->effects = attack->effects;
        if (attack->knock != 0) {
            hit->kind = 0x42;
        }
        hit->push = attack->push;
        hit->stun = attack->stun;
        hit->force = (f32) attack->force * defence->weight;
        hit->action = attack->action;
    }
done:
    if (!hit->fixed) {
        if (btlActingUnit == 0xC) {
            damage *= RANDF() * 0.2f + 0.9f;
        } else {
            damage *= RANDF() * 0.1f + 0.95f;
        }
    }
    if (hit->flags >= 5 && hit->flags != 8) {
        if (hit->target->flags60 & 4) {
            damage *= (1.0f / 3);
            hit->flags |= 0x400;
            hit->kind = 0x43;
            hit->push = 0;
            hit->force *= (1.0f / 3);
            hit->chance *= (1.0f / 3);
            hit->stun = 0;
        } else if (hit->target->flags60 & 1) {
            hit->flags |= 0x200;
            damage *= 1.3f;
        }
        if (hit->attacker->id < 4 && hit->target->id < 4) {
            damage *= (1.0f / 3);
        }
    }
    if (hit->chance <= 0.0f) {
        hit->effects = 0;
    } else {
        hit->chance *= 0.01f;
        for (bit = 1; bit < 0x100; bit <<= 1) {
            if (hit->effects & bit) {
                if (hit->chance < RANDF()) {
                    hit->effects &= ~bit;
                }
            }
        }
    }
    if (damage < 0.0f) {
        hit->damage = 0;
    } else {
        hit->damage = damage;
    }
}
