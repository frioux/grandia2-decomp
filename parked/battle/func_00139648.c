/* Parked: score 3645. Chooses a command's target; one register more is saved by the disc. */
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
extern Actor D_00161B18[];
extern volatile s32 D_00164EC8;
extern s32 func_00159610(Actor *actor, s32 kind, s32 flags);
extern Targets *D_001703A0;
extern f32 (*D_00100A4C)(f32);
extern Targets *D_001703A0;
extern f32 (*D_00100A4C)(f32);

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
            D_001703A0->count = 13;
            D_001703A0->actor->target = D_001703A0->actor->index;
            D_00164EC8 = 0;
            for (first = 0; first < 4; first++) {
            new_var = D_00161B18;
            if (mode == 1) {
                if (D_00161B18[first].state >= 2) {
                    D_00164EC8 |= 1 << first;
                }
            } else
                if (new_var[first].state >= 0x40) {
                D_00164EC8 |= 1 << first;
            }
        }
            return;
        case 6:
        case 15:
            D_001703A0->count = 14;
            D_001703A0->actor->target = func_00159610(D_001703A0->actor, 0, 0x1004);
            D_00164EC8 = 0;
            for (first = (kind == 15) ? (0) : (4); first < 12; first++) {
            if (new_var[first].state >= 0x40) {
                D_00164EC8 |= 1 << first;
            }
        }
            return;
        case 8:
        case 10:
        case 12:
            D_001703A0->count = 1;
            D_001703A0->cursor = 0;
            D_001703A0->list[0] = (D_001703A0->actor->target = D_001703A0->actor->index);
            return;
    }
    temp_new = D_00161B18[first].index;
    {
        s32 *list;
        D_001703A0->count = 0;
        list = D_001703A0->list;
        for (; first < last; first++) {
            if (mode != 1) {
                if (D_00161B18[first].state >= 0x40) {
                    *(list++) = temp_new;
                    D_001703A0->count++;
                } else
                    if (new_var[first].state >= 2) {
                    *(list++) = temp_new;
                    D_001703A0->count++;
                }
            }
        }
    }
    {
        s32 *a = D_001703A0->list;
        for (i_n2 = 0; i_n2 < (D_001703A0->count - 1); i_n2++, a++) {
            s32 *b = a + 1;
            for (j = i_n2 + 1; j < D_001703A0->count; j++, b++) {
                s32 x = *a;
                s32 y = *b;
                if (D_00161B18[y].position.x < D_00161B18[x].position.x) {
                    *a = y;
                    *b = x;
                }
            }
        }
    }
    i = D_001703A0->count;
    if (mode == 1) {
        s32 *list = D_001703A0->list;
        for (i = 0; i < D_001703A0->count; i++, list++) {
            if (((*list) == D_001703A0->actor->target) && (D_00161B18[*list].state == 2)) {
                break;
            }
        }
        if (i >= D_001703A0->count) {
            list = D_001703A0->list;
            for (i = 0; i < D_001703A0->count; i++, list++) {
                if (D_00161B18[*list].state == 2) {
                    break;
                }
            }
        }
    }
    if (i < D_001703A0->count) {
        D_001703A0->cursor = i;
    } else {
        s32 *list = D_001703A0->list;
        for (i = 0; i < D_001703A0->count; i++, list++) {
            if ((*list) == D_001703A0->actor->target) {
                break;
            }
        }
        if (i < D_001703A0->count) {
            D_001703A0->cursor = i;
        } else {
            f32 best = 99999.9f;
            list = D_001703A0->list;
            for (i = 0; i < D_001703A0->count; i++, list++) {
                f32 z = D_00161B18[*list].position.z - D_001703A0->actor->position.z;
                f32 distance = D_00100A4C(((new_var[*list].position.x - D_001703A0->actor->position.x) * (new_var[*list].position.x - D_001703A0->actor->position.x)) + (z * z));
                if (distance < best) {
                    best = distance;
                    D_001703A0->cursor = i;
                }
            }
        }
    }
    D_001703A0->actor->target = D_001703A0->list[D_001703A0->cursor];
}
