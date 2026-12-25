#include "common.h"

s32 func_01673B20(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = 0;
    v8 = 0;
    while (v8 < 16) {
        if (*(s32 *)a0) {
            v4 = (v4 + 1);
        }
        v8 = (v8 + 1);
        a0 = (a0 + 60);
    }
    return v4;
}
