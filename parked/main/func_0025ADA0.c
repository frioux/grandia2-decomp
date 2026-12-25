/* 555: the loop keeps n - 1 in its own register on the disc. */
#include "common.h"

extern char D_0040D250[];
extern void func_0025AC50(s32, char *);

void func_0025ADA0(s32 a, u32 v, s32 n) {
    s32 i;

    D_0040D250[n] = 0;
    i = 0;
    while (n != 0) {
        if (v & 1) {
            D_0040D250[n - 1] = '1';
        } else {
            D_0040D250[n - 1] = '0';
        }
        v >>= 1;
        n--;
        if (++i >= 32) {
            break;
        }
    }
    func_0025AC50(a, D_0040D250);
}
