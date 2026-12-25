#include "common.h"

typedef struct {
    s32 unk0;
    u16 *code;
} Model0010DB98;

typedef struct Node0010DB98 {
    s32 flags;
    Model0010DB98 *model;
    u8 pad8[0x24];
    struct Node0010DB98 *child;
    struct Node0010DB98 *next;
} Node0010DB98;

void func_0010DB98(Node0010DB98 *node, s32 delta) {
    u16 *p;
    s32 op;
    u16 word;

  next:
    if (!(node->flags & 8)) {
        p = node->model->code;
        if (p != 0) {
            do {
                word = *p;
                op = word & 0xFF;
                if (op < 8) {
                    p += 1;
                } else if (op < 16) {
                    if (op == 8) {
                        p[1] += delta;
                    }
                    p += 2;
                } else if (op == 0xFF) {
                    break;
                } else {
                    if (op >= 0x40) {
                        *p = word | 0x8000;
                    }
                    p += 1;
                    p += *(s16 *)p + 1;
                }
            } while (p != 0);
        }
    }
    if (node->child != 0) {
        func_0010DB98(node->child, delta);
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
