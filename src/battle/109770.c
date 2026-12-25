#include "common.h"

extern s32 D_00161884;
extern s32 D_00161800;
extern void *D_00161878;
extern void *D_00161AB0;
extern void *D_00161AF4;
extern void *D_00161AFC;
extern void *D_0016C314;
extern void *D_0016C310;
extern void *D_0016C318;
extern void func_00114E50(void);
extern void func_0010FD80(void);
extern void func_0010F3B0(void);

#define FREE (*(void (**)(void *))0x101798)

void func_00109770(void) {
    if (D_00161884 >= -1) {
        func_00114E50();
        func_0010FD80();
        func_0010F3B0();
    }
    if (D_00161800 == 0) {
        FREE(D_0016C314);
        FREE(D_00161AB0);
        (*(void (**)(void))0x101444)();
        (*(void (**)(void))0x100654)();
        FREE(D_00161AFC);
        FREE(D_00161AF4);
    }
    FREE(D_0016C310);
    FREE(D_0016C318);
    if (D_00161878 != 0) {
        FREE(D_00161878);
    }
    (*(void (**)(s32))0x100A3C)(0);
    (*(void (**)(s32))0x10099C)(0);
    NO_TAIL_CALL();
}

/* Reads a decimal number from the battle configuration text, and with
 * `skip` 1 the rest of its line. */
s32 func_00109890(char **cursor, s32 skip) {
    s32 value = 0;
    u32 zero;

    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while ((u8)(**cursor - '0') < 10) {
        zero = '0';
        value *= 10;
        value = value - zero + **cursor;
        (*cursor)++;
    }
    if (skip == 1) {
        while (**cursor != '\n') {
            ++*cursor;
        }
        ++*cursor;
    }
    return value;
}
