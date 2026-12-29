#include "common.h"

extern char njPrintWork[];
extern void njPrintAdd(s32, char *);

void njPrintB(s32 a, u32 v, s32 n) {
    s32 i;
    s32 one = 1; /* this and the two equal arms are what give the disc's loop */

    njPrintWork[n] = 0;
    i = 0;
    while (n != 0) {
        if (v & one) {
            njPrintWork[n - one] = '1';
        } else if (one) {
            njPrintWork[n - one] = '0';
        } else {
            njPrintWork[n - one] = '0';
        }
        v >>= one;
        n--;
        if (++i >= 32) {
            break;
        }
    }
    njPrintAdd(a, njPrintWork);
}
