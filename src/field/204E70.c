#include "common.h"

extern char D_00244A10[];

void SaveFileName(u8 value, char *out) {
    (*(void (**)(char *, char *, char *, s32))0x101998)(out, STR_00244A90, D_00244A10, value);
}
