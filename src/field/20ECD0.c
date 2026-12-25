#include "common.h"

extern void func_002093F8(s32 *);
extern s32 func_00209EE0(s32, s32);
extern s32 D_0023A1F0;

s32 func_0020ECD0(s32 arg0, s32 arg1) {
    func_002093F8(&D_0023A1F0);
    return func_00209EE0(arg0, arg1);
}

extern s32 *func_00209F30(s32);

s32 *func_0020ED18(s32 id) {
    s32 i = 0;
    s32 *item;

    func_002093F8(&D_0023A1F0);
    while ((item = func_00209F30(i)) != 0) {
        i++;
        if (*item == id) {
            return item;
        }
    }
    return 0;
}
