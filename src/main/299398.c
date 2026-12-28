#include "common.h"

void func_00299F60(s32, s32, s32, s32);
void dptofp(s64);
typedef struct {
    s32 a, b, c;
    s64 v;
} T;
void func_00298828(s64 *, T *);
void dptofp(s64 arg0) {
    T t;
    s64 x;
    s32 r;

    x = arg0;
    func_00298828(&x, &t);
    r = t.v >> 30;
    if (t.v & 0x3FFFFFFF) {
        r |= 1;
    }
    func_00299F60(t.a, t.b, t.c, r);
}
