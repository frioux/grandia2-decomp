#include "common.h"

extern void mcSyncWait();
extern void mcNotifyComplete(s32, s32, s32, s32);
extern s32 sceMcFormat(s32, s32);
extern s32 mcCurrentDrive;

void func_00252A40(void) {
}

void func_00252A48(void) {
}

void func_00252A50(void) {
}

void func_00252A58(void) {
}

void func_00252A60(void) {
}

s32 mcFormatStart(s32 arg0) {
    s32 result;

    mcSyncWait();
    mcCurrentDrive = arg0;
    result = sceMcFormat(arg0, 0);
    if (result != 0) {
        result = -1;
        mcNotifyComplete(arg0, 3, -1, 0);
    }
    return result;
}
