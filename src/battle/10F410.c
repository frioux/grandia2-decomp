#include "common.h"
#include "slots.h"

extern s32 btlPoolFirstFree;
extern s32 D_0016C32C;
extern void *btlPoolBlocks[];
extern u8 btlOptions[];

/* Allocates a block and notes it in the first free entry of the table; the
   block starts with its entry's number. Hangs with a message when out of
   memory or entries. */
void *BattleAlloc(s32 size) {
    void **slot = &btlPoolBlocks[btlPoolFirstFree + 1];
    s32 *block;
    s32 entry;
    s32 i;

    btlPoolBlocks[btlPoolFirstFree] = ((void *(*)(s32))*(s32 *)memAllocSlot)(size + 0x20);
    if (btlPoolBlocks[btlPoolFirstFree] == NULL) {
        for (;;) {
            if (btlOptions[0x53D] & 0x40) {
                ((void (*)(s32, char *))*(s32 *)njPrintSlot)(0x10007, STR_00166468);
            }
            ((void (*)(void))*(s32 *)njWaitVSyncSlot)();
        }
    }
    entry = btlPoolFirstFree;
    block = btlPoolBlocks[entry];
    *block = entry;
    for (i = entry + 1; i < 0x200; i++, slot++) {
        if (*slot == NULL) {
            break;
        }
    }
    if (i >= 0x200) {
        for (;;) {
            if (btlOptions[0x53D] & 0x40) {
                ((void (*)(s32, char *))*(s32 *)njPrintSlot)(0x10007, STR_00166480);
            }
            ((void (*)(void))*(s32 *)njWaitVSyncSlot)();
        }
    }
    btlPoolFirstFree = i;
    return (u8 *)block + 0x20;
}
