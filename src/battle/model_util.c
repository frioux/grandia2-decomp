/* Ninja model trees: vector length, unit speeds, bounds, swapping nodes, hiding one. */
#include "common.h"

typedef struct  {
    s32 id;
    s32 other;
    u8 pad8[4];
    f32 speed;
    u8 pad10[0x38];
    s32 state;
    u8 pad4C[0x208];
} Unit0010D370;

typedef struct {
    s32 unk0;
    s32 **data;
} Model0010D470;

typedef struct {
    u32 *flags;
} Unk10D5D8;

typedef struct {
    Unk10D5D8 *unk0;
    s32 unk4;
    s32 unk8;
} Arg10D640;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Angle3;

typedef struct Node0010D640 Node0010D640;

struct Node0010D640 {
    u8 pad0[8];
    Vec3f position;
    Angle3 angle;
    u8 pad20[0xC];
    Node0010D640 *child;
    Node0010D640 *sibling;
};

typedef struct  {
    Node0010D640 **held;
    s32 index;
    s32 target;
} Walk0010D640;

typedef struct {
    s32 unk0;
    s32 unk4;
} Arg10D790;

typedef struct Node0010D7D8 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0010D7D8 *child;
    struct Node0010D7D8 *next;
} Node0010D7D8;

typedef struct {
    s32 index;
    s32 last;
} Range0010D7D8;

extern f32 MtxDot4(f32 *, f32 *);
extern f32 InvSqrt(f32);
extern Unit0010D370 btlUnits[];
extern u32 btlUnitMask;
extern void ModelTreeToggleHidden(Node0010D7D8 *);

void SwapTreeNode(Walk0010D640 *walk, Node0010D640 **slot);
void ModelTreeToggleNth(Range0010D7D8 *range, Node0010D7D8 *node);

/* Makes a vector one long. */
void UtilVecNormalize(f32 *v) {
    f32 scale = InvSqrt(MtxDot4(v, v));

    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}

void BtlUnitsSetSpeed(Unit0010D370 *unit, s32 mode, f32 speed) {
    s32 i;
    Unit0010D370 *other;
    u32 bit;
    if (mode == 7) {
        Unit0010D370 *p;
        for (p = btlUnits, i = 11; i >= 0; i--, p++) {
            if (p->state > 0) {
                p->speed = speed;
            }
        }
    } else
        if (unit != 0) {
        for (other = btlUnits, bit = 1; bit < 0x1000; other++, bit <<= 1) {
            if (btlUnitMask & bit) {
                if (!(mode & 2)) {
                    continue;
                }
            } else
                if ((!(mode & 4)) || (other->id == unit->id)) {
                continue;
            }
  do { if (other->state > 0) { other->speed = speed; if (other->other != 0) { btlUnits[other->other].speed = speed; } } } while (0);
        }
        if (mode & 1) {
            unit->speed = speed;
            if (unit->other != 0) {
                btlUnits[unit->other].speed = speed;
            }
        }
    }
}

void ModelCalcBounds(Model0010D470 *model, f32 *min, f32 *max) {
    s32 *cmd;
    s32 count;
    f32 *v;
    min[0] = (min[1] = (min[2] = 99999.0f));
    max[0] = (max[1] = (max[2] = -99999.0f));
    cmd = *model->data;
    if (cmd != NULL) {
        for (;;) {
            if ((*cmd & 0xFFFF) == 0xFF) {
                break;
            }
            switch (*cmd & 0xFFFF) {
                case 0x29:
                case 0x2A:
                    count = *((s16 *) (((u8 *) cmd) + 6));
                    v = (f32 *) (cmd + 2);
                    while (count > 0) {
                    if ((*v) < min[0]) {
                        min[0] = *v;
                    }
                    if (max[0] < (*v)) {
                        max[0] = *v;
                    }
                    v++;
                    if ((*v) < min[1]) {
                        min[1] = *v;
                    }
                    if (max[1] < (*v)) {
                        max[1] = *v;
                    }
                    v++;
                    if ((*v) < min[2]) {
                        min[2] = *v;
                    }
                    if (max[2] < (*v)) {
                        max[2] = *v;
                    }
                    v += 4;
                    if ((*cmd & 0xFFFF) == 0x2A) {
                        v++;
                    }
                    count--;
                }
                    break;
            }
            cmd += (*cmd >> 16) + 1;
        }
    }
}

void ModelSwapNode(Unk10D5D8 *a, Unk10D5D8 *b, s32 c) {
    Arg10D640 arg;

    arg.unk0 = b;
    arg.unk8 = c;
    arg.unk4 = 0;
    SwapTreeNode(&arg, a);
    *a->flags |= 0x40000000;
    *b->flags |= 0x40000000;
}

/* Walks a model tree counting nodes, and at the target one puts the held node in
 * its place, keeping the pose and siblings where they were. */
void SwapTreeNode(Walk0010D640 *walk, Node0010D640 **slot) {
    if (walk->index == walk->target) {
        Node0010D640 *old = *slot;
        Node0010D640 *node;
        Vec3f position;
        Angle3 angle;
        Node0010D640 *next;

        *slot = *walk->held;
        *walk->held = old;
        node = *slot;
        position.x = node->position.x;
        position.y = node->position.y;
        position.z = node->position.z;
        angle.x = node->angle.x;
        angle.y = node->angle.y;
        angle.z = node->angle.z;
        node->position.x = old->position.x;
        node->position.y = old->position.y;
        node->position.z = old->position.z;
        old->position.x = position.x;
        old->position.y = position.y;
        old->position.z = position.z;
        node->angle.x = old->angle.x;
        node->angle.y = old->angle.y;
        node->angle.z = old->angle.z;
        old->angle.x = angle.x;
        old->angle.y = angle.y;
        old->angle.z = angle.z;
        next = node->sibling;
        node->sibling = old->sibling;
        old->sibling = next;
    }
    if (++walk->index <= walk->target) {
        if ((*slot)->child != NULL) {
            SwapTreeNode(walk, &(*slot)->child);
        }
        if (walk->index <= walk->target && (*slot)->sibling != NULL) {
            SwapTreeNode(walk, &(*slot)->sibling);
        }
    }
}

/* Hands one value to ModelTreeToggleNth for a flag word, then marks the word. */
void ModelToggleNodeHidden(u32 *flags, s32 arg1) {
    Arg10D790 arg;

    arg.unk0 = 0;
    arg.unk4 = arg1;
    ModelTreeToggleNth(&arg, flags);
    *flags |= 0x20000000;
}

void ModelTreeToggleNth(Range0010D7D8 *range, Node0010D7D8 *node) {
  next:
    if (range->index == range->last) {
        if (node->unk4 != 0) {
            node->flags ^= 8;
        }
        if (node->child != 0) {
            ModelTreeToggleHidden(node->child);
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        ModelTreeToggleNth(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
