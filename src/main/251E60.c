#include "common.h"

extern void func_00251E58();
extern s32 gdFsChangeDir(s32);
extern s32 gdFsOpen(s32, s32);
extern s32 gdFsRead(s32, s32, s32);

void sysChangeDir(s32 arg0) {
loop_1:
    func_00251E58();
    if (gdFsChangeDir(arg0) != 0) {
        func_00251E58();
        goto loop_1;
    }
}

void sysFileOpen(s32 arg0, s32 arg1) {
loop_1:
    func_00251E58();
    if (gdFsOpen(arg0, arg1) == 0) {
        func_00251E58();
        goto loop_1;
    }
}

void sysFileRead(s32 arg0, s32 arg1, s32 arg2) {
loop_1:
    func_00251E58();
    if (gdFsRead(arg0, arg1, arg2) != 0) {
        func_00251E58();
        goto loop_1;
    }
}
