/* Hiding and showing parts of a unit's model. */
#include "common.h"
#include "btl_unit.h"

/* nodes of a unit's model that are shown against their own hidden flag */
typedef struct {
    s32 kind[16];           /* the node's number; 0 free */
    NJS_OBJECT *node[16];
} HiddenNodes;

/* a walk through a tree up to one of its nodes, by number */
typedef struct {
    s32 index;
    s32 last;
    NJS_OBJECT *found;
    s32 shown;              /* 0 or 1; else: the other way */
    s32 unit;
} NodeWalk;

extern s32 btlPartDispCount[BATTLE_UNITS];
extern HiddenNodes btlPartDispTable[BATTLE_UNITS];

void ModelTreeApplyAll(NodeWalk *walk, NJS_OBJECT *node);
void ModelTreeApplyAtNode(NodeWalk *walk, NJS_OBJECT *node);
void UnitHiddenNodeSet(NodeWalk *walk, NJS_OBJECT *node);

void UnitHiddenNodesInit(void) {
    s32 *count = btlPartDispCount;
    s32 *kind;
    s32 i;
    s32 j;

    for (i = 0; i < BATTLE_UNITS; i++) {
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
    NJS_OBJECT **node;
    s32 i;

    if (btlPartDispCount[unit] > 0) {
        kind = btlPartDispTable[unit].kind;
        node = btlPartDispTable[unit].node;
        for (i = 0; i < 16; i++, kind++, node++) {
            if (*kind != 0) {
                (*node)->evalflags ^= 8;
            }
        }
    }
}

/* Finds a node of a tree by its number; one without a model is no use. */
void ModelTreeFindNode(NodeWalk *walk, NJS_OBJECT *node) {
    if (walk->index == walk->last) {
        if (node->model != NULL) {
            walk->found = node;
        }
    }
    if (++walk->index <= walk->last) {
        if (node->child != NULL) {
            ModelTreeFindNode(walk, node->child);
        }
        if (walk->index <= walk->last && node->sibling != NULL) {
            ModelTreeFindNode(walk, node->sibling);
        }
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

/* Shows or hides a node, by its number, and all below it. */
void BtlUnitPartDispSet(Actor *unit, s32 number, s32 shown) {
    NodeWalk walk;

    if (number > 0) {
        walk.last = number;
        walk.shown = shown;
        walk.unit = unit->index;
        walk.index = 0;
        ModelTreeApplyAtNode(&walk, unit->model);
    }
}

void ModelTreeApplyAtNode(NodeWalk *walk, NJS_OBJECT *node) {
    if (walk->index == walk->last) {
        UnitHiddenNodeSet(walk, node);
        if (node->child != NULL) {
            ModelTreeApplyAll(walk, node->child);
        }
    }
    if (++walk->index <= walk->last) {
        if (node->child != NULL) {
            ModelTreeApplyAtNode(walk, node->child);
        }
        if (walk->index <= walk->last && node->sibling != NULL) {
            ModelTreeApplyAtNode(walk, node->sibling);
        }
    }
}

/* Notes a node of a unit's model that is to be drawn against its own flag, or
 * takes it off the list, and steps the walk's index. */
void UnitHiddenNodeSet(NodeWalk *walk, NJS_OBJECT *node) {
    s32 *index;
    s32 i;
    s32 found;
    s32 unit;

    if (node->model != NULL) {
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
                if (!(node->evalflags & 8)) {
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
            if (!(node->evalflags & 8)) {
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

void ModelTreeApplyAll(NodeWalk *walk, NJS_OBJECT *node) {
    UnitHiddenNodeSet(walk, node);
    if (node->child != NULL) {
        ModelTreeApplyAll(walk, node->child);
    }
    if (node->sibling != NULL) {
        ModelTreeApplyAll(walk, node->sibling);
    }
}
