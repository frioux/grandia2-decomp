#include "common.h"

extern s32 D_0010C3D8;
extern char D_0010C3E0[];

void func_00108730(s32 arg0, char *message) {
    D_0010C3D8++;
    (*(s32 (**)(char *, char *, s32))0x1019B4)(D_0010C3E0, message, 0x100);
}
