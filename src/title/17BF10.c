#include "common.h"

typedef struct {
    s32 v[8];
} Ranks;

extern Ranks D_0018CDC0;


/* Bubble sorts `order` by the rank of each value. */
void CardSortByRank(s32 count, s32 *order) {
    Ranks rank = D_0018CDC0;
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
