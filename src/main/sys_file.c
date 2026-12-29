/* The disc calls as the boot code uses them: retried until they succeed. */
#include "system.h"

/* what would report a disc error */
s32 sysDiscRetryHook(void) {
    return 0;
}

void sysChangeDir(const char *directory) {
retry:
    sysDiscRetryHook();
    if (gdFsChangeDir(directory) != 0) {
        sysDiscRetryHook();
        goto retry;
    }
}

GdFsFile *sysFileOpen(const char *name, GdFsDir *dir) {
    GdFsFile *file;

retry:
    sysDiscRetryHook();
    if ((file = gdFsOpen(name, dir)) == 0) {
        sysDiscRetryHook();
        goto retry;
    }
    return file;
}

void sysFileRead(GdFsFile *file, s32 sectors, void *destination) {
retry:
    sysDiscRetryHook();
    if (gdFsRead(file, sectors, destination) != 0) {
        sysDiscRetryHook();
        goto retry;
    }
}
