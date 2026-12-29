/* The battle's own memory pool. */
#include "common.h"
#include "slots.h"

#define PRINT (*(void (**)(s32, const char *))njPrintSlot)

typedef struct {
    s32 index;
    u8 pad4[0x1C];
} Block0010F570;

extern void *btlPoolBlocks[];
extern s32 btlPoolFirstFree;
extern s32 D_0016C32C;
extern u8 btlSaveStatus[];
extern char dbgBattleFreeTitleText[];

void BattlePoolInit(void) {
    s32 i;
    void **p = btlPoolBlocks;

    for (i = 0x1FF; i >= 0; i--) {
        *p++ = 0;
    }
    btlPoolFirstFree = 0;
}

void BattlePoolFreeAll(void) {
    void **slot = btlPoolBlocks;
    s32 i;

    for (i = 0x1FF; i >= 0; i--) {
        void *block = *slot++;

        if (block != 0) {
            (*(s32 (**)(void *))memFreeSlot)(block);
        }
    }
}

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
            if (btlSaveStatus[0x53D] & 0x40) {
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
            if (btlSaveStatus[0x53D] & 0x40) {
                ((void (*)(s32, char *))*(s32 *)njPrintSlot)(0x10007, STR_00166480);
            }
            ((void (*)(void))*(s32 *)njWaitVSyncSlot)();
        }
    }
    btlPoolFirstFree = i;
    return (u8 *)block + 0x20;
}

void BattleFree(void *data) {
    Block0010F570 *block;
    s32 index;

    block = data;
    if (block != 0) {
        block--;
        index = block->index;
        if (block != btlPoolBlocks[index]) {
            while (1) {
                if (btlSaveStatus[0x53D] & 0x40) {
                    PRINT(0x10007, dbgBattleFreeTitleText);
                }
                njWaitVSync();
            }
        }
        if (btlPoolFirstFree > block->index) {
            btlPoolFirstFree = block->index;
        }
        btlPoolBlocks[block->index] = 0;
        memFree(block);
    }
}
