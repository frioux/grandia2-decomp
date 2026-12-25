#include "common.h"

void func_00255230(void) {
}

void func_00255238(void) {
}

typedef struct {
    s32 count;
    u8 pad[0x16];
    char path[0x2C];
    char name[0x100][0x2C];
} W;
extern char *func_0029C2FC(const char *, int);
extern char *strcpy(char *, const char *);
extern char *func_0029C1D0(char *, const char *);
extern int strcmp(const char *, const char *);
extern char D_003FAC70[];
extern char D_003FBDA8[];
extern char *D_002E66E0[];

s32 func_00255240(const char *path, W *w) {
    s32 i;

    if (func_0029C2FC(path, '\\') != 0) {
        strcpy(w->path, func_0029C2FC(path, '\\') + 1);
    } else {
        strcpy(w->path, path);
    }
    func_0029C1D0(w->path, D_003FAC70);
    w->count = 1;
    if (strcmp(w->path, D_003FBDA8) == 0) {
        for (i = 0; i < 0x100; i++) {
            strcpy(w->name[i], D_002E66E0[i]);
            w->count++;
        }
    }
    return 0;
}
