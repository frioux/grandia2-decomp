/* score 450 - same size, register allocation and instruction order differ */
/* near: store order in the copy. */
#include "common.h"

typedef struct Node {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    struct Node *child;
    struct Node *sibling;
    u16 unk38;
} Node;

extern Node *func_00209408(void);

static inline void CopyNode(Node *node, Node *source) {
        node->unkC = source->unkC;
        node->unk4 = source->unk4;
        node->unk10 = source->unk10;
        node->unk18 = source->unk18;
        node->unk14 = source->unk14;
        node->unk1C = source->unk1C;
        node->unk24 = source->unk24;
        node->sibling = NULL;
        node->unk28 = source->unk28;
        node->unk38 = source->unk38;
        node->unk2C = source->unk2C;
        node->unk20 = source->unk20;
        node->child = NULL;
        node->unk8 = source->unk8;
}

/* a copy of a node tree */
Node *func_00209BC0(Node *source) {
    Node *first = func_00209408();
    Node *node = first;

    while (CopyNode(node, source), source->child != NULL && (node->child = func_00209BC0(source->child), 0), source->sibling != NULL) {
        source = source->sibling;
        node->sibling = func_00209408();
        node = node->sibling;
    }
    return first;
}
