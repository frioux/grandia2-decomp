#include "common.h"

extern s32 MPEG2_Flag;

void func_00288AD0(void);
void _sceMpegSetIpuMp1(s32);
void func_00288AD0(void) {
    MPEG2_Flag = 0;
    _sceMpegSetIpuMp1(1);
}
