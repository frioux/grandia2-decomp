#include "common.h"

f32 func_00214760(f32 *a, f32 *b); /* dot product */
f32 func_00214870(f32 x);  /* 1 / sqrt */










void func_00180810(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}
