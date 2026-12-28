#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} S;
void func_002A4E90(s32, S *);
void func_002A9D88(s32 arg0, s8 arg1) {
    S s;
    s.a = arg0;
    s.b = arg1;
    func_002A4E90(-7, &s);
}
