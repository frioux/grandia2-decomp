#include "common.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} S84518;
s32 func_002A2330(s32, S84518 *);
s32 func_0029DFA0(s32 arg0, S84518 *arg1) {
    s32 ret;

    if (arg1->x8 == 0) {
        arg1->x4 = 0;
        return 0;
    }
    ret = func_002A2330(arg0, arg1);
    arg1->x8 = 0;
    arg1->x4 = 0;
    return ret;
}
