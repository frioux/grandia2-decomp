#include "common.h"

typedef struct N {
    struct N *next;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} N;
extern N **gsMemList;

void gsMemFree(s32 key) {
    N *n = *gsMemList;

    while (n->unk8 != key) {
        if (n->next == 0) {
            return;
        }
        n = n->next;
    }
    if (!(n->unkC & 0x20000000)) {
        n->unk10 = 2;
        n->unkC |= 0x40000000;
    }
}
