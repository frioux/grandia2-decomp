#include "common.h"
#include "slots.h"

extern s32 D_0016C328;
extern s32 D_0016C32C;
extern void *D_0016C330[];
extern u8 btlOptions[];

/* Allocates a block and notes it in the first free entry of the table; the
   block starts with its entry's number. Hangs with a message when out of
   memory or entries. */
void *func_0010F410(s32 size) {
    void **slot = &D_0016C330[D_0016C328 + 1];
    s32 *block;
    s32 entry;
    s32 i;

    D_0016C330[D_0016C328] = ((void *(*)(s32))*(s32 *)memAllocSlot)(size + 0x20);
    if (D_0016C330[D_0016C328] == NULL) {
        for (;;) {
            if (btlOptions[0x53D] & 0x40) {
                ((void (*)(s32, char *))*(s32 *)njPrintSlot)(0x10007, STR_00166468);
            }
            ((void (*)(void))*(s32 *)njWaitVSyncSlot)();
        }
    }
    entry = D_0016C328;
    block = D_0016C330[entry];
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
    D_0016C328 = i;
    return (u8 *)block + 0x20;
}
