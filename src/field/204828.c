#include "common.h"

extern s32 func_00204868;
extern s32 func_00204968;

void func_00204828(void) {
    (*(s32 (**)(s32 *))0x10028C)(&func_00204868);
    (*(s32 (**)(s32 *))0x100298)(&func_00204968);
}
