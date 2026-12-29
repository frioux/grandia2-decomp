/* score 1080 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct S209740Src {
    s32 flags;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    struct S209740Src *child;
    struct S209740Src *next;
} S209740Src;
typedef struct S209740 {
    u16 type;
    u16 unk2;
    u32 flags;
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
    struct S209740 *child;
    struct S209740 *next;
    u16 unk38;
    u16 unk3A;
    s32 unk3C;
    s32 unk40;
} S209740;
extern S209740 *MdlPoolAllocPart(void);

S209740 *func_00209740(S209740Src *src) {
    S209740 *head;
    S209740 *node;
    s32 kind;
    head = MdlPoolAllocPart();
    node = head;
    for (;;) {
        kind = 1;
        do {
        }
        while (0);
        node->unkC = src->unk8;
        node->flags = src->flags;
        node->unk10 = src->unkC;
        node->unk18 = src->unk14;
        node->unk14 = src->unk10;
        node->unk1C = src->unk18;
        if ((node->unk18 & 0xFFFF) > 15) {
            kind = 0;
        }
        node->unk20 = src->unk1C;
        node->unk24 = src->unk20;
        if ((node->unk1C & 0xFFFF) > 15) {
        } else {
            kind++;
        }
        node->unk28 = src->unk24;
        if ((node->unk20 & 0xFFFF) > 15) {
        } else {
            kind++;
        }
        node->type = 1;
        node->unk8 = src->unk4;
        node->unk2 = 0;
        node->unk2C = src->unk28;
        node->unk3C = 0;
        node->unk40 = 0;
        node->child = 0;
        node->next = 0;
        node->unk38 = 0;
        node->unk3A = 0;
        if (kind == 3) {
            node->flags |= 4;
        }
        kind = 0;
        {
            f32 x = node->unk24;
            f32 y = node->unk28;
            f32 z = node->unk2C;
            if (__builtin_fabsf(x - 1.0f) < 0.01f) {
                x = 1.0f;
                kind = 1;
            }
            if (__builtin_fabsf(y - 1.0f) < 0.01f) {
                y = 1.0f;
                kind++;
            }
            if (__builtin_fabsf(z - 1.0f) < 0.01f) {
                kind++;
            }
            if (kind == 3) {
                node->flags |= 4;
            } else {
                node->flags &= ~4;
            }
            if (x == y) {
                node->unk38 &= 0xFFFE;
            } else {
                node->unk38 |= 1;
            }
        }
        if (src->child != 0) {
            node->child = func_00209740(src->child);
        }
        if (src->next == 0) {
            break;
        }
        src = src->next;
        node->next = MdlPoolAllocPart();
        node = node->next;
    }
    return head;
}
