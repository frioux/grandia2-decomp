#include "common.h"

typedef struct {
    u32 base;
    u32 next;
    u32 end;
} Arena;

extern Arena gFieldStaticArena;

u32 FieldStaticAlloc32(s32 size) {
    u32 from = gFieldStaticArena.next;

    from = (from & 0x1F) ? (from & ~0x1F) + 0x20 : from;
    gFieldStaticArena.next = from + size;
    return from;
}
