#include "common.h"

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} Item001C9D00;

typedef struct {
    u8 pad0[0x44];
    u32 item; /* offset from the start of the block, -1 for none */
    u8 pad48[8];
} Member001C9D00;

typedef struct {
    struct {
        s8 unk0;
        s8 value;
        s8 unk2[2];
    } slots[6];
} Row001C9D00;

extern Member001C9D00 *mapModelTable;
extern Row001C9D00 *D_0023A378;

s32 func_001C9D00(s32 member) {
    Row001C9D00 *rows = D_0023A378;
    u32 item;
    s32 total;
    s32 i;

    {
        Member001C9D00 *entry;
        u8 *data;
        Item001C9D00 *it;

        entry = &mapModelTable[member];
        data = (u8 *)mapModelTable;
        item = entry->item;
        if (item == 0xFFFFFFFF) {
            return -1;
        }
        total = 0;
        it = (Item001C9D00 *)(data - (-item));
        rows += it->kind;
    }
    for (i = 0; i < 6; i++) {
        total += rows->slots[i].value;
    }
    return total;
}
