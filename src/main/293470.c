#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 owner;
    u8 pad18[0x30];
} E;
extern E D_01144090[];

void func_00293470(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        D_01144090[i].owner = 0;
    }
}
