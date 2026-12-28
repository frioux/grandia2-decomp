#include "common.h"

void func_00298828(s64 *, void *);
void func_00298FD8(void *, void *);
void func_002990F0(s64 arg0, s64 arg1) {
    u8 a[32];
    u8 b[32];
    func_00298828(&arg0, a);
    func_00298828(&arg1, b);
    func_00298FD8(a, b);
}
