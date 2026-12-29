/* Units as the battle's logic sees them: motion events and times, turning, attack reach, open spots, the units an area covers. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_actor.h"

#define NORMALIZE (*(void (**)(ActorVec *)) njUnitVectorSlot)
#define LINE_DISTANCE ((f32 (*)(ActorVec *, Line0010CD10 *, s32))*(s32 *)njDistanceP2LSlot)
#define DOT (*(f32 (**)(ActorVec *, ActorVec *)) njInnerProductSlot)

typedef struct {
    s32 keys[5];
    s32 values[1];
} Map165650;

typedef struct {
    u8 pad0[0x30];
    s16 *records;
} Obj10C130;

typedef struct {
    u8 pad0[0x40];
    s16 reach;              /* +0x40 */
    s16 radius;
    s16 reach2;
    s16 radius2;
} Skill0010C748;

typedef struct {
    u8 pad0[0x30];
    s16 *key;
    u8 pad34[4];
    f32 time;
} Anim0010C908;

typedef struct  {
    f32 x;
    f32 y;
} Spot0010C988;

typedef struct {
    ActorVec from;
    ActorVec dir;
} Line0010CD10;

typedef struct {
    u8 pad0[0x16];
    s8 target;                  /* +0x16 */
    s8 area;                    /* +0x17 */
    u8 pad18[4];
    s16 range;                  /* +0x1C */
    u8 pad1E[0x12];
    u8 flags;                   /* +0x30 */
    u8 pad31[0x3B];
} Move0010CD10;

typedef struct {
    s8 target;                  /* +0x0 */
    s8 area;                    /* +0x1 */
    u8 pad2[2];
    s16 range;                  /* +0x4 */
    u8 pad6[0x10];
    s8 flags;                   /* +0x16 */
} Effect0010CD10;

typedef struct {
    u8 pad0[0x48];
    s32 data;                   /* +0x48 */
    u8 pad4C[4];
} Item0010CD10;

extern Map165650 btlMotionEvents;
extern s32 btlPhase;
extern u8 *btlChrParams;
extern Actor btlUnits[];
extern u32 btlUnitMask;
extern void TimedPointPush(f32, f32, f32);
extern void BtlHudMissMarkerSet(Actor *, s32);
extern Spot0010C988 btlOpenSpotCandidates[25];
extern Item0010CD10 *gItems;
extern Move0010CD10 *gPartyMoves;
extern s32 btlAreaTargetKind;

void UtilFillWords(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 > 0) {
        do {
            *var_a0 = arg2;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 > 0);
    }
}

/* Shakes an offset: nothing on odd steps, the amounts with alternating sign on even. */
void ShakeOffset(Actor *o, f32 x, f32 y, f32 z) {
    s32 step = o->time / 2;
    s32 phase = step & 3;

    step &= 1;
    if (step) {
        o->shake.x = o->shake.y = o->shake.z = 0.0f;
    } else if (phase < 2) {
        o->shake.x = x;
        o->shake.y = y;
        o->shake.z = z;
    } else {
        o->shake.x = -x;
        o->shake.y = -y;
        o->shake.z = -z;
    }
}

/* Looks a key up in the zero-terminated list, giving its value too if asked. */
s32 BtlMotionEventFind(s32 unused, s32 key, s32 *value) {
    s32 *keys = btlMotionEvents.keys;
    s32 *values = keys + 5;

    while (*keys != 0) {
        if (*keys == key) {
            if (value != NULL) {
                *value = *values;
            }
            return 1;
        }
        keys++;
        values++;
    }
    return 0;
}

/* Walks a list of records (frame, tag, length, data) that a negative frame
   ends to the one with this tag; returns its frame and where its data starts. */
f32 BtlMotionKeyTime(Obj10C130 *o, s32 tag, s16 **out) {
    s16 *p = o->records;
    f32 frame;

    if (p != NULL && *p >= 0) {
        do {
            frame = *p++;
            if (*p == tag) {
                p++;
                if (out != NULL) {
                    *out = p;
                }
                return frame;
            }
            p++;
            p += *p + 1;
            if (p == NULL) {
                break;
            }
        } while (*p >= 0);
    }
    return frame;
}

/* Turns a unit towards its target, speeding up and slowing down; returns the
 * angle still to go. */
