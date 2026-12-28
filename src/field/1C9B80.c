#include "common.h"

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} Item001C9B80;

typedef struct {
    u8 pad0[0x44];
    u32 item; /* offset from the start of the block, -1 for none */
    u8 pad48[8];
} Member001C9B80;

typedef struct {
    struct Slot001C9B80 {
        s8 unk0;
        s8 value;
        s8 unk2[2];
    } slots[18];
} Row001C9B80;

extern Member001C9B80 *mapModelTable;
extern Row001C9B80 *D_0023A374;

s32 func_001C9B80(s32 member) {
    Row001C9B80 *rows = D_0023A374;
    u32 item;
    s32 total;
    s32 i;

    {
        Member001C9B80 *entry;
        u8 *data;
        Item001C9B80 *it;

        entry = &mapModelTable[member];
        data = (u8 *)mapModelTable;
        item = entry->item;
        if (item == 0xFFFFFFFF) {
            return -1;
        }
        total = 0;
        it = (Item001C9B80 *)(data - (-item));
        rows += it->kind;
    }
    for (i = 0; i < 18; i++) {
        struct Slot001C9B80 *slot = &rows->slots[i];

        total += slot->value;
    }
    return total;
}
