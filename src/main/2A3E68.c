#include "common.h"

struct __sFILE;
s32 func_002A3E68(void *, const char *, s32);
s32 func_002A4558(s32 *, s32, s32, s32);
s64 func_002A4440(s32 *, s32, s32, s32);
typedef struct __sFILE {
    u8 pad0[0xC];
    s16 _flags;
    s16 _file;
    u8 pad10[0x44];
    void *_data;
} FILE;
s32 func_002A3E68(void *cookie, const char *buf, s32 n) {
    FILE *fp = (FILE *)cookie;
    s32 w;

    if (fp->_flags & 0x100)
        (void)func_002A4558(fp->_data, fp->_file, 0, 2);
    fp->_flags &= ~0x1000;
    w = func_002A4440(fp->_data, fp->_file, buf, n);
    return w;
}
