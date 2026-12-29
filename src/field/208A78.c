#include "common.h"

typedef struct {
    u8 *base;
    u8 *next;
    u8 *end;
} Arena;

extern Arena D_0023A848;
extern u8 *FieldHeapAlloc(s32);

void func_00208A78(void) {
    u8 *block = FieldHeapAlloc(0x210000);
    u32 i;
    u32 count;

    D_0023A848.base = block;
    D_0023A848.next = block;
    block += 0x210000;
    count = 0x210000 / 16;
    /* what the loop did to each 16 bytes is gone */
    for (i = 0; i < count; i++) {
    }
    D_0023A848.end = block;
}
