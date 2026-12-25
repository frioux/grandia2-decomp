#include "common.h"

extern char D_0040D250[];
extern void func_0025AC50(s32, char *);

void func_0025ADA0(s32 a, u32 v, s32 n) {
    s32 i;
    s32 one = 1; /* this and the two equal arms are what give the disc's loop */

    D_0040D250[n] = 0;
    i = 0;
    while (n != 0) {
        if (v & one) {
            D_0040D250[n - one] = '1';
        } else if (one) {
            D_0040D250[n - one] = '0';
        } else {
            D_0040D250[n - one] = '0';
        }
        v >>= one;
        n--;
        if (++i >= 32) {
            break;
        }
    }
    func_0025AC50(a, D_0040D250);
}
