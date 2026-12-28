#include "common.h"
#include "slots.h"

extern char D_00244A10[];

void func_00204E70(u8 value, char *out) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(out, STR_00244A90, D_00244A10, value);
}