s32 BtlUnitTurnToTarget(Actor *unit) {
    Actor *target = &btlUnits[unit->target];
    s32 delta;
    s32 speed;
    f32 distance;

    delta = ((s32)(atan2f(target->position.x - unit->position.x, target->position.z - unit->position.z) * 65536.0 / 6.283184) - unit->angle) & 0xFFFF;
    distance = njSqrt((target->position.x - unit->position.x) * (target->position.x - unit->position.x) + (target->position.z - unit->position.z) * (target->position.z - unit->position.z));
    if (distance <= 1.0f) {
        return 0;
    }
    if (delta < 0x8000) {
        if (delta < 0x1000) {
            unit->turning += delta / 64;
        } else {
            unit->turning += 0x40;
        }
        if (unit->turning > 0x400) {
            unit->turning = 0x400;
        }
    } else {
        delta -= 0x10000;
        if (delta >= -0xFFF) {
            unit->turning += delta / 64;
        } else {
            unit->turning -= 0x40;
        }
        if (unit->turning < -0x400) {
            unit->turning = -0x400;
        }
        if (unit->turning < delta) {
            unit->turning = delta;
        }
    }
    speed = unit->turning;
    if (speed > 0) {
        unit->turning = speed - 0x20;
        if (speed - 0x20 < 0) {
            unit->turning = 0;
        }
    } else if (speed < 0) {
        unit->turning = speed + 0x20;
        if (speed + 0x20 > 0) {
            unit->turning = 0;
        }
    }
    speed = unit->turning;
    if (fabsf(delta) < fabsf(speed)) {
        unit->angle = (unit->angle + delta) & 0xFFFF;
    } else {
        unit->angle = (unit->angle + speed) & 0xFFFF;
    }
    delta = ((s32)(atan2f(target->position.x - unit->position.x, target->position.z - unit->position.z) * 65536.0 / 6.283184) - unit->angle) & 0xFFFF;
    if (delta < 0x8000) {
        return delta;
    }
    return delta - 0x10000;
}

/* The same turn with the pace and its limit given. */
s32 BtlUnitTurnToTargetAt(Actor *unit, s32 rate, s32 limit) {
    Actor *target = &btlUnits[unit->target];
    s32 delta;
    s32 speed;
    f32 distance;

    delta = ((s32)(atan2f(target->position.x - unit->position.x, target->position.z - unit->position.z) * 65536.0 / 6.283184) - unit->angle) & 0xFFFF;
    distance = njSqrt((target->position.x - unit->position.x) * (target->position.x - unit->position.x) + (target->position.z - unit->position.z) * (target->position.z - unit->position.z));
    if (distance <= 1.0f) {
        return 0;
    }
    if (delta < 0x8000) {
        if (delta < 0x1000) {
            unit->turning += delta / (0x1000 / rate);
        } else {
            unit->turning += rate;
        }
        if (unit->turning > limit) {
            unit->turning = limit;
        }
        if (delta < unit->turning) {
            unit->turning = delta;
        }
    } else {
        delta -= 0x10000;
        if (delta >= -0xFFF) {
            unit->turning += delta / (0x1000 / rate);
        } else {
            unit->turning -= rate;
        }
        if (unit->turning < -limit) {
            unit->turning = -limit;
        }
        if (unit->turning < delta) {
            unit->turning = delta;
        }
    }
    speed = unit->turning;
    if (speed > 0) {
        unit->turning = speed - rate / 2;
        if (speed - rate / 2 < 0) {
            unit->turning = 0;
        }
    } else if (speed < 0) {
        unit->turning = speed + rate / 2;
        if (speed + rate / 2 > 0) {
            unit->turning = 0;
        }
    }
    speed = unit->turning;
    if (fabsf(delta) < fabsf(speed)) {
        unit->angle = (unit->angle + delta) & 0xFFFF;
    } else {
        unit->angle = (unit->angle + speed) & 0xFFFF;
    }
    delta = ((s32)(atan2f(target->position.x - unit->position.x, target->position.z - unit->position.z) * 65536.0 / 6.283184) - unit->angle) & 0xFFFF;
    if (delta < 0x8000) {
        return delta;
    }
    return delta - 0x10000;
}

