#include "common.h"

typedef struct {
    s32 v[8];
} Ranks;

extern Ranks D_002400F8;

void func_001A46B0(s32 arg0, void *arg1) {
    s32 temp_a3;
    s32 temp_v1;
    s32 var_a0;
    s32 var_t0;
    s32 var_t1;
    void *var_a2;

    var_a0 = arg0 - 1;
    var_t1 = -1;
    if (var_a0 >= 0) {
        do {
            var_t0 = 1;
            if (var_a0 > 0) {
                var_a2 = arg1;
                do {
                    temp_a3 = *(s32 *)((u8 *)(var_a2) + 0);
                    temp_v1 = *(s32 *)((u8 *)(var_a2) + 4);
                    if (temp_v1 < temp_a3) {
                        *(s32 *)((u8 *)(var_a2) + 0) = temp_v1;
                        var_t1 = var_t0 - 1;
                        *(s32 *)((u8 *)(var_a2) + 4) = temp_a3;
                    }
                    var_t0 += 1;
                    var_a2 += 4;
                } while (var_a0 >= var_t0);
            }
            var_a0 = var_t1;
            var_t1 = -1;
        } while (var_a0 >= 0);
    }
}

/* Bubble sorts `order` by the rank of each value. */
void MenuSortByRank(s32 count, s32 *order) {
    Ranks rank = D_002400F8;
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
