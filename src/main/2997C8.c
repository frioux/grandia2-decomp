#include "common.h"

typedef struct { s32 w[4]; } Unp;
void func_00299500(f32 *, Unp *);
s32 func_00299590(Unp *, Unp *, Unp *);
s32 func_002993F0(s32);
s32 func_002997C8(f32 a, f32 b) {
    Unp ua;
    Unp ub;
    Unp ur;
    f32 fa;
    f32 fb;

    fa = a;
    fb = b;
    func_00299500(&fa, &ua);
    func_00299500(&fb, &ub);
    return func_002993F0(func_00299590(&ua, &ub, &ur));
}
