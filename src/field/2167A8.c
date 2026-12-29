#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
} S2167A8_arg0;

void ChrObjSetFlagsDraw(S2167A8_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk32 = (u16) ((arg0->unk32) | arg1);
        return;
    }
    arg0->unk32 = (u16) ((arg0->unk32) & (~arg1));
}

typedef struct {
    u8 pad0[0x38];
    u16 unk38;
} S2167D0_arg0;

void ChrObjSetFlags2Draw(S2167D0_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk38 = (u16) ((arg0->unk38) | arg1);
        return;
    }
    arg0->unk38 = (u16) ((arg0->unk38) & (~arg1));
}

typedef struct S2167F8 {
    s32 unk0;
    s32 flags;
    u8 pad8[0x28];
    struct S2167F8 *child;
    struct S2167F8 *next;
} S2167F8;

void ChrModelDisableNodeMotion(S2167F8 *node) {
    do {
        node->flags |= 0xC0;
        if (node->child != 0) {
            ChrModelDisableNodeMotion(node->child);
        }
        node = node->next;
    } while (node != 0);
}