/* While attacking, tests whether the blow reaches the target. */
s32 BtlUnitAttackReaches(Actor *unit) {
    f32 reach;
    f32 radius;
    f32 x;
    f32 z;
    Actor *target;

    if (btlPhase != 0x80) {
        return 0;
    }
    if (unit->index < 4) {
        Skill0010C748 *skill = (Skill0010C748 *)(btlChrParams + (((MemberData *)unit->data)->character * 0x50 - 0x50));

        if (unit->life == 0x85) {
            reach = skill->reach;
            radius = skill->radius;
        } else {
            reach = skill->reach2;
            radius = skill->radius2;
        }
    } else {
        EnemySkill *move = &((EnemyData *)unit->data)->skills[unit->skill];

        reach = move->reach;
        radius = move->radius;
    }
    x = (unit->radius + reach) * njSin(unit->angle) + unit->position.x;
    z = (unit->radius + reach) * njCos(unit->angle) + unit->position.z;
    TimedPointPush(x, z, radius);
    target = &btlUnits[unit->target];
    if (njSqrt((x - target->position.x) * (x - target->position.x) + (z - target->position.z) * (z - target->position.z)) <= target->radius + radius) {
        BtlHudMissMarkerSet(unit, 0);
        return 1;
    }
    BtlHudMissMarkerSet(unit, 1);
    return 0;
}

void BtlMotionSetTime(Anim0010C908 *anim, f32 time) {
    s16 *key = anim->key;

    anim->time = time;
    if (key != 0) {
        do {
            if (*key < 0) {
                key = 0;
                anim->key = 0;
            } else if (*key < anim->time) {
                key += 2;
                key += *key + 1;
                anim->key = key;
            } else {
                key = 0;
            }
        } while (key != 0);
    }
    btlMotionEvents.keys[0] = 0;
}

void BtlFindOpenSpots(Spot0010C988 *out, s32 just_one) {
    f32 best[5];
    s32 chosen[5];
    s32 j;
    Spot0010C988 *spot;
    Actor *unit;
    f32 nearest;
    f32 away;
    f32 gap;
    f32 most;
    f32 share;
    s32 open;
    s32 pick;
    s32 i;
    s32 k;
    for (i = 0; i < 5; i++) {
        best[i] = -50000.0f;
        for (j = 0, spot = &btlOpenSpotCandidates[i * 5]; j < 5; j++, spot++) {
nearest = 50000.0f;
for (unit = btlUnits, k = 0; k < 12; k++, unit++) 
{
                if (unit->life >= 2) {
                    if ((unit->life == 0x80) && (unit->state == 0)) {
                        gap = njSqrt(((unit->goal.x - spot->x) * (unit->goal.x - spot->x)) + ((unit->goal.z - spot->y) * (unit->goal.z - spot->y))) - unit->radius;
                    } else {
                        gap = njSqrt(((unit->position.x - spot->x) * (unit->position.x - spot->x)) + ((unit->position.z - spot->y) * (unit->position.z - spot->y))) - unit->radius;
                    }
                    if (gap <= best[i]) {
                        nearest = gap;
                        k = 12;
                    } else
                        if (gap < nearest) {
                        nearest = gap;
                    }
                }
            }
            if (best[i] < nearest) {
                best[i] = nearest;
                chosen[i] = ((i * 4) + i) + j;
            }
        }
    }
    if (just_one == 1) {
        open = 0;
        for (i = 0; i < 5; i++) {
            if (0.0f <= best[i]) {
                open++;
            }
        }
        if (open == 0) {
            most = best[0];
            pick = chosen[0];
            for (i = 1; i < 5; i++) {
                if (most < best[i]) {
                    pick = chosen[i];
                    most = best[i];
                }
            }
            *out = btlOpenSpotCandidates[pick];
        } else {
            share = 1.0f / ((f32) open);
            for (i = 0; i < 4; i++) {
                if (0.0f <= best[i]) {
                    if ((((f32) syRand()) * (1.0f / 32768.0f)) < share) {
                        break;
                    }
                }
            }
            *out = btlOpenSpotCandidates[chosen[i]];
        }
    } else {
        for (i = 0; i < 5; i++) {
            *(out++) = btlOpenSpotCandidates[chosen[i]];
        }
    }
}

