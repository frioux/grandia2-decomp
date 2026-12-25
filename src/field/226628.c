#include "common.h"

f32 func_00214760(f32 *a, f32 *b); /* dot product */
f32 func_00214870(f32 x);  /* 1 / sqrt */







void func_00226628(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}
