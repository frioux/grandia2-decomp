// score 675: end is computed before the delay loop on disc and the loop test is i < 0x21000; register and order differences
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
    u8 *end;
    u32 i;

    D_0023A848.base = block;
//{
    D_0023A848.next = block;
    end = block + 0x210000;
//|
    D_0023A848.next = D_0023A848.base;
    end = D_0023A848.base + 0x210000;
//|
    end = block + 0x210000;
    D_0023A848.next = block;
//}
//{
    i = 0;
    do {
        i++;
    } while (i < 0x21000);
//|
    for (i = 0; i < 0x21000; i++) {
    }
//}
    D_0023A848.end = end;
}
