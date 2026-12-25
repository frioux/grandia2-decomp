#include "common.h"

void func_0020B708(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void func_0020B730(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) & (~arg1));
}

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x30];
} SlotData;

typedef struct {
    s32 used;
    SlotData data;
} Slot;

typedef struct {
    s32 count;
    Slot slots[1];
} SlotList;

extern SlotList *D_0023A8EC;

void *func_0020B758(void) {
    s32 i;

    for (i = 0; i < D_0023A8EC->count; i++) {
        if (D_0023A8EC->slots[i].used == 0) {
            D_0023A8EC->slots[i].used = 1;
            return &D_0023A8EC->slots[i].data;
        }
    }
    return 0;
}

s32 func_0020B7A8(s32 id) {
    SlotList *list = D_0023A8EC;
    s32 i;
    s32 count;

    count = list->count;
    for (i = 0; i < count; i++) {
        if (list->slots[i].data.id == id) {
            list->slots[i].used = 0;
            return 1;
        }
    }
    return 0;
}
