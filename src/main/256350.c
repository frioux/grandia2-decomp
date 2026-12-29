#include "common.h"

extern char *gdFsGetCurrentDir(void);
extern char *strcpy(char *, const char *);
extern s32 func_0029C1D0(char *, const char *);
extern u32 strlen(const char *);
extern s32 toupper(s32);
extern s32 movPlay(const char *, s32, s32);
extern s32 movConfig;
extern s32 movPlayerStatus;
extern s32 movGsPage;

void func_00256350(void) {
}

void func_00256358(void) {
}

void func_00256360(void) {
}

void func_00256368(void) {
}

void func_00256370(void) {
}

void func_00256378(void) {
}

void movStartFile(s32 a, char *name) {
    char path[0x20];
    u32 i;
    strcpy(path, gdFsGetCurrentDir());
    func_0029C1D0(path, name);
    for (i = 0; i < (strlen(path) + 1); i++) {
        path[i] = toupper(path[i]);
    }
    movPlay(path, (movConfig ^ 1) == 0, movGsPage);
    movPlayerStatus = 1;
}
