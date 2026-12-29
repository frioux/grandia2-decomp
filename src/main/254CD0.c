#include "common.h"

typedef struct {
    s32 pad[4];
    char *path;
} W;
extern W *gdFsWork;
extern char *strchr(const char *, int);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern char D_003FAC70[];

s32 gdFsChangeDir(const char *path) {
    if (strchr(path, '\\') != 0) {
        char *dst = gdFsWork->path + 0x1A;

        strcpy(dst, strchr(path, '\\') + 1);
        strcat(gdFsWork->path + 0x1A, D_003FAC70);
    } else {
        strcpy(gdFsWork->path + 0x1A, path);
        strcat(gdFsWork->path + 0x1A, D_003FAC70);
    }
    return 0;
}
