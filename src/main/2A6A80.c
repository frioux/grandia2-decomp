#include "common.h"

void func_002A60D8(s32);
void func_002A6480(char *, char *);
void func_002A6A80(s32, ...);
typedef char *va_list;
extern void (*D_003FA738)(s32);
void func_002A6A80(s32 arg0, ...) {
    va_list ap;
    void (*old)(s32);

    old = D_003FA738;
    D_003FA738 = func_002A60D8;
    (ap = ((va_list)__builtin_next_arg( arg0) -            (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)));
    func_002A6480(arg0, ap);
    D_003FA738 = old;
}
