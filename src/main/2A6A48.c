#include "common.h"

void func_002A6A48(s32, ...);
void func_002A6480(char *, char *);
typedef char *va_list;
void func_002A6A48(s32 arg0, ...) {
    va_list ap;

    (ap = ((va_list)__builtin_next_arg( arg0) -            (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)));
    func_002A6480(arg0, ap);
}
