#include "common.h"

extern char *func_00254CB8(void);
extern char *strcpy(char *, const char *);
extern s32 func_0029C1D0(char *, const char *);
extern u32 func_0029C6E4(const char *);
extern s32 func_0029DF80(s32);
extern s32 func_002773B8(const char *, s32, s32);
extern s32 D_0040A738;
extern s32 D_0040A72C;
extern s32 D_002E6AEC;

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

void func_00256380(s32 a, char *name) {
    char path[0x20];
    u32 i;
    strcpy(path, func_00254CB8());
    func_0029C1D0(path, name);
    for (i = 0; i < (func_0029C6E4(path) + 1); i++) {
        path[i] = func_0029DF80(path[i]);
    }
    func_002773B8(path, (D_0040A738 ^ 1) == 0, D_002E6AEC);
    D_0040A72C = 1;
}
