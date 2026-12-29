#include "common.h"

typedef struct Node1CBC70 {
    u8 pad0[0x24];
    struct Node1CBC70 *next;
} Node1CBC70;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    f32 unk18;
    s32 unk1C;
    u8 pad20[8];
    s32 unk28;
    Node1CBC70 *list;
} Obj1CBC70;

extern s32 PartyGetCount(void);
extern Obj1CBC70 *PartyMemberGet(s32 index);
extern void FldMoveCmdFree(Node1CBC70 *node);

static inline void Release(Node1CBC70 *node) {
    while (node != 0) {
        Node1CBC70 *next = node->next;

        FldMoveCmdFree(node);
        node = next;
    }
}

void PartyStopMoves(void) {
    s32 n = PartyGetCount();
    s32 i;

    for (i = 0; i < n; i++) {
        Obj1CBC70 *o = PartyMemberGet(i);
        Node1CBC70 *node;

        if (o == 0) {
            break;
        }
        node = o->list;
        o->unk14 = 0;
        o->unk18 = -20.0f;
        o->unk1C = 0;
        o->unk28 = 0;
        if (node != 0) {
            o->list = 0;
            Release(node);
        }
    }
}
