/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct __sFILE;
struct _reent;
s32 printf(const char *, ...);
s32 vfprintf(struct __sFILE *, s32, s32);
typedef char *va_list;
struct _reent;
typedef struct {
    u8 pad0[0x54];
    struct _reent *_data;
} FILE;
struct _reent {
    u8 pad0[8];
    FILE *_stdout;
};
extern struct _reent *_impure_ptr;
s32 printf(const char *fmt, ...) {
    s32 ret;
    va_list ap;

    _impure_ptr->_stdout->_data = _impure_ptr;
    (ap = ((va_list)__builtin_next_arg( fmt) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)));
    ret = vfprintf(_impure_ptr->_stdout, fmt, ap);
    return ret;
}
