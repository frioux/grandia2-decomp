#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 owner;
    u8 pad18[0x30];
} E;
extern E dbgMenus[];

void func_00293470(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgMenus[i].owner = 0;
    }
}
