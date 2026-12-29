#pragma nosched
// score 675: end is computed before the delay loop on disc and the loop test is i < 0x21000; register and order differences
#include "common.h"

typedef struct {
    u8 *base;
    u8 *next;
    u8 *end;
} Arena;

extern Arena gFieldStaticArena;
extern u8 *FieldHeapAlloc(s32);

void func_00208A78(void) {
    u8 *block = FieldHeapAlloc(0x210000);
    u8 *end;
    u32 i;

    gFieldStaticArena.base = block;
    gFieldStaticArena.next = block;
    end = block + 0x210000;
    i = 0;
    do {
        i++;
    } while (i < 0x21000);
    gFieldStaticArena.end = end;
}
