#include "common.h"

typedef struct {
    s32 unk0;
    s32 owner;
    u8 pad[0x38];
} E;
extern E dbgWidgets[];
extern void func_00291678(E *);

void func_00291E78(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].owner == owner) {
            func_00291678(&dbgWidgets[i]);
        }
    }
}
