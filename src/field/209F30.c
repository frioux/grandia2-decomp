#include "common.h"

extern void *gMdlPool;

void *MdlPoolGetModel(s32 arg0) {
    s8 *temp_v1;
    if ((arg0 < 0) || ((temp_v1 = *((s32 **) (((u8 *) gMdlPool) + 0x18)), (arg0 < (*(*((s32 **) (((u8 *) gMdlPool) + 0x18))))) == 0))) {
        return 0;
    }
    return temp_v1 + ((arg0 * 0x1C) + 4);
}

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
} Arenas;

u32 MdlPoolAllocTexSlots(s32 count) {
    Arena *arena = &((Arenas *) gMdlPool)->arena;
    u32 block = arena->top;
    u32 next = block + count * 12;

    if (next >= arena->end) {
        return 0;
    }
    arena->top = next;
    return block;
}

u32 MdlPoolAllocTexSet(void) {
    Arena *arena = &((Arenas *) gMdlPool)->arena;
    u32 block = arena->top;
    u32 next = block + 8;

    if (next >= arena->end) {
        return 0;
    }
    arena->top = next;
    return block;
}
