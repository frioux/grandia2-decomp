/* score 260 - near miss, registers or instruction order differ */
#pragma oldas
#include "common.h"
#include "slots.h"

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

inline s32 inline_fn(S21EC18 *arg0, S21EC18 *arg1, void *arg2) {
    return func_0021EC18(arg0->child, arg1, arg2);
}

s32 func_0021EC18(S21EC18 *node, S21EC18 *target, void *arg) {
    void (*new_var)(void);
    s32 state;
    retry:
    do {
        state = node->state;
        if (node->flags & 0x1000) {
  do { node = node->link; } while (0);
            goto retry;
        }
        (*((void (**)(void)) njPushMatrixExSlot))();
        if (!(state & 1)) {
            func_00214658(node->unkC);
        }
        if (!(state & 2)) {
            func_00214698(node->unk18);
  do { } while (0);
        }
        if (!(state & 4)) {
            func_002146B8(node->unk24);
        }
        if (node == target) {
            (*((void (**)(void *)) njGetMatrixSlot))(arg);
            njPopMatrixEx();
            return 1;
        }
        if ((node->child != 0) && (inline_fn(node, target, arg) == 1)) {
            new_var = *((void (**)(void)) njPopMatrixExSlot);
            new_var();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    }
    while (0, node != 0);
    return 0;
}
