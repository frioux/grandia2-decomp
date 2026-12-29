#include "system.h"

char *gdFsGetCurrentDir(void) {
    return gdFsWork->dir->path;
}
