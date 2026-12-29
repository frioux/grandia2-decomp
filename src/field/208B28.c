#include "common.h"
#pragma nosched

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} S23A848;

extern S23A848 D_0023A848;

/* Takes size bytes from the arena and returns where they start. */
u32 FieldStaticAlloc(u32 size) {
    u32 old = D_0023A848.unk10;

    D_0023A848.unk10 = old + size;
    return old;
}
