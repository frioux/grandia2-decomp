/* score 2558 - near miss, registers or instruction order differ */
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

inline void CopyNode(Node *node, Node *source);

Node *func_00209BC0(Node *source) {
    Node *first = func_00209408();
    volatile int new_var;
    Node *new_var2;
    Node *node = first;
  do { while (CopyNode(node, source), (source->child != ((void *) new_var)) && ((node->child = func_00209BC0(source->child), new_var)), source->sibling != ((void *) new_var)) { source = source->sibling; (new_var2 = node)->sibling = func_00209408(); node = node->sibling; } } while (new_var = 0);
    return first;
}
