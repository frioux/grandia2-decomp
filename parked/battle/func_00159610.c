/* Parked: score 678, same size. Picks an action's target; registers of the two loops over the units differ. */
#include "common.h"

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

extern Actor D_00161B18[];
extern f32 D_00166128[];
extern void func_00159F08(Pick *, s32, s32);
extern void func_0015A028(Pick *, s32, s32);
extern void func_0015A0F8(Pick *, s32, s32, s32);
extern void func_0015A338(Pick *, s32, s32, s32);
extern void func_0015A538(Pick *, s32, s32, s32, s32);
extern void func_0015A698(Pick *, s32, s32, s32);

#define Random() ((*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f))

s32 func_00159610(Actor *self, s32 mode, s32 range) {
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
            if (D_00161B18[i].state >= 0x40) {
                total += D_00166128[i];
            }
        }
        if (total > 0.0f && Random() <= total) {
            total *= Random();
            for (i = 0; i < 4; i++) {
                if (D_00161B18[i].state >= 0x40) {
                    total -= D_00166128[i];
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
    for (j = from, actor = &D_00161B18[from]; j < to; j++, actor++) {
        if (actor->state >= 0x40) {
            count++;
        }
    }
    if (count == 0) {
        return self->index;
    }
    step = 1.0f / count;
    for (actor = &D_00161B18[from], i = from; i < to - 1; i++, actor++) {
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
            func_00159F08(&pick, from, to);
            break;
        case 5:
            func_0015A028(&pick, from, to);
            break;
        case 6:
            if (Random() < 0.6f) {
                i = self->target;
                if (i >= from && i < to && D_00161B18[i].state >= 0x40) {
                    return i;
                }
            }
            return pick.chosen;
        case 7:
            func_0015A0F8(&pick, from, to, 0);
            break;
        case 8:
            func_0015A0F8(&pick, from, to, 1);
            break;
        case 9:
            func_0015A338(&pick, from, to, 0);
            break;
        case 10:
            func_0015A338(&pick, from, to, 0x100);
            break;
        case 11:
            func_0015A338(&pick, from, to, 1);
            break;
        case 12:
            func_0015A338(&pick, from, to, 0x101);
            break;
        case 13:
            func_0015A338(&pick, from, to, 2);
            break;
        case 14:
            func_0015A338(&pick, from, to, 0x102);
            break;
        case 15:
            func_0015A338(&pick, from, to, 3);
            break;
        case 16:
            func_0015A338(&pick, from, to, 0x103);
            break;
        case 17:
            func_0015A338(&pick, from, to, 4);
            break;
        case 18:
            func_0015A338(&pick, from, to, 0x104);
            break;
        case 19:
            func_0015A538(&pick, from, to, 1, 1);
            break;
        case 20:
            func_0015A538(&pick, from, to, 1, 0);
            break;
        case 21:
            func_0015A698(&pick, from, to, 0);
            break;
        case 22:
            func_0015A698(&pick, from, to, 0x100);
            break;
        case 23:
            func_0015A698(&pick, from, to, 1);
            break;
        case 24:
            func_0015A698(&pick, from, to, 0x101);
            break;
        case 25:
            func_0015A698(&pick, from, to, 2);
            break;
        case 26:
            func_0015A698(&pick, from, to, 0x102);
            break;
        case 27:
            func_0015A698(&pick, from, to, 3);
            break;
        case 28:
            func_0015A698(&pick, from, to, 0x103);
            break;
        case 29:
            func_0015A538(&pick, from, to, 0x40, 0x40);
            first = pick.first;
            func_0015A538(&pick, from, to, 0x20, 0x20);
            if (first >= 0 && (pick.first < 0 || Random() < 0.5f)) {
                pick.chosen = first;
                pick.second = first;
                pick.first = first;
            }
            break;
        case 30:
            func_0015A538(&pick, from, to, 0x60, 0);
            break;
        case 31:
            func_0015A538(&pick, from, to, 0x40, 0);
            break;
        case 32:
            func_0015A538(&pick, from, to, 0x20, 0);
            break;
        case 33:
            func_0015A538(&pick, from, to, 4, 4);
            break;
        case 34:
            func_0015A538(&pick, from, to, 4, 0);
            break;
        case 35:
            func_0015A538(&pick, from, to, 2, 2);
            break;
        case 36:
            func_0015A538(&pick, from, to, 2, 0);
            break;
        case 37:
            if (D_00161B18[0].state >= 0x40) {
                return 0;
            }
            return pick.chosen;
        case 38:
            i = D_00161B18[pick.chosen].next;
            if (i > 0 && D_00161B18[i].state >= 0x40) {
                return i;
            }
            return pick.chosen;
        case 39:
            if (Random() < 0.6f) {
                i = D_00161B18[pick.chosen].next;
                if (i > 0 && D_00161B18[i].state >= 0x40) {
                    return i;
                }
            }
            return pick.chosen;
        case 40:
            func_0015A338(&pick, from, to, 5);
            break;
        case 41:
            func_0015A338(&pick, from, to, 6);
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
