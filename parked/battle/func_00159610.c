/* Parked: score 678, same size. Picks an action's target; registers of the two loops over the units differ. */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    s32 next;
    u8 unk50[0xC];
    s32 target;
    u8 unk60[0x254 - 0x60];
} Actor;

typedef struct {
    s32 second;
    s32 first;
    Actor *self;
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
    f32 step;
    s32 from;
    s32 to;
    s32 count;
    s32 first;
    Actor *actor;
    s32 i;
    s32 j;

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
    for (j = from, actor = &btlUnits[from]; j < to; j++, actor++) {
        if (actor->state >= 0x40) {
            count++;
        }
    }
    if (count == 0) {
        return self->index;
    }
    step = 1.0f / count;
    for (actor = &btlUnits[from], i = from; i < to - 1; i++, actor++) {
        if (actor->state >= 0x40) {
            r -= step;
            if (r <= 0.0f) {
                break;
            }
        }
    }
    pick.first = -1;
    pick.self = self;
    pick.chosen = i;
    pick.second = -1;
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
            i = btlUnits[pick.chosen].next;
            if (i > 0 && btlUnits[i].state >= 0x40) {
                return i;
            }
            return pick.chosen;
        case 39:
            if (Random() < 0.6f) {
                i = btlUnits[pick.chosen].next;
                if (i > 0 && btlUnits[i].state >= 0x40) {
                    return i;
                }
            }
            return pick.chosen;
        case 40:
            AiPickByStat(&pick, from, to, 5);
            break;
        case 41:
            AiPickByStat(&pick, from, to, 6);
            break;
        default:
            return pick.chosen;
    }
    r = Random();
    if (range >= 0x1000 || r < 0.5f) {
        if (pick.first >= 0) {
            return pick.first;
        }
    } else if (r < 0.8f) {
        if (pick.second >= 0) {
            return pick.second;
        }
    }
    return pick.chosen;
}
