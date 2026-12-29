/* Choosing whom the AI's actions aim at. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#define Random() (syRand() * (1.0f / 32768.0f))
#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    Actor *self;
    s32 first;
    s32 second;
    s32 chosen;
} Pick;

typedef struct {
    s32 unk0;
    s32 first;
    s32 second;
} Choice;

extern Actor btlUnits[];
extern f32 btlUnitTargetDraw[];
extern s32 btlEnemyUnits;

void AiPickNearestTwo(Pick *pick, s32 from, s32 to);
void TurnGaugeFindRearmost(Pick *pick, s32 from, s32 to);
void AiFindByCrowding(Choice *choice, s32 start, s32 end, s32 ascending);
void AiPickByStat(Choice *choice, s32 i, s32 end, s32 flags);
void AiPickByAilment(Pick *pick, s32 from, s32 to, u32 mask, s32 value);
void AiPickByParam(Choice *choice, s32 i, s32 end, s32 flags);

s32 AiPickTarget(Actor *self, s32 mode, s32 range) {
    Pick pick;
    f32 total;
    f32 r;
    f32 roll;
    f32 step;
    s32 from;
    s32 to;
    s32 count;
    s32 first;
    Actor *actor;
    s32 i;
    s32 j;
    s32 next;

    if (self->index >= 4 && mode != 1) {
        total = 0.0f;
        for (i = 0; i < 4; i++) {
            if (btlUnits[i].life >= 0x40) {
                total += btlUnitTargetDraw[i];
            }
        }
        if (total > 0.0f && Random() <= total) {
            total *= Random();
            for (i = 0; i < 4; i++) {
                if (btlUnits[i].life >= 0x40) {
                    total -= btlUnitTargetDraw[i];
                    if (total <= 0.0f) {
                        break;
                    }
                }
            }
            if (i < 4) {
                return i;
            }
        }
    }
    if (mode == 2) {
        from = 0;
        to = 12;
    } else if (mode == 1 && self->index < 4) {
        from = 0;
        to = 4;
    } else if (mode == 0 && self->index < 4) {
        from = 4;
        to = 12;
    } else if (mode == 0) {
        from = 0;
        to = 4;
    } else {
        from = 4;
        to = 12;
    }
    r = Random();
    count = 0;
    for (i = from, actor = &btlUnits[i]; i < to; i++, actor++) {
        if (actor->life >= 0x40) {
            count++;
        }
    }
    if (count == 0) {
        return self->index;
    }
    step = 1.0f / count;
    for (j = from, actor = &btlUnits[j]; j < to - 1; j++, actor++) {
        if (actor->life >= 0x40) {
            r -= step;
            if (r <= 0.0f) {
                break;
            }
        }
    }
    pick.self = self;
    pick.second = -1;
    pick.chosen = j;
    pick.first = -1;
    switch (range & 0xFF) {
    case 3:
        return self->index;
    case 4:
        AiPickNearestTwo(&pick, from, to);
        break;
    case 5:
        TurnGaugeFindRearmost(&pick, from, to);
        break;
    case 6:
        if (Random() < 0.6f) {
            i = self->unk5C;
            if (i >= from && i < to && btlUnits[i].life >= 0x40) {
                return i;
            }
        }
        return pick.chosen;
    case 7:
        AiFindByCrowding(&pick, from, to, 0);
        break;
    case 8:
        AiFindByCrowding(&pick, from, to, 1);
        break;
    case 9:
        AiPickByStat(&pick, from, to, 0);
        break;
    case 10:
        AiPickByStat(&pick, from, to, 0x100);
        break;
    case 11:
        AiPickByStat(&pick, from, to, 1);
        break;
    case 12:
        AiPickByStat(&pick, from, to, 0x101);
        break;
    case 13:
        AiPickByStat(&pick, from, to, 2);
        break;
    case 14:
        AiPickByStat(&pick, from, to, 0x102);
        break;
    case 15:
        AiPickByStat(&pick, from, to, 3);
        break;
    case 16:
        AiPickByStat(&pick, from, to, 0x103);
        break;
    case 17:
        AiPickByStat(&pick, from, to, 4);
        break;
    case 18:
        AiPickByStat(&pick, from, to, 0x104);
        break;
    case 19:
        AiPickByAilment(&pick, from, to, 1, 1);
        break;
    case 20:
        AiPickByAilment(&pick, from, to, 1, 0);
        break;
    case 21:
        AiPickByParam(&pick, from, to, 0);
        break;
    case 22:
        AiPickByParam(&pick, from, to, 0x100);
        break;
    case 23:
        AiPickByParam(&pick, from, to, 1);
        break;
    case 24:
        AiPickByParam(&pick, from, to, 0x101);
        break;
    case 25:
        AiPickByParam(&pick, from, to, 2);
        break;
    case 26:
        AiPickByParam(&pick, from, to, 0x102);
        break;
    case 27:
        AiPickByParam(&pick, from, to, 3);
        break;
    case 28:
        AiPickByParam(&pick, from, to, 0x103);
        break;
    case 29:
        AiPickByAilment(&pick, from, to, 0x40, 0x40);
        first = pick.first;
        AiPickByAilment(&pick, from, to, 0x20, 0x20);
        if (first >= 0 && (pick.first < 0 || Random() < 0.5f)) {
            pick.chosen = first;
            pick.second = first;
            pick.first = first;
        }
        break;
    case 30:
        AiPickByAilment(&pick, from, to, 0x60, 0);
        break;
    case 31:
        AiPickByAilment(&pick, from, to, 0x40, 0);
        break;
    case 32:
        AiPickByAilment(&pick, from, to, 0x20, 0);
        break;
    case 33:
        AiPickByAilment(&pick, from, to, 4, 4);
        break;
    case 34:
        AiPickByAilment(&pick, from, to, 4, 0);
        break;
    case 35:
        AiPickByAilment(&pick, from, to, 2, 2);
        break;
    case 36:
        AiPickByAilment(&pick, from, to, 2, 0);
        break;
    case 37:
        if (btlUnits[0].life >= 0x40) {
            return 0;
        }
        return pick.chosen;
    case 38:
        next = btlUnits[pick.chosen].unk4;
        if (next > 0 && btlUnits[next].life >= 0x40) {
            return next;
        }
        return pick.chosen;
    case 39:
        if (Random() < 0.6f) {
            next = btlUnits[pick.chosen].unk4;
            if (next > 0 && btlUnits[next].life >= 0x40) {
                return next;
            }
        }
        return pick.chosen;
    case 40:
        AiPickByStat(&pick, from, to, 5);
        break;
    case 41:
        AiPickByStat(&pick, from, to, 6);
        break;
    case 1:
    case 2:
    default:
        return pick.chosen;
    }
    roll = Random();
    if (range >= 0x1000 || roll < 0.5f) {
        if (pick.first >= 0) {
            return pick.first;
        }
    } else if (roll < 0.8f) {
        if (pick.second >= 0) {
            return pick.second;
        }
    }
    return pick.chosen;
}

void AiPickNearestTwo(Pick *pick, s32 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 distance;
    f32 dx;
    f32 dz;
    s32 i;

    best[0] = best[1] = 999999.875f;
    i = from;
    actor = &btlUnits[i];
    for (i = from; i < to; i++, actor++) {
        if (actor->life >= 0x40 && actor->index != pick->self->index) {
            dx = pick->self->position.x - actor->position.x;
            dz = pick->self->position.z - actor->position.z;
            distance = njSqrt(dx * dx + dz * dz);
            if (distance < best[0]) {
                best[1] = best[0];
                best[0] = distance;
                pick->second = pick->first;
                pick->first = i;
            } else if (distance < best[1]) {
                best[1] = distance;
                pick->second = i;
            }
        }
    }
}

/* The two units furthest behind on the turn gauge. */
void TurnGaugeFindRearmost(Pick *pick, s32 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 place;
    s32 i;
    best[0] = (best[1] = 999999.875f);
    for (i = from, actor = &btlUnits[i]; i < to; i++, actor++) {
        if (actor->life >= 0x40) {
            place = actor->charge;
            if (actor->unkC0 != 2) {
                place += 1.0f;
            }
            if (place < best[0]) {
                best[1] = best[0];
                best[0] = place;
                pick->second = pick->first;
                pick->first = i;
            } else
                if (place < best[1]) {
                pick->second = i;
                best[1] = place;
            }
        }
    }
}

