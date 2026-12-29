#include "common.h"

typedef struct {
    u8 *start;
    u32 top;
    u32 end;
} Arena;

typedef struct {
    u8 pad0[0x18];
    s32 *nodes;
    s32 *large;
    s32 *small;
    u32 unk24;
    u32 bumpTop;
    u32 bumpEnd;
    u32 wordStart;
    u32 wordTop;
    u32 wordEnd;
    Arena arena;
} Context;

extern Context *gMdlPool;

u32 MdlPoolAllocWords(s32 count) {
    Context *context = gMdlPool;
    u32 block = context->bumpTop;
    u32 next = block + count * 4;

    if (context->bumpEnd < next) {
        return 0;
    }
    context->bumpTop = next;
    return block;
}

u32 *MdlPoolAllocQwords(s32 count) {
    Context *context;
    u32 *block;
    u32 next;
    s32 words;
    s32 i;

    count++;
    context = gMdlPool;
    words = count * 4;
    block = (u32 *) context->wordTop;
    next = (u32) block + count * 16;
    context->wordTop = next;
    if (next >= context->wordEnd) {
        return NULL;
    }
    for (i = 0; i < words; i++) {
        block[i] = 0;
    }
    return block;
}
