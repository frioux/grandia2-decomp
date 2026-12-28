#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Args;
s32 func_002A4E90(s32, Args *);
s32 func_002A9CC0(s32 arg0, s8 arg1, u8 *arg2) {
    Args s;
    s.a = arg0;
    s.b = arg1;
    return func_002A4E90(3, &s);
}