void AiFindByCrowding(Choice *choice, s32 start, s32 end, s32 ascending) {
    Actor *unit = &btlUnits[start];
    Actor *other;
    f32 best[2];
    f32 count;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    best[1] = !ascending ? -1.0f : 13.0f;
    best[0] = best[1];
    for (i = start; i < end; i++, unit++) {
        if (unit->life >= 0x40) {
            count = syRand() * (1.0f / 32768.0f) * 0.5f;
            for (other = &btlUnits[start], j = start; j < end; j++, other++) {
                if (other->life >= 0x40) {
                    dx = unit->position.x - other->position.x;
                    dz = unit->position.z - other->position.z;
                    if (njSqrt(dx * dx + dz * dz) < 400.0f) {
                        count += 1.0f;
                    }
                }
            }
            if (!ascending ? best[0] < count : count < best[0]) {
                best[1] = best[0];
                best[0] = count;
                choice->second = choice->first;
                choice->first = i;
            } else if (!ascending ? best[1] < count : count < best[1]) {
                best[1] = count;
                choice->second = i;
            }
        }
    }
}

void AiPickByStat(Choice *choice, s32 i, s32 end, s32 flags) {
    Actor *unit = &btlUnits[i];
    s32 ascending = flags < 0x100;
    f32 best[2];
    s32 offset;

    do {
        best[0] = best[1] = !ascending ? 99999.0f : -99999.0f;
        switch (flags & 0xFF) {
        case 1:
            offset = 0x2C;
            break;
        case 2:
            offset = 0x30;
            break;
        case 3:
            offset = 0x34;
            break;
        case 4:
            offset = 0x38;
            break;
        case 5:
            offset = 0x28;
            break;
        case 6:
            offset = 0x18;
            break;
        default:
            offset = 0x10;
            break;
        }
    } while (0);
    for (; i < end; i++, unit++) {
        if (unit->life >= 0x40) {
            f32 value = *(s32 *)((u8 *)unit + 0x124 + offset);

            value += SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 0.5f;
            if (!ascending ? value < best[0] : best[0] < value) {
                best[1] = best[0];
                best[0] = value;
                choice->second = choice->first;
                choice->first = i;
            } else if (!ascending ? value < best[1] : best[1] < value) {
                best[1] = value;
                choice->second = i;
            }
        }
    }
}

