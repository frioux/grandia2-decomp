/* Parked: score 665 to 750. Pool allocation; the scan for the next free block is laid out differently. */
#include "common.h"

extern s32 D_0016C328;
extern s32 D_0016C32C;
extern void *D_0016C330[];
extern u8 D_00164F50[];
extern u8 D_00166468[];
extern u8 D_00166480[];

/* Takes one block from the pool, allocating it, and returns it past its header. */
void *func_0010F410(s32 size) {
    void **slot = &D_0016C330[D_0016C328 + 1];
    s32 *block;
    s32 i;
    u8 *data;

    D_0016C330[D_0016C328] = ((void * (*)(s32)) *(s32 *)0x1017A8)(size + 0x20);
    if (D_0016C330[D_0016C328] == NULL) {
        for (;;) {
            if (D_00164F50[0x53D] & 0x40) {
                ((void (*)(s32, u8 *)) *(s32 *)0x100810)(0x10007, D_00166468);
            }
            ((void (*)(void)) *(s32 *)0x100AB0)();
        }
    }
    block = D_0016C330[D_0016C328];
    *block = D_0016C328;
    data = (u8 *)block + 0x20;
    for (i = D_0016C328 + 1; i < 0x200; i++, slot++) {
        if (*slot == NULL) {
            break;
        }
    }
    if (i >= 0x200) {
        for (;;) {
            if (D_00164F50[0x53D] & 0x40) {
                ((void (*)(s32, u8 *)) *(s32 *)0x100810)(0x10007, D_00166480);
            }
            ((void (*)(void)) *(s32 *)0x100AB0)();
        }
    }
    D_0016C328 = i;
    return data;
}
