#include "common.h"

typedef struct {
    s32 v[8];
} Ranks;

extern Ranks gMenuSortRankTable;

/* bubble sorts `values` upwards */
void MenuSortInts(s32 count, s32 *values) {
    s32 last;
    s32 i;
    s32 n;
    s32 *p;

    n = count - 1;
    last = -1;
    if (n >= 0) {
        do {
            i = 1;
            if (n > 0) {
                p = values;
                do {
                    s32 a = p[0];
                    s32 b = p[1];

                    if (b < a) {
                        p[0] = b;
                        last = i - 1;
                        p[1] = a;
                    }
                    i++;
                    p++;
                } while (n >= i);
            }
            n = last;
            last = -1;
        } while (n >= 0);
    }
}

/* Bubble sorts `order` by the rank of each value. */
void MenuSortByRank(s32 count, s32 *order) {
    Ranks rank = gMenuSortRankTable;
    s32 n = count - 1;
    s32 last = -1;
    s32 i;
    s32 *p;
    s32 first;

    while (n >= 0) {
        first = 0;
        for (p = order, i = 1; n >= i; i++, p++) {
            s32 a = p[first];
            s32 b = p[1];

            if (rank.v[b] < rank.v[a]) {
                last = b; /* this and `first` fix the disc's registers */
                p[*&first] = last;
                last = i - 1;
                p[1] = a;
            }
        }
        n = last;
        last = -1;
    }
}
