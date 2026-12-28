/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
extern void _sceMpegError(char *);

void _sceMpegHeapMark(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) *(s32 *)((u8 *)(arg0) + 8);
}

void _sceMpegHeapRelease(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0xC);
}

typedef struct {
    u32 base;
    u32 length;
    u32 next;
} Arena;

u32 _sceMpegHeapAlloc(Arena *arena, u32 size, u32 align) {
    u32 start;
    u32 end;

    start = (arena->next + align - 1) / align * align;
    end = start + size;
    if (arena->base + arena->length >= end) {
        arena->next = end;
        return start;
    }
    _sceMpegError(STR_003FFD98);
    return 0;
}
