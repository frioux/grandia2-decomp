#include "common.h"

void func_00253258(void) {
}

void func_00253260(void) {
}

extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 sceMcOpen(s32, s32, const char *, s32);
extern s32 sceMcRead(s32, void *, s32);
extern s32 sceMcClose(s32);
extern s32 func_002528F0(s32);
extern s32 D_0040A288;
extern s32 D_0040A28C;
extern s32 D_0040A290;

/* Open a file of the save and start reading it. */
s32 func_00253268(s32 slot, const char *name, void *buffer, s32 sectors) {
    s32 cmd;
    s32 result;
    s32 port = func_002528F0(slot);
    s32 fd;
    s32 size;
    do {
        if (sceMcOpen(port, 0, name, 1) == 0) {
            break;
        }
        sceMcSync(0, &cmd, &result);
    } while (1);
    sceMcSync(0, &cmd, &result);
    if (cmd == 2) {
        fd = result;
        size = sectors << 9;
        if (sceMcRead(fd, buffer, size) != 0) {
            if (sceMcClose(fd) == 0) {
                sceMcSync(0, &cmd, &result);
            }
            return -1;
        }
        D_0040A290 = slot;
        D_0040A288 = fd;
        D_0040A28C = size;
        return 0;
    }
    return -1;
}
