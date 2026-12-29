/* score 265 - near miss, registers or instruction order differ */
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
extern Node *MdlPoolAllocPart(void);

Node *ChrModelCloneParts(Node *source) {
    Node *first = MdlPoolAllocPart();
    Node *node = first;
    unsigned short new_var;
    for (;;) {
        node->unkC = source->unkC;
        node->unk4 = source->unk4;
        node->unk10 = source->unk10;
        node->unk18 = source->unk18;
        node->unk14 = source->unk14;
        node->unk1C = source->unk1C;
        node->child = 0;
        new_var = source->unk8;
        node->sibling = 0;
        node->unk28 = source->unk28;
        node->unk20 = source->unk20;
        node->unk2C = source->unk2C;
        node->unk24 = source->unk24;
        node->unk38 = source->unk38;
        node->unk8 = new_var;
        if (source->child != 0) {
            node->child = ChrModelCloneParts(source->child);
        }
        if (source->sibling == 0) {
            break;
        }
        source = source->sibling;
        node->sibling = MdlPoolAllocPart();
        node = node->sibling;
    }
    return first;
}
