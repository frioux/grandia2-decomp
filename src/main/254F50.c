#include "common.h"

void func_00254F50(void) {
}

void func_00254F58(void) {
}

s32 gdFsGetFileSctSize(void *arg0, s32 *arg1) {
    *arg1 = *(s32 *)((u8 *)(arg0) + 0x10);
    return 1;
}

s32 gdFsGetFileSize(void *arg0, s32 *arg1) {
    *arg1 = *(s32 *)((u8 *)(arg0) + 0xC);
    return 1;
}
