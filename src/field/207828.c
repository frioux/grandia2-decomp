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

extern s32 D_0023A3D8;
extern void func_001F8288(void);
extern s32 func_001F8490(void);
extern s32 func_001FA328(void);

s32 func_00207950(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    for (;;) {
        if (func_001FA328() == 1) {
            func_001F8288();
        }
        if ((*(s32 (**)(s32, s32, s32, s32)) 0x100030)(arg0, arg1, arg2, arg3) == 0) {
            break;
        }
        if (func_001FA328() == 1) {
            func_001F8288();
        }
        func_001F8490();
        if (++D_0023A3D8 >= 0x15) {
            (*(void (**)(s32, s32)) 0x103E34)(1, arg0);
        }
    }
    D_0023A3D8 = 0;
    return 0;
}
