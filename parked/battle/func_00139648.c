/* Parked: score 3615. Chooses a command's target; one register more is saved by the disc. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[0x24];
    Vec3 position;
    u8 unk8C[0x1C8];
} Actor;
typedef struct  {
    u8 unk0[0x18];
    Actor *actor;
    u8 unk1C[0x24];
    s32 cursor;
    s32 list[12];
    s32 count;
} Targets;
extern Actor btlUnits[];
extern volatile s32 btlUnitMask;
extern s32 func_00159610(Actor *actor, s32 kind, s32 flags);
extern Targets *btlTargetMenu;
extern f32 (*njSqrtSlot)(f32);
extern Targets *btlTargetMenu;
extern f32 (*njSqrtSlot)(f32);

void func_00139648(s32 kind, s32 mode, s32 unused, s32 first, s32 last) {
    Actor *new_var;
    s32 i;
    s32 i_n2;
    s32 j;
    s32 temp_new;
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
        case 3:
            btlTargetMenu->count = 13;
            btlTargetMenu->actor->target = btlTargetMenu->actor->index;
            btlUnitMask = 0;
            for (first = 0; first < 4; first++) {
            new_var = btlUnits;
            if (mode == 1) {
                if (btlUnits[first].state >= 2) {
                    btlUnitMask |= 1 << first;
                }
            } else
                if (new_var[first].state >= 0x40) {
                btlUnitMask |= 1 << first;
            }
        }
            return;
        case 6:
        case 15:
            btlTargetMenu->count = 14;
            btlTargetMenu->actor->target = func_00159610(btlTargetMenu->actor, 0, 0x1004);
            btlUnitMask = 0;
            for (first = (kind == 15) ? (0) : (4); first < 12; first++) {
            if (new_var[first].state >= 0x40) {
                btlUnitMask |= 1 << first;
            }
        }
            return;
        case 8:
        case 10:
        case 12:
            btlTargetMenu->count = 1;
            btlTargetMenu->cursor = 0;
            btlTargetMenu->list[0] = (btlTargetMenu->actor->target = btlTargetMenu->actor->index);
            return;
    }
    temp_new = btlUnits[first].index;
    {
        s32 *list;
        btlTargetMenu->count = 0;
        list = btlTargetMenu->list;
        for (; first < last; first++) {
            if (mode != 1) {
                if (btlUnits[first].state >= 0x40) {
                    *(list++) = temp_new;
                    btlTargetMenu->count++;
                } else
                    if (new_var[first].state >= 2) {
                    *(list++) = temp_new;
                    btlTargetMenu->count++;
                }
            }
        }
    }
    {
        s32 *a = btlTargetMenu->list;
        for (i_n2 = 0; i_n2 < (btlTargetMenu->count - 1); i_n2++, a++) {
            s32 *b = a + 1;
            for (j = i_n2 + 1; j < btlTargetMenu->count; j++, b++) {
                s32 x = *a;
                s32 y = *b;
                if (btlUnits[y].position.x < btlUnits[x].position.x) {
                    *a = y;
                    *b = x;
                }
            }
        }
    }
    i = btlTargetMenu->count;
    if (mode == 1) {
        s32 *list = btlTargetMenu->list;
        for (i = 0; i < btlTargetMenu->count; i++, list++) {
            if (((*list) == btlTargetMenu->actor->target) && (btlUnits[*list].state == 2)) {
                break;
            }
        }
        if (i >= btlTargetMenu->count) {
            list = btlTargetMenu->list;
            for (i = 0; i < btlTargetMenu->count; i++, list++) {
                if (btlUnits[*list].state == 2) {
                    break;
                }
            }
        }
    }
    if (i < btlTargetMenu->count) {
        btlTargetMenu->cursor = i;
    } else {
        s32 *list = btlTargetMenu->list;
        for (i = 0; i < btlTargetMenu->count; i++, list++) {
            if ((*list) == btlTargetMenu->actor->target) {
                break;
            }
        }
        if (i < btlTargetMenu->count) {
            btlTargetMenu->cursor = i;
        } else {
            f32 best = 99999.9f;
            list = btlTargetMenu->list;
            for (i = 0; i < btlTargetMenu->count; i++, list++) {
                f32 z = btlUnits[*list].position.z - btlTargetMenu->actor->position.z;
                f32 distance = njSqrtSlot(((new_var[*list].position.x - btlTargetMenu->actor->position.x) * (new_var[*list].position.x - btlTargetMenu->actor->position.x)) + (z * z));
                if (distance < best) {
                    best = distance;
                    btlTargetMenu->cursor = i;
                }
            }
        }
    }
    btlTargetMenu->actor->target = btlTargetMenu->list[btlTargetMenu->cursor];
}
