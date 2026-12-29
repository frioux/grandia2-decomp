#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[0x24];
    Vec3 position;
    u8 unk8C[0x1C8];
} Actor;

typedef struct {
    u8 unk0[0x18];
    Actor *actor;
    u8 unk1C[0x24];
    s32 cursor;
    s32 list[12];
    s32 count;
} Targets;

extern Actor btlUnits[];
extern s32 btlUnitMask;
extern Targets *btlTargetMenu;
extern s32 func_00159610(Actor *actor, s32 kind, s32 flags);

/* Lists the units a command may be aimed at, from the left, and picks the first choice. */
void func_00139648(s32 kind, s32 mode) {
    s32 *list;
    s32 first;
    s32 last;
    s32 i;

    switch (kind) {
    case 1:
    case 2:
    case 11:
        first = 0;
        last = 4;
        break;
    case 4:
    case 5:
    case 7:
    case 9:
        first = 4;
        last = 12;
        break;
    case 3: {
        Actor *unit;

        btlTargetMenu->count = 13;
        btlTargetMenu->actor->target = btlTargetMenu->actor->index;
        btlUnitMask = 0;
        for (first = 0, unit = btlUnits; first < 4; first++, unit++) {
            if ((mode == 1 && unit->state >= 2) || (mode != 1 && unit->state >= 0x40)) {
                btlUnitMask |= 1 << first;
            }
        }
        return;
    }
    case 6:
    case 15: {
        Actor *unit;

        btlTargetMenu->count = 14;
        btlTargetMenu->actor->target = func_00159610(btlTargetMenu->actor, 0, 0x1004);
        btlUnitMask = 0;
        for (first = kind == 15 ? 0 : 4, unit = &btlUnits[first]; first < 12; first++, unit++) {
            if (unit->state >= 0x40) {
                btlUnitMask |= 1 << first;
            }
        }
        return;
    }
    case 8:
    case 10:
    case 12:
        btlTargetMenu->count = 1;
        btlTargetMenu->cursor = 0;
        btlTargetMenu->list[0] = btlTargetMenu->actor->target = btlTargetMenu->actor->index;
        return;
    }
    {
        Actor *unit;
        s32 *slot = btlTargetMenu->list;

        btlTargetMenu->count = 0;
        for (unit = &btlUnits[first]; first < last; first++, unit++) {
            if ((mode == 1 && unit->state >= 2) || (mode != 1 && unit->state >= 0x40)) {
                *slot++ = unit->index;
                btlTargetMenu->count++;
            }
        }
    }
    {
        s32 *slot = btlTargetMenu->list;
        s32 i;
        s32 j;

        for (i = 0; i < btlTargetMenu->count - 1; i++, slot++) {
            s32 *other = slot + 1;

            for (j = i + 1; j < btlTargetMenu->count; j++, other++) {
                s32 a = *slot;
                s32 b = *other;

                if (btlUnits[b].position.x < btlUnits[a].position.x) {
                    *slot = b;
                    *other = a;
                }
            }
        }
    }
    i = btlTargetMenu->count;
    if (mode == 1) {
        for (i = 0, list = btlTargetMenu->list; i < btlTargetMenu->count; i++, list++) {
            if (*list == btlTargetMenu->actor->target && btlUnits[*list].state == 2) {
                break;
            }
        }
        if (i >= btlTargetMenu->count) {
            for (i = 0, list = btlTargetMenu->list; i < btlTargetMenu->count; i++, list++) {
                if (btlUnits[*list].state == 2) {
                    break;
                }
            }
        }
    }
    if (i < btlTargetMenu->count) {
        btlTargetMenu->cursor = i;
    } else {
        for (i = 0, list = btlTargetMenu->list; i < btlTargetMenu->count; i++, list++) {
            if (*list == btlTargetMenu->actor->target) {
                break;
            }
        }
        if (i < btlTargetMenu->count) {
            btlTargetMenu->cursor = i;
        } else {
            f32 best = 99999.9f;

            for (i = 0, list = btlTargetMenu->list; i < btlTargetMenu->count; i++, list++) {
                f32 x = btlUnits[*list].position.x - btlTargetMenu->actor->position.x;
                f32 z = btlUnits[*list].position.z - btlTargetMenu->actor->position.z;
                f32 distance = njSqrt(x * x + z * z);

                if (distance < best) {
                    best = distance;
                    btlTargetMenu->cursor = i;
                }
            }
        }
    }
    btlTargetMenu->actor->target = btlTargetMenu->list[btlTargetMenu->cursor];
}
