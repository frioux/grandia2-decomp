#include "common.h"

typedef struct {
    s32 pad[4];
    char *path;
} W;
extern W *D_002E6AE0;
extern char *func_0029C2FC(const char *, int);
extern char *strcpy(char *, const char *);
extern char *func_0029C1D0(char *, const char *);
extern char D_003FAC70[];

s32 func_00254CD0(const char *path) {
    if (func_0029C2FC(path, '\\') != 0) {
        char *dst = D_002E6AE0->path + 0x1A;

        strcpy(dst, func_0029C2FC(path, '\\') + 1);
        func_0029C1D0(D_002E6AE0->path + 0x1A, D_003FAC70);
    } else {
        strcpy(D_002E6AE0->path + 0x1A, path);
        func_0029C1D0(D_002E6AE0->path + 0x1A, D_003FAC70);
    }
    return 0;
}
