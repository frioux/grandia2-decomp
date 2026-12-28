#include "common.h"
#pragma oldas

typedef struct S21EC18 {
    u16 flags;
    u8 pad2[2];
    s32 state;
    struct S21EC18 *link;
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
    struct S21EC18 *child;
    struct S21EC18 *next;
} S21EC18;
extern void func_00214658(u8 *);
extern void func_00214698(u8 *);
extern void func_002146B8(u8 *);

s32 func_0021EC18(S21EC18 *node, S21EC18 *target, void *arg) {
    s32 state;
    void (*pop)(void);
    retry:
    do {
        state = node->state;
        if (node->flags & 0x1000) {
            node = node->link;
            goto retry;
        }

        (*((void (**)(void)) 0x10087C))();
        if (!(state & 1)) {
            func_00214658(node->unkC);
        }
        if (!(state & 2)) {
            func_00214698(node->unk18);
        }
        if (!(state & 4)) {
            func_002146B8(node->unk24);
        }
        if (node == target) {
            ((void (*)(void *)) *(s32 *) 0x1006C0)(arg);
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        if (node->child != 0 && func_0021EC18(node->child, target, arg) == 1) {
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        (*((void (**)(void)) 0x10080C))();
        node = node->next;
    } while (node != 0);
    return 0;
}
