/* score 545 */
/* 955: the order list node allocator; register allocation and the end of the loop differ. */
#include "common.h"

typedef struct Node {
    u8 pad0[0x18];
    u32 flags;
    u8 pad1C[8];
    s32 unk24;
    u8 pad28[4];
    struct Node *next;
    u8 pad30[4];
} Node;
extern Node D_00B72408[];
extern s32 D_00B891A8;
extern Node *D_00B891AC;
extern s32 D_00B891B0;
extern char D_003FDDC8[];
extern char D_003FDE08[];
extern void scePrintf(const char *, ...);

Node *entry_strip_header(Node *tail) {
    Node *node = D_00B72408;
    Node *end = D_00B72408 + 0x708;
    Node *spare;
    spare = D_00B891AC;
    D_00B891AC = 0;
    if (tail != 0) {
        while (tail->next != 0) {
            tail = tail->next;
        }
    }
    if (D_00B891A8 >= 0x708) {
        scePrintf(D_003FDDC8, D_00B891B0);
        D_00B891B0++;
        return node;
    }
    D_00B891A8++;
    if (spare != 0) {
        spare->flags = 1;
        spare->unk24 = -1;
        spare->next = 0;
        if (tail != 0) {
            tail->next = spare;
        }
        return spare;
    }
    for (; node < end; node++) {
        if (!(node->flags & 1)) {
            do {
                if (spare != 0) {
                    D_00B891AC = node;
                    return spare;
                }
            }
            while (0);
            node->flags = 1;
            node->next = 0;
            do {
                node->unk24 = -1;
            }
            while (0);
            if (tail != 0) {
                tail->next = node;
            }
            spare = node;
        }
    }
    if (spare != 0) {
        return spare;
    }
    scePrintf(D_003FDE08, D_00B891A8);
    return tail;
}
