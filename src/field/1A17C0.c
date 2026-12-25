#include "common.h"

extern s32 D_0023739C; /* number of choices; -1: none */
extern s32 D_002373A0[];
extern s32 D_002467F8; /* the one drawn */

s32 func_00192360(s32 flag);

#define rand (*(s32 (**)(void))0x101970)

s32 func_001A17C0(void) {
    s32 n;

    n = D_0023739C + 1;
    D_002467F8 += 0; /* emits nothing; the disc's registers need it */
    if (n != 0) {
        n = rand() % D_0023739C + 1;
    }
    D_002467F8 = n;
    if (n >= D_0023739C) {
        if (func_00192360(0x8CD) != 0) {
            D_002467F8 = 8;
        } else if (func_00192360(0x8CE) != 0) {
            D_002467F8 = 7;
        } else {
            D_002467F8 = 0;
        }
    } else {
        D_002467F8 = D_002373A0[n];
    }
    return D_002467F8;
}
