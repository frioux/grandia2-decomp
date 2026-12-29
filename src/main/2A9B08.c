/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 SifGetReg(s32);
extern void SifSetReg(s32, s32);
extern void func_002A4ED0();

s32 sceSifSyncIop(void) {
    if (SifGetReg(4) & 0x40000) {
        SifSetReg(4, 0x40000);
        func_002A4ED0();
        return 1;
    }
    return 0;
}

s32 printf();
void sceSifExitRpc(void);
void sceSifInitRpc(s32);
s32 sceSifRebootIop(char *);
s32 sceSifResetIop(char *, s32);
extern char D_004012D0[];
extern char D_004012E0[];

s32 sceSifRebootIop(char *arg0) {
    char buf[0x50];
    char *s;
    char *src;
    src = D_004012D0;
    for (s = arg0; (*s) != 0; s++) {
    }
    if (((u32) ((s + 11) - arg0)) > 0x50) {
        printf(D_004012E0, arg0);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    s = buf;
    while ((*src) != 0) {
            *s++ = *src++;
    }
    while (*arg0 != 0) {
        *s++ = *arg0++;
    }
    *s = 0;
    return sceSifResetIop(buf, 0);
}
