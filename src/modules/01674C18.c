#include "common.h"
#include "btl_slots.h"

extern s32 func_01673BB0(s32, s32);

void func_01674C18(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 56);
    njPushMatrixEx();
    v4 = 0;
    while (v4 < 16) {
        if (*(s32 *)v8) {
            func_01673BB0(a0, v8);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 60);
    }
    njPopMatrixEx();
}
