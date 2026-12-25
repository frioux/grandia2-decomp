#include "common.h"

typedef struct {
    f32 v[6];
} E;
extern f32 func_0026AA10(f32);

void func_0026AA50(f32 *out, E *e, s32 n) {
    s32 i;

    *out = e->v[2] = func_0026AA10(e->v[2]);
    e++;
    for (i = 1; i < n; i++) {
        e->v[2] = func_0026AA10(e->v[2]);
        e++;
    }
}