s32 BtlAreaTargetMask(Actor *unit) {
    f32 range;
    s32 area;
    s32 min = 0x40;
    s32 mask;
    Actor *target;
    Actor *other;
    s32 i;

    if (unit->index < 4) {
        switch (unit->life) {
        case 0xA0:
        case 0xA1:
        case 0xA2: {
            Move0010CD10 *move = &gPartyMoves[unit->command];

            range = move->range;
            area = move->area;
            if (move->flags & 0x80) {
                if (move->target < 5 || move->target == 8) {
                    min = 2;
                }
            }
            break;
        }
        case 0xA3: {
            Effect0010CD10 *effect = (Effect0010CD10 *) ((u8 *) gItems + gItems[unit->command].data);

            range = effect->range;
            area = effect->area;
            if (effect->flags & 0x80) {
                if (effect->target < 5 || effect->target == 8) {
                    min = 2;
                }
            }
            break;
        }
        }
    } else {
        EnemySkill *skill = &((EnemyData *)unit->data)->skills[unit->skill];

        range = skill->range;
        area = skill->area;
    }
    mask = 0;
    target = &btlUnits[unit->target];
    switch (area) {
    case 1:
    case 4:
    case 8:
        mask = 1 << target->index;
        break;
    case 2:
    case 5:
        other = btlUnits;
        if (target->index >= 4) {
            other += 4;
        }
        i = target->index <= 3 ? 3 : 7;
        for (; i >= 0; i--, other++) {
            if (other->life >= min &&
                njSqrt((other->position.x - target->position.x) * (other->position.x - target->position.x) +
                     (other->position.z - target->position.z) * (other->position.z - target->position.z)) <= range) {
                mask |= 1 << other->index;
            }
        }
        break;
    case 3:
    case 6:
        other = btlUnits;
        if (target->index >= 4) {
            other += 4;
        }
        i = target->index <= 3 ? 3 : 7;
        for (; i >= 0; i--, other++) {
            if (other->life >= min) {
                mask |= 1 << other->index;
            }
        }
        break;
    case 7: {
        Line0010CD10 line;
        ActorVec dir;
        ActorVec pos;
        ActorVec rel;
        ActorVec ahead;

        line.from.x = unit->position.x;
        line.from.y = 0.0f;
        line.from.z = unit->position.z;
        dir.x = target->position.x - unit->position.x;
        dir.y = 0.0f;
        dir.z = target->position.z - unit->position.z;
        NORMALIZE(&dir);
        line.dir.x = dir.x;
        line.dir.y = dir.y;
        line.dir.z = dir.z;
        other = btlUnits;
        if (target->index >= 4) {
            other += 4;
        }
        i = target->index <= 3 ? 3 : 7;
        for (; i >= 0; i--, other++) {
            if (other->life >= min) {
                pos.x = other->position.x;
                pos.z = other->position.z;
                pos.y = 0.0f;
                if (LINE_DISTANCE(&pos, &line, 0) <= range) {
                    rel.x = other->position.x - unit->position.x;
                    rel.y = 0.0f;
                    rel.z = other->position.z - unit->position.z;
                    ahead.x = line.dir.x;
                    ahead.y = line.dir.y;
                    ahead.z = line.dir.z;
                    if (DOT(&rel, &ahead) > 0.0f) {
                        mask |= 1 << other->index;
                    }
                }
            }
        }
        break;
    }
    case 9:
    case 10:
    case 11:
    case 12:
        if (area == 10) {
            other = unit->index >= 4 ? btlUnits : &btlUnits[4];
            i = unit->index <= 3 ? 7 : 3;
        } else if (area == 12) {
            other = unit->index >= 4 ? &btlUnits[4] : btlUnits;
            i = unit->index <= 3 ? 3 : 7;
        } else {
            other = target->index >= 4 ? &btlUnits[4] : btlUnits;
            i = target->index <= 3 ? 3 : 7;
        }
        for (; i >= 0; i--, other++) {
            if (other->life >= min &&
                njSqrt((other->position.x - target->position.x) * (other->position.x - target->position.x) +
                     (other->position.z - target->position.z) * (other->position.z - target->position.z)) <= range) {
                mask |= 1 << other->index;
            }
        }
        break;
    case 13:
        for (i = 0, other = btlUnits; i < 12; i++, other++) {
            if (other->life >= min &&
                njSqrt((other->position.x - target->position.x) * (other->position.x - target->position.x) +
                     (other->position.z - target->position.z) * (other->position.z - target->position.z)) <= range) {
                mask |= 1 << other->index;
            }
        }
        break;
    case 15:
        for (i = 0, other = btlUnits; i < 12; i++, other++) {
            if (other->life >= min) {
                mask |= 1 << other->index;
            }
        }
        break;
    }
    btlUnitMask = mask;
    btlAreaTargetKind = area;
    return mask;
}
