#include "common.h"

/* PARKED at score 65: scheduling and registers inside the swap. */

typedef struct {
    s32 v[8];
} Ranks;

extern Ranks D_002400F8;

/* Bubble sorts `order` by the rank of each value. */
void func_001A4718(s32 count, s32 *order) {
    Ranks rank = D_002400F8;
    s32 n = count - 1;
    s32 last = -1;
    s32 i;
    s32 *p;

    while (n >= 0) {
        for (p = order, i = 1; n >= i; i++, p++) {
            s32 a = p[0];
            s32 b = p[1];

            if (rank.v[b] < rank.v[a]) {
                last = b; /* overwritten below; the disc's registers need it */
                p[0] = last;
                last = i - 1;
                p[1] = a;
            }
        }
        n = last;
        last = -1;
    }
}
