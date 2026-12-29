#include "common.h"

typedef struct {
    s32 flags;
    void *hit;
} Node;

typedef struct {
    s32 index;
    s32 last;
    Node *found;
    s32 shown;
    s32 unit;
} NodeWalk;

typedef struct {
    s32 index[16];
    Node *node[16];
} HiddenNodes;

extern s32 btlPartDispCount[];
extern HiddenNodes btlPartDispTable[];


/* Notes a node of a unit's model that is to be drawn against its own flag, or
 * takes it off the list, and steps the walk's index. */
void UnitHiddenNodeSet(NodeWalk *walk, Node *node) {
    s32 *index;
    s32 i;
    s32 found;
    s32 unit;

    if (node->hit != NULL) {
        unit = walk->unit;
        index = btlPartDispTable[unit].index;
        if (btlPartDispCount[unit] > 0) {
            i = 0;
            if (*index == walk->index) {
                goto listed;
            }
            do {
                i++;
                found = i < 16;
                if (!found) {
                    break;
                }
                index++;
            } while (*index != walk->index);
        } else {
            found = 0;
            if (0) { /* matching quirk: where the disc has the block */
listed:
                found = 1;
            }
        }
        if (!found) {
            index = btlPartDispTable[walk->unit].index;
            i = 0;
            if (*index != 0) {
                do {
                    i++;
                    found = i < 16;
                    if (!found) {
                        break;
                    }
                    index++;
                } while (*index != 0);
            } else {
                found = 1;
            }
            if (found) {
                btlPartDispTable[walk->unit].node[i] = node;
                if (!(node->flags & 8)) {
                    if (walk->shown != 1) {
                        *index = walk->index;
                        btlPartDispCount[walk->unit]++;
                    }
                } else {
                    if (walk->shown != 0) {
                        *index = walk->index;
                        btlPartDispCount[walk->unit]++;
                    }
                }
            }
        } else {
            if (!(node->flags & 8)) {
                if (walk->shown != 0) {
                    *index = 0;
                    btlPartDispCount[walk->unit]--;
                }
            } else {
                if (walk->shown != 1) {
                    *index = 0;
                    btlPartDispCount[walk->unit]--;
                }
            }
        }
    }
    walk->index++;
}
