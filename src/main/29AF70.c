#include "common.h"

typedef char *va_list;
typedef struct {
    u8 pad0[8];
    s32 w8;
} Obj;
void func_0029E118(Obj *, s32, s32, va_list);
void func_0029AF70(Obj *arg0, s32 arg1, ...) {
    va_list ap;
    (ap = ((va_list)__builtin_next_arg( arg1) -                                                (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)));
    func_0029E118(arg0, arg0->w8, arg1, ap);
}
