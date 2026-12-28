#include "common.h"

void _sceMpegDoCallback(s32 a0, s32 *a1);
void _sceMpegCallNodata(s32 a0) {
    s32 buf[8];
    buf[0] = 1;
    _sceMpegDoCallback(a0, buf);
}
