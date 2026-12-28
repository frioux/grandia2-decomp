#include "common.h"

extern char *D_003F8A48[3];

void strcpy(u8 *, char *);
extern u8 D_003FEBD8;
void func_0027D510(u32 arg0, u8 *arg1) {
    if (arg0 < 8) {
        strcpy(arg1, D_003F8A48[arg0]);
        return;
    }
    *arg1 = D_003FEBD8;
}
