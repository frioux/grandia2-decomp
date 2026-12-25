#include "common.h"

/* PARKED at score 200 (30 with a permuter trick that reads an unset variable): where `count += start` lands and v0/v1. */

extern s32 D_002468A8[];
extern s32 *D_00237398;

void func_001A3FE0(s32 item, s32 row);

void func_001A40E0(s32 start, s32 count, s32 page, s32 row) {
    s32 max;
    s32 first;
    s32 i;

    //{
    first = start;
    count = first + count;
//|
    first = start;
    count += first;
//|
    count = start + count;
    first = start;
//}
    max = D_002468A8[page];
    max = max < count ? max : count;
    for (i = 0; start < max; start++, i++) {
        func_001A3FE0(D_00237398[page * 0x100 + start], row + i);
    }
}
