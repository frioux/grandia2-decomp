/* The disc calls as the boot code uses them: retried until they succeed. */
#include "system.h"

/* what would report a disc error */
s32 func_00251E58(void) {
    return 0;
}

void sysChangeDir(const char *directory) {
retry:
    func_00251E58();
    if (gdFsChangeDir(directory) != 0) {
        func_00251E58();
        goto retry;
    }
}

GdFsFile *sysFileOpen(const char *name, GdFsDir *dir) {
    GdFsFile *file;

retry:
    func_00251E58();
    if ((file = gdFsOpen(name, dir)) == 0) {
        func_00251E58();
        goto retry;
    }
    return file;
}

void sysFileRead(GdFsFile *file, s32 sectors, void *destination) {
retry:
    func_00251E58();
    if (gdFsRead(file, sectors, destination) != 0) {
        func_00251E58();
        goto retry;
    }
}
