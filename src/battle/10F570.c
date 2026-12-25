#include "common.h"

typedef struct {
    s32 index;
    u8 pad4[0x1C];
} Block0010F570;

typedef struct {
    u8 pad0[0x53D];
    u8 flags;
} Unk00164F50;

extern Block0010F570 *D_16C330[];
extern s32 D_0016C328;
extern s32 D_00164F50;
extern char D_00166498[];

#define PRINT (*(void (**)(s32, const char *))0x100810)
#define SYNC (*(void (**)(void))0x100AB0)

void func_0010F570(void *data) {
    Block0010F570 *block;
    s32 index;

    block = data;
    if (block != 0) {
        block--;
        index = block->index;
        if (block != D_16C330[index]) {
            while (1) {
                if (((Unk00164F50 *)&D_00164F50)->flags & 0x40) {
                    PRINT(0x10007, D_00166498);
                }
                SYNC();
            }
        }
        if (D_0016C328 > block->index) {
            D_0016C328 = block->index;
        }
        D_16C330[block->index] = 0;
        (*(void (**)(void *))0x101798)(block);
    }
}
