#include "common.h"
#include "slots.h"

typedef struct {
    s32 index;
    u8 pad4[0x1C];
} Block0010F570;

typedef struct {
    u8 pad0[0x53D];
    u8 flags;
} Unk00164F50;

extern Block0010F570 *btlPoolBlocks[];
extern s32 btlPoolFirstFree;
extern s32 btlOptions;
extern char D_00166498[];

#define PRINT (*(void (**)(s32, const char *))njPrintSlot)

void BattleFree(void *data) {
    Block0010F570 *block;
    s32 index;

    block = data;
    if (block != 0) {
        block--;
        index = block->index;
        if (block != btlPoolBlocks[index]) {
            while (1) {
                if (((Unk00164F50 *)&btlOptions)->flags & 0x40) {
                    PRINT(0x10007, D_00166498);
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
