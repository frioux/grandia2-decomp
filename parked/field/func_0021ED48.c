/* score 280 - same size, register allocation and instruction order differ */
#include "common.h"

typedef struct S21ED48 {
    u16 flags;
    u8 pad2[2];
    s32 state;
    struct S21ED48 *link;
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
    struct S21ED48 *child;
    struct S21ED48 *next;
} S21ED48;
extern s32 D_0023AF58;
extern s32 D_0023AF54;
extern s8 D_0023AF4C;
extern void func_00214658(u8 *);
extern void func_00214698(u8 *);
extern void func_002146B8(u8 *);
extern s32 func_002177A0(S21ED48 *, s32, s32);

s32 func_0021ED48(S21ED48 *node, S21ED48 *target, void *arg) {
    s32 state;
    do {
    }
    while (0);
retry:
    do {
        do {
        }
        while (0);
        if (node->flags & 0x1000) {
            do {
            }
            while (0);
            node = node->link;
            goto retry;
        }
        (*((void (**)(void)) 0x10087C))();
        state = node->state;
        if (state & 0x40) {
            if (!(state & 1)) {
                func_00214658(node->unkC);
            }
            if (!(state & 2)) {
                func_00214698(node->unk18);
            }
            if (!(state & 4)) {
                func_002146B8(node->unk24);
            }
        } else {
            func_002177A0(node, D_0023AF58, D_0023AF54);
            (*((void (**)(void)) 0x100974))();
            D_0023AF54 += D_0023AF4C * 8;
        }
        if (node == target) {
            (*((void (**)(void *)) 0x1006C0))(arg);
            (*((void (**)(void)) 0x10080C))();
            return 1;
        }
        if ((node->child != 0) && (func_0021ED48(node->child, target, arg) == 1)) {
            (*((void (**)(void)) 0x10080C))();
            return 1;
        }
        (*((void (**)(void)) 0x10080C))();
        do {
        }
        while (0);
        node = node->next;
    } while (node != 0);
    return 0;
}
