#include "common.h"

typedef struct {
    f32 v[6];
} E;
extern f32 thInvDepth(f32);

void thPointsInvDepth6(f32 *out, E *e, s32 n) {
    s32 i;

    *out = e->v[2] = thInvDepth(e->v[2]);
    e++;
    for (i = 1; i < n; i++) {
        e->v[2] = thInvDepth(e->v[2]);
        e++;
    }
}
