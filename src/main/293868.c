#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 owner;
    u8 pad18[0x30];
} E;
extern E D_01144090[];
extern void func_002934A8(E *);

void func_00293868(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (D_01144090[i].owner == owner) {
            func_002934A8(&D_01144090[i]);
        }
    }
}
