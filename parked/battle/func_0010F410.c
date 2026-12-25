#include "common.h"

typedef struct {
    s32 index;
    u8 pad4[0x1C];
} Block0010F410;

typedef struct {
    u8 pad0[0x53D];
    u8 flags;
} Unk00164F50;

extern Block0010F410 *D_16C330[];
extern s32 D_0016C328;
extern s32 D_00164F50;
extern char D_00166468[];
extern char D_00166480[];

#define PRINT (*(void (**)(s32, const char *))0x100810)
#define SYNC (*(void (**)(void))0x100AB0)

void *func_0010F410(s32 size) {
    Block0010F410 *block;
    s32 i;

    D_16C330[D_0016C328] = (*(Block0010F410 *(**)(s32))0x1017A8)(size + 0x20);
    if (D_16C330[D_0016C328] == 0) {
        while (1) {
            if (((Unk00164F50 *)&D_00164F50)->flags & 0x40) {
                PRINT(0x10007, D_00166468);
            }
            SYNC();
        }
    }
    block = D_16C330[D_0016C328];
    block->index = D_0016C328;
    for (i = D_0016C328 + 1; i < 0x200; i++) {
        if (D_16C330[i] == 0) {
            break;
        }
    }
    if (i >= 0x200) {
        while (1) {
            if (((Unk00164F50 *)&D_00164F50)->flags & 0x40) {
                PRINT(0x10007, D_00166480);
            }
            SYNC();
        }
    }
    D_0016C328 = i;
    return block + 1;
}
