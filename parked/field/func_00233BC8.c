/* score 400 - 3 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    s32 count;
    s32 ids[1];
} S23BAD0;

extern S23BAD0 D_0023BAD0;

s32 func_00233BC8(s32 arg0) {
    s32 i;

    for (i = 0; i < D_0023BAD0.count; i++) {
        if (D_0023BAD0.ids[i] == arg0) {
            D_0023BAD0.ids[i] = 0;
            return 0;
        }
    }
    return 0;
}
