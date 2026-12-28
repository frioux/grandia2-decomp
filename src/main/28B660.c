#include "common.h"

extern void _sceMpegIpuVdec(s32);

void _getDmvector(void) {
    _sceMpegIpuVdec(3);
    NO_TAIL_CALL();
}
