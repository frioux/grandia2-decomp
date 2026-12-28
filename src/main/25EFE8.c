#include "common.h"

void func_0025EFE8(void) {
}

void func_0025EFF0(void) {
}

void func_0025EFF8(void) {
}

typedef struct {
    void *ptr;
    s32 size;
} Block;

extern Block D_0040DAD0[0x400];
extern s32 D_002E6AFC;
extern s32 D_002E6B00;
extern void func_0029A410(void *);

void EffSpawnModelEffects(void *ptr) {
    s32 i;

    for (i = 0; i < 0x400; i++) {
        if (D_0040DAD0[i].ptr == ptr) {
            D_002E6AFC -= D_0040DAD0[i].size;
            D_002E6B00 += D_0040DAD0[i].size;
            D_0040DAD0[i].ptr = 0;
            break;
        }
    }
    func_0029A410(ptr);
}
