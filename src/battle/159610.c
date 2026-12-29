#include "common.h"
#include "slots.h"

typedef struct {
    s32 index;
    s32 next;
    u8 unk8[0x40];
    s32 state;
    u8 unk4C[0x10];
    s32 target;
    u8 unk60[0x254 - 0x60];
} Actor;

typedef struct {
    Actor *self;
    s32 first;
    s32 second;
    s32 chosen;
} Pick;

extern Actor btlUnits[];
extern f32 btlUnitTargetDraw[];
extern void AiPickNearestTwo(Pick *, s32, s32);
extern void TurnGaugeFindRearmost(Pick *, s32, s32);
extern void AiFindByCrowding(Pick *, s32, s32, s32);
extern void AiPickByStat(Pick *, s32, s32, s32);
extern void AiPickByAilment(Pick *, s32, s32, s32, s32);
extern void AiPickByParam(Pick *, s32, s32, s32);

#define Random() (syRand() * (1.0f / 32768.0f))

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
            if (btlUnits[i].state >= 0x40) {
                total += btlUnitTargetDraw[i];
            }
        }
        if (total > 0.0f && Random() <= total) {
            total *= Random();
            for (i = 0; i < 4; i++) {
                if (btlUnits[i].state >= 0x40) {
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
        if (actor->state >= 0x40) {
            count++;
        }
    }
    if (count == 0) {
        return self->index;
    }
    step = 1.0f / count;
    for (j = from, actor = &btlUnits[j]; j < to - 1; j++, actor++) {
        if (actor->state >= 0x40) {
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
            i = self->target;
            if (i >= from && i < to && btlUnits[i].state >= 0x40) {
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
        if (btlUnits[0].state >= 0x40) {
            return 0;
        }
        return pick.chosen;
    case 38:
        next = btlUnits[pick.chosen].next;
        if (next > 0 && btlUnits[next].state >= 0x40) {
            return next;
        }
        return pick.chosen;
    case 39:
        if (Random() < 0.6f) {
            next = btlUnits[pick.chosen].next;
            if (next > 0 && btlUnits[next].state >= 0x40) {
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
