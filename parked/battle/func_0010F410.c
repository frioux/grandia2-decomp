/* Parked: score 470 to 750. Pool allocation; the scan for the next free block is laid out differently. */
#include "common.h"

extern s32 btlPoolFirstFree;
extern s32 D_0016C32C;
extern void *btlPoolBlocks[];
extern u8 btlOptions[];
extern u8 D_00166468[];
extern u8 D_00166480[];

void *BattleAlloc(s32 size) {
    void **slot = &btlPoolBlocks[btlPoolFirstFree + 1];
    s32 *block;
    s32 i;
    btlPoolBlocks[btlPoolFirstFree] = ((void *(*)()) (*((s32 *) 0x1017A8)))(size + 0x20, i);
    if (btlPoolBlocks[btlPoolFirstFree] == ((void *) 0)) {
        for (;;) {
            if (btlOptions[0x53D] & 0x40) {
                ((void (*)(s32, u8 *)) (*((s32 *) 0x100810)))(0x10007, D_00166468);
            }
            ((void (*)(void)) (*((s32 *) 0x100AB0)))();
        }
    }
    block = btlPoolBlocks[btlPoolFirstFree];
    *block = btlPoolFirstFree;
    for (i = btlPoolFirstFree + 1; i < 0x200; i++, slot++) {
        if ((*slot) == ((void *) 0)) {
            break;
        }
    }
    do {
        if (i >= 0x200) {
            for (;;) {
                if (btlOptions[0x53D] & 0x40) {
                    ((void (*)(s32, u8 *)) (*((s32 *) 0x100810)))(0x10007, D_00166480);
                }
                ((void (*)(void)) (*((s32 *) 0x100AB0)))();
            }
        }
    }
    while (0);
    btlPoolFirstFree = i;
    return ((u8 *) block) + 0x20;
}
