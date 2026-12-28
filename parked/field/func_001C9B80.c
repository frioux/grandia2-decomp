/* Score 1400: 8 instructions longer than the disc. */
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
    struct {
        s8 unk0;
        s8 value;
        s8 unk2[2];
    } slots[18];
} Row001C9B80;

extern Member001C9B80 *D_0023A368;
extern Row001C9B80 *D_0023A374;

s32 func_001C9B80(s32 member) {
    Row001C9B80 *rows = D_0023A374;
    u32 item;
    s32 total;
    s32 i;

//{
    item = D_0023A368[member].item;
    if (item == 0xFFFFFFFF) {
        return -1;
    }
    rows += ((Item001C9B80 *)((u8 *)D_0023A368 + item))->kind;
//|
    member = D_0023A368[member].item;
    if (member == 0xFFFFFFFF) {
        return -1;
    }
    rows += ((Item001C9B80 *)((u8 *)D_0023A368 + member))->kind;
//|
    {
        u8 *base = (u8 *)D_0023A368;
        item = ((Member001C9B80 *)base)[member].item;
        if (item == 0xFFFFFFFF) {
            return -1;
        }
        rows += ((Item001C9B80 *)(base + item))->kind;
    }
//}
    total = 0;
    for (i = 0; i < 18; i++) {
        total += rows->slots[i].value;
    }
    return total;
}
