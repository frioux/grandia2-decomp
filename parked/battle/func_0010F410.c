/* Parked: score 470 to 750. Pool allocation; the scan for the next free block is laid out differently. */
#include "common.h"

extern s32 D_0016C328;
extern s32 D_0016C32C;
extern void *D_0016C330[];
extern u8 btlOptions[];
extern u8 D_00166468[];
extern u8 D_00166480[];

void *func_0010F410(s32 size) {
    void **slot = &D_0016C330[D_0016C328 + 1];
    s32 *block;
    s32 i;
    D_0016C330[D_0016C328] = ((void *(*)()) (*((s32 *) 0x1017A8)))(size + 0x20, i);
    if (D_0016C330[D_0016C328] == ((void *) 0)) {
        for (;;) {
            if (btlOptions[0x53D] & 0x40) {
                ((void (*)(s32, u8 *)) (*((s32 *) 0x100810)))(0x10007, D_00166468);
            }
            ((void (*)(void)) (*((s32 *) 0x100AB0)))();
        }
    }
    block = D_0016C330[D_0016C328];
    *block = D_0016C328;
    for (i = D_0016C328 + 1; i < 0x200; i++, slot++) {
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
    D_0016C328 = i;
    return ((u8 *) block) + 0x20;
}
