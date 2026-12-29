/* Hiding and showing parts of a unit's model. */
#include "common.h"

typedef struct {
    s32 flags;
    void *hit;
} Node;

/* nodes of a unit's model that are shown against their own hidden flag */
typedef struct {
    s32 kind[16];
    Node *node[16];
} HiddenNodes;

typedef struct Node0011B988 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0011B988 *child;
    struct Node0011B988 *next;
} Node0011B988;

typedef struct {
    s32 index;
    s32 last;
    Node0011B988 *found;
} Range0011B988;

typedef struct {
    s32 unk0;
    s32 count;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Args0011BAC0;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
    void *root;
} Unit0011BA80;

typedef struct Node0011BAC0 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0011BAC0 *child;
    struct Node0011BAC0 *next;
} Node0011BAC0;

typedef struct {
    s32 index;
    s32 last;
    Node0011BAC0 *found;
} Range0011BAC0;

typedef struct {
    s32 index;
    s32 last;
    Node *found;
    s32 shown;
    s32 unit;
} NodeWalk;

extern s32 btlPartDispCount[];
extern HiddenNodes btlPartDispTable[];
extern void ModelTreeApplyAll(Range0011BAC0 *, Node0011BAC0 *);

void ModelTreeApplyAtNode(Range0011BAC0 *range, Node0011BAC0 *node);
void UnitHiddenNodeSet(NodeWalk *walk, Node *node);

void UnitHiddenNodesInit(void) {
    s32 *count = btlPartDispCount;
    s32 *kind;
    s32 i;
    s32 j;

    for (i = 0; i < 12; i++) {
        *count++ = 0;
        kind = btlPartDispTable[i].kind;
        for (j = 0; j < 16; j++) {
            *kind++ = 0;
        }
    }
}

/* Flips the hidden flag of a unit's listed nodes. */
void BtlUnitPartDispToggle(s32 unit) {
    s32 *kind;
    Node **node;
    s32 i;

    if (btlPartDispCount[unit] > 0) {
        kind = btlPartDispTable[unit].kind;
        node = btlPartDispTable[unit].node;
        for (i = 0; i < 16; i++, kind++, node++) {
            if (*kind != 0) {
                (*node)->flags ^= 8;
            }
        }
    }
}

void ModelTreeFindNode(Range0011B988 *range, Node0011B988 *node) {
  next:
    if (range->index == range->last) {
        if (node->unk4 != 0) {
            range->found = node;
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        ModelTreeFindNode(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}

/* Empties a unit's list of them. */
void BtlUnitPartDispClear(s32 unit) {
    s32 *kind;
    s32 i;

    if (btlPartDispCount[unit] > 0) {
        btlPartDispCount[unit] = 0;
        kind = btlPartDispTable[unit].kind;
        for (i = 15; i >= 0; i--) {
            *kind++ = 0;
        }
    }
}

void BtlUnitPartDispSet(Unit0011BA80 *unit, s32 count, s32 value) {
    Args0011BAC0 args;

    if (count > 0) {
        args.count = count;
        args.unkC = value;
        args.unk10 = unit->unk0;
        args.unk0 = 0;
        ModelTreeApplyAtNode(&args, unit->root);
    }
}

void ModelTreeApplyAtNode(Range0011BAC0 *range, Node0011BAC0 *node) {
  next:
    if (range->index == range->last) {
        UnitHiddenNodeSet(range, node);
        if (node->child != 0) {
            ModelTreeApplyAll(range, node->child);
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        ModelTreeApplyAtNode(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}

/* Notes a node of a unit's model that is to be drawn against its own flag, or
 * takes it off the list, and steps the walk's index. */
void UnitHiddenNodeSet(NodeWalk *walk, Node *node) {
    s32 *index;
    s32 i;
    s32 found;
    s32 unit;

    if (node->hit != NULL) {
        unit = walk->unit;
        index = btlPartDispTable[unit].kind;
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
            index = btlPartDispTable[walk->unit].kind;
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
