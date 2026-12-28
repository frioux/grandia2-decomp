#include "common.h"

typedef struct Ptr100 {
    s32 count;
    s32 items[0x100];
} Ptr100;

extern Ptr100 *mapWallList;
void func_00207828(s32, s32);

void func_001DB830(s32 x) {
    if (mapWallList->count >= 0x100) {
        func_00207828(0x80001, 0);
    } else {
        mapWallList->items[mapWallList->count++] = x;
    }
}
