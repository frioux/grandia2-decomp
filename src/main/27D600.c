#include "common.h"

extern char *D_003F8A68[8];
extern char D_003FEBD8[];

void strcpy(char *, char *);
void func_0027D600(u32 arg0, char *arg1) {
    if (arg0 < 4) {
        strcpy(arg1, D_003F8A68[arg0]);
        return;
    }
    *arg1 = D_003FEBD8[0];
}
