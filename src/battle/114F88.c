#include "common.h"

extern s32 D_00165B38;
extern char D_00165B40[];

void func_00114F88(s32 arg0, char *message) {
    D_00165B38++;
    (*(s32 (**)(char *, char *, s32))0x1019B4)(D_00165B40, message, 0x100);
}
