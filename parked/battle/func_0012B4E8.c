/* Parked: score 520. */
#include "common.h"
#include "slots.h"
#pragma nosched

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk12B4E8Ref;

typedef struct Unk12B4E8 {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    Unk12B4E8Ref *ref;
    struct Unk12B4E8 *next;
} Unk12B4E8;

extern s32 D_0016D8E8;
extern s32 func_00122A10(u8 *, s32);

void func_0012B4E8(Unk12B4E8 *node, u8 *data) {
    for (;;) {
        if (func_00122A10(data, D_0016D8E8) == 0) {
            ((void (*)(s32)) *(s32 *)njCnkEasyDrawModelSlot)(node->unk4);
        } else {
            ((void (*)(s32)) *(s32 *)njCnkEasyMultiDrawModelSlot)(node->ref->unk4);
        }
        if (node->next == NULL) {
            break;
        }
        node = node->next;
        data += 0x10;
    }
}
