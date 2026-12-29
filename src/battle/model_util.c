/* Ninja model trees: vector length, unit speeds, bounds, swapping nodes, hiding one. */
#include "common.h"

#include "btl_unit.h"

/* a walk that puts a held node in the place of another */
typedef struct {
    NJS_OBJECT **held;
    s32 index;
    s32 target;
} NodeSwap;

typedef struct {
    s32 index;
    s32 last;
} NodeRange;

extern f32 MtxDot4(f32 *, f32 *);
extern f32 InvSqrt(f32);

void SwapTreeNode(NodeSwap *swap, NJS_OBJECT **slot);
void ModelTreeToggleNth(NodeRange *range, NJS_OBJECT *node);
void ModelTreeToggleHidden(NJS_OBJECT *node);

/* Makes a vector one long. */
void UtilVecNormalize(f32 *v) {
    f32 scale = InvSqrt(MtxDot4(v, v));

    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}

/* How solid the units are drawn. mode: 1 the unit itself, 2 its opponents,
 * 4 its side; 7 everybody. */
void BtlUnitsSetSpeed(Actor *unit, s32 mode, f32 fade) {
    s32 i;
    Actor *other;
    u32 bit;

    if (mode == 7) {
        Actor *each;

        for (each = btlUnits, i = 11; i >= 0; i--, each++) {
            if (each->life > 0) {
                each->fade = fade;
            }
        }
    } else if (unit != NULL) {
        for (other = btlUnits, bit = 1; bit < 1 << BATTLE_UNITS; other++, bit <<= 1) {
            if (btlUnitMask & bit) {
                if (!(mode & 2)) {
                    continue;
                }
            } else if (!(mode & 4) || other->index == unit->index) {
                continue;
            }
            do {
            if (other->life > 0) {
                other->fade = fade;
                if (other->owner != 0) {
                    btlUnits[other->owner].fade = fade;
                }
            }
            } while (0); /* matching quirk */
        }
        if (mode & 1) {
            unit->fade = fade;
            if (unit->owner != 0) {
                btlUnits[unit->owner].fade = fade;
            }
        }
    }
}

/* The box around a model's points. */
void ModelCalcBounds(NJS_OBJECT *object, f32 *min, f32 *max) {
    s32 *chunk;
    s32 count;
    f32 *v;

    min[0] = min[1] = min[2] = 99999.0f;
    max[0] = max[1] = max[2] = -99999.0f;
    chunk = ((NJS_CNK_MODEL *)object->model)->vlist;
    if (chunk != NULL) {
        for (;;) {
            if ((*chunk & 0xFFFF) == 0xFF) {
                break;
            }
            switch (*chunk & 0xFFFF) {
            case 0x29: /* points with normals */
            case 0x2A: /* and with colours */
                count = ((s16 *)chunk)[3];
                v = (f32 *)(chunk + 2);
                while (count > 0) {
                    if (*v < min[0]) {
                        min[0] = *v;
                    }
                    if (max[0] < *v) {
                        max[0] = *v;
                    }
                    v++;
                    if (*v < min[1]) {
                        min[1] = *v;
                    }
                    if (max[1] < *v) {
                        max[1] = *v;
                    }
                    v++;
                    if (*v < min[2]) {
                        min[2] = *v;
                    }
                    if (max[2] < *v) {
                        max[2] = *v;
                    }
                    v += 4;
                    if ((*chunk & 0xFFFF) == 0x2A) {
                        v++;
                    }
                    count--;
                }
                break;
            }
            chunk += (*chunk >> 16) + 1;
        }
    }
}

/* Puts a tree in the place of a node of another, by the node's number; the node
 * goes to `other`. */
void ModelSwapNode(NJS_OBJECT **root, NJS_OBJECT **other, s32 number) {
    NodeSwap swap;

    swap.held = other;
    swap.target = number;
    swap.index = 0;
    SwapTreeNode(&swap, root);
    (*root)->evalflags |= 0x40000000;
    (*other)->evalflags |= 0x40000000;
}

/* Walks a tree counting nodes, and at the target one puts the held node in its
 * place, keeping the pose and siblings where they were. */
void SwapTreeNode(NodeSwap *swap, NJS_OBJECT **slot) {
    if (swap->index == swap->target) {
        NJS_OBJECT *old = *slot;
        NJS_OBJECT *node;
        NJS_VECTOR pos;
        NJS_ANGLE3 ang;
        NJS_OBJECT *next;

        *slot = *swap->held;
        *swap->held = old;
        node = *slot;
        pos.x = node->pos.x;
        pos.y = node->pos.y;
        pos.z = node->pos.z;
        ang[0] = node->ang[0];
        ang[1] = node->ang[1];
        ang[2] = node->ang[2];
        node->pos.x = old->pos.x;
        node->pos.y = old->pos.y;
        node->pos.z = old->pos.z;
        old->pos.x = pos.x;
        old->pos.y = pos.y;
        old->pos.z = pos.z;
        node->ang[0] = old->ang[0];
        node->ang[1] = old->ang[1];
        node->ang[2] = old->ang[2];
        old->ang[0] = ang[0];
        old->ang[1] = ang[1];
        old->ang[2] = ang[2];
        next = node->sibling;
        node->sibling = old->sibling;
        old->sibling = next;
    }
    if (++swap->index <= swap->target) {
        if ((*slot)->child != NULL) {
            SwapTreeNode(swap, &(*slot)->child);
        }
        if (swap->index <= swap->target && (*slot)->sibling != NULL) {
            SwapTreeNode(swap, &(*slot)->sibling);
        }
    }
}

/* Turns the hidden flags of a node, by its number, and of all below it. */
void ModelToggleNodeHidden(NJS_OBJECT *root, s32 number) {
    NodeRange range;

    range.index = 0;
    range.last = number;
    ModelTreeToggleNth(&range, root);
    root->evalflags |= 0x20000000;
}

void ModelTreeToggleNth(NodeRange *range, NJS_OBJECT *node) {
    if (range->index == range->last) {
        if (node->model != NULL) {
            node->evalflags ^= 8;
        }
        if (node->child != NULL) {
            ModelTreeToggleHidden(node->child);
        }
    }
    if (++range->index <= range->last) {
        if (node->child != NULL) {
            ModelTreeToggleNth(range, node->child);
        }
        if (range->index <= range->last && node->sibling != NULL) {
            ModelTreeToggleNth(range, node->sibling);
        }
    }
}

void ModelTreeToggleHidden(NJS_OBJECT *node) {
    if (node->model != NULL) {
        node->evalflags ^= 8;
    }
    if (node->child != NULL) {
        ModelTreeToggleHidden(node->child);
    }
    if (node->sibling != NULL) {
        ModelTreeToggleHidden(node->sibling);
    }
}
