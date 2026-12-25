/* not yet matching: push a model node on the list. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 model;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Node;

typedef struct {
    s32 count;
    Node nodes[1];
} NodeList;

typedef struct {
    u8 pad0[0x18];
    NodeList *nodes;
} Context;

extern Context *D_0023A878;

Node *func_00209EE0(s32 model, s32 arg1) {
    NodeList *list = D_0023A878->nodes;
    Node *node = &list->nodes[list->count++];

//P
    node->unkC = 0;
    node->model = model;
    node->unk8 = arg1;
    node->unk14 = 0;
    node->unk10 = 0;
//E
    return node;
}
