#include "common.h"

typedef struct {
    u8 *base;
    u8 *next;
    u8 *end;
} Arena;

extern Arena gFieldStaticArena;
extern u8 *FieldHeapAlloc(s32);

void FieldStaticArenaInit(void) {
    u8 *block = FieldHeapAlloc(0x210000);
    u32 i;
    u32 count;

    gFieldStaticArena.base = block;
    gFieldStaticArena.next = block;
    block += 0x210000;
    count = 0x210000 / 16;
    /* what the loop did to each 16 bytes is gone */
    for (i = 0; i < count; i++) {
    }
    gFieldStaticArena.end = block;
}
