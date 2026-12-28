/* Parked: score 2200. Marked-range list upkeep; the control flow is right, the two searches are shaped differently. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 value;
    u8 pad4[8];
    s32 mode;
    s32 list;
} Range11BB70;

typedef struct {
    s32 flags;
    s32 active;
} Node11BB70;

typedef struct {
    s32 values[16];
    Node11BB70 *nodes[16];
} List11BB70;

extern List11BB70 D_0016CC98[];
extern s32 D_0016D298[];

/* Keeps the list of the values that are inside a marked range, then steps to
 * the next value. */
void func_0011BB70(Range11BB70 *range, Node11BB70 *node) {
    s32 i;
    s32 found;

    if (node->active != 0) {
        s32 index = range->list;
        s32 *p = D_0016CC98[index].values;

        if (D_0016D298[index] > 0) {
            found = 0;
            for (i = 0; i < 16; i++, p++) {
                if (*p == range->value) {
                    found = 1;
                    break;
                }
            }
        } else {
            found = 0;
        }
        if (!found) {
            p = D_0016CC98[range->list].values;
            for (i = 0; i < 16; i++, p++) {
                if (*p == 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                D_0016CC98[range->list].nodes[i] = node;
                if (!(node->flags & 8) ? range->mode != 1 : range->mode != 0) {
                    *p = range->value;
                    D_0016D298[range->list]++;
                }
            }
        } else {
            if (!(node->flags & 8) ? range->mode != 0 : range->mode != 1) {
                *p = 0;
                D_0016D298[range->list]--;
            }
        }
    }
    range->value++;
}
