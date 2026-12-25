#include "common.h"

extern s32 D_002480C0;
extern s32 D_00247418;
extern char D_00247420[][32];
extern char *func_00207788(s32);

void func_00207828(s32 arg0, char *note) {
    char *name;

    D_002480C0++;
    name = func_00207788(arg0);
    if (name == 0) {
        name = STR_00244D60;
    }
    (*(s32 (**)(char *, char *, s32))0x1019B4)(D_00247420[D_00247418], name, 0x1F);
    if (note != 0) {
        (*(s32 (**)(char *, char *, s32))0x1019B8)(D_00247420[D_00247418], note, 0x1F);
    }
    D_00247418++;
    if (D_00247418 >= 100) {
        D_00247418 = 0;
    }
}

/* the last `count` notes of the log, newest first */
void func_002078E0(s32 count, char **out) {
    s32 index = D_00247418;
    s32 i;

    index--;
    if (index < 0) {
        index = 99;
    }
    for (i = 0; i < count; i++) {
        out[i] = D_00247420[index];
        index--;
        if (index < 0) {
            index = 99;
        }
    }
}
