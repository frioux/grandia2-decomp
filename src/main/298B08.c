#include "common.h"

typedef struct { s32 v[8]; } Buf;
double func_002986F8(Buf *);
void func_00298828(double *, Buf *);
Buf *func_002988C8(Buf *, Buf *, Buf *);
double func_00298B08(double arg0, double arg1) {
    Buf a;
    Buf b;
    Buf c;

    func_00298828(&arg0, &a);
    func_00298828(&arg1, &b);
    return func_002986F8(func_002988C8(&a, &b, &c));
}
