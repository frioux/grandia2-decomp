#include "common.h"
#pragma nosched

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} S23A848;

extern S23A848 gFieldStaticArena;

/* Takes size bytes from the arena and returns where they start. */
u32 FieldStaticAlloc(u32 size) {
    u32 old = gFieldStaticArena.unk10;

    gFieldStaticArena.unk10 = old + size;
    return old;
}
