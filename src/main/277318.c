#include "common.h"

extern s32 movVideoDec;

void movGetSize(s32 *arg0, s32 *arg1) {
    *arg0 = *(s32 *)((u8 *)(&movVideoDec) + 0);
    *arg1 = *(s32 *)((u8 *)(&movVideoDec) + 4);
}
