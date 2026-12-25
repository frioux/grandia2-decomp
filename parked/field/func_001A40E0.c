#include "common.h"

/* PARKED at score 10: the operands of `count += start` are the other way round
 * on the disc (addu a1,a0,a1). */

extern s32 D_002468A8[];
extern s32 *D_00237398;

void func_001A3FE0(s32 item, s32 row);

void func_001A40E0(s32 start, s32 count, s32 page, s32 row) {
    s32 max;
    s32 first;
    s32 i;

    count += start;
    first = start;
    max = D_002468A8[page];
    max = max < count ? max : count;
    for (i = 0; first < max; first++, i++) {
        func_001A3FE0(D_00237398[page * 0x100 + first], row + i);
    }
}
