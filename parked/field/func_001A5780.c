#include "common.h"

/* PARKED at score 10: the table pointer is loaded into v0 on the disc (here a3). */

typedef struct {
    u8 pad0[0x4D];
    s8 kind[6];
    s8 value[6];
    u8 pad59[0x13];
} Member;

extern Member *D_0023A360;

void func_001A5318(s32 kind, s32 value, s32 row);

void func_001A5780(s32 member, s32 row, s32 count) {
    s32 i;
    Member *m = &D_0023A360[member];

    for (i = 0; i < count; i++) {
        func_001A5318(m->kind[i], m->value[i], row++);
    }
}
