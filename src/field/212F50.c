#include "common.h"

extern s32 func_00213B38();
extern void func_00213B48();

void func_00212F50(void *arg0) {
    if (func_00213B38() != 1) {
        if (!(*(s32 *)((u8 *)(arg0) + 0xC) & 2)) {
            func_00213B48();
        }
    }
}
