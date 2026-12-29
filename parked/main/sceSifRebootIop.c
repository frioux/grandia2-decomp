/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 340: registers of the two strings and the form of the second copy loop. */
#include "common.h"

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
    u8 *d;
    src = D_004012D0;
    for (s = arg0; (*s) != 0; s++) {
    }
    if (((u32) ((s + 11) - arg0)) > 0x50) {
        printf(D_004012E0, d);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while ((*src) != 0) {
        do {
            *(d++) = *(src++);
        }
        while (0);
    }
    for (s = arg0; (*s) != 0; s++) {
        *(d++) = *s;
    }
    *d = 0;
    return sceSifResetIop(buf, 0);
}