/* Any one of the units whose status under `mask` is `value`. */
void AiPickByAilment(Pick *pick, s32 from, s32 to, u32 mask, s32 value) {
    f32 roll = syRand() * (1.0f / 32768.0f);
    s32 count = 0;
    f32 step;
    Actor *actor;
    s32 i;

    for (i = from, actor = &btlUnits[i]; i < to; i++, actor++) {
        if (actor->life >= 0x40 && (actor->status & mask) == value) {
            count++;
        }
    }
    if (count != 0) {
        step = 1.0f / count;
        for (i = from, actor = &btlUnits[i]; i < to - 1; i++, actor++) {
            if (actor->life >= 0x40 && (actor->status & mask) == value) {
                roll -= step;
                if (roll <= 0.0f) {
                    break;
                }
            }
        }
        pick->first = pick->second = pick->chosen = i;
    }
}

void AiPickByParam(Choice *choice, s32 i, s32 end, s32 flags) {
    Actor *unit = &btlUnits[i];
    s32 ascending = flags < 0x100;
    f32 best[2];
    s32 offset;

    best[0] = best[1] = !ascending ? 99.0f : -99.0f;
    do {
    switch (flags & 0xFF) {
    case 1:
        offset = 0xE8;
        break;
    case 2:
        offset = 0xEC;
        break;
    case 3:
        offset = 0xF0;
        break;
    default:
        offset = 0xE4;
        break;
    }
    } while (0);
    for (; i < end; i++, unit++) {
        if (unit->life >= 0x40) {
            f32 value = *(s32 *)((u8 *)unit + 0x124 + offset);

            value += SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 0.5f;
            if (!ascending ? value < best[0] : best[0] < value) {
                best[1] = best[0];
                best[0] = value;
                choice->second = choice->first;
                choice->first = i;
            } else if (!ascending ? value < best[1] : best[1] < value) {
                best[1] = value;
                choice->second = i;
            }
        }
    }
}

s32 AiAnyEnemyOutranks(void *arg0) {
    s32 *var_a0;
    s32 var_v1;

    var_a0 = &btlEnemyUnits;
    var_v1 = 0;
loop_1:
    var_v1 += 1;
    if (*(s32 *)((u8 *)(var_a0) + 0x128) >= *(s32 *)((u8 *)(arg0) + 0x128)) {
        return 1;
    }
    var_a0 += 149;
    if (var_v1 >= 8) {
        return 0;
    }
    goto loop_1;
}
