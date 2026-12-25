/* score 2060 with the globals volatile, as the interrupt handlers that share them would have them. */
#include "common.h"

typedef unsigned int u128_ __attribute__((mode(TI)));
extern u128_ *D_00820B80, *D_00820B84;
extern volatile s32 D_00420B00, D_00420B04;
extern volatile s32 D_00420B10[];
extern volatile u8 D_00420B80[][0x200000];
extern volatile s32 D_002E70DC;
extern char D_003FD658[];
extern s32 printf(const char *, ...);

s32 func_00260C10(void) {
    u128_ *tag = D_00820B80;
    s32 used;

    *tag = 0;
    *(u32 *)tag = 0x70000000;
    D_00420B10[D_00420B00] = 2;
    used = (u8 *)tag - (u8 *)D_00420B80;
    D_00420B04 = D_00420B00;
    D_00820B84 = tag;
    if ((used - (D_00420B00 << 21)) >> 2 > 0x80000) {
        printf(D_003FD658);
    }
    D_002E70DC = (used - (D_00420B00 << 21)) >> 2;
    D_00420B00 ^= 1;
    return used - (D_00420B00 << 21);
}

