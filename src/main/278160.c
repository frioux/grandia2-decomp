#include "common.h"

s32 readBufCreate(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 0x180008)) = 0x180000;
    *((s32 *) (((u8 *) arg0) + 0x180000)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x180004)) = 0;
    return 0;
}
