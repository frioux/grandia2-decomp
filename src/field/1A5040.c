#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 item[6];
    u8 pad4C[0x20];
} Member;

extern Member *D_0023A360;

void func_001A3FE0(s16 item, s32 row);

void func_001A5040(s32 member, s32 row) {
    Member *m = &D_0023A360[member];

    func_001A3FE0(m->item[0], row++);
    func_001A3FE0(m->item[1], row++);
    func_001A3FE0(m->item[2], row++);
    func_001A3FE0(m->item[3], row++);
    func_001A3FE0(m->item[4], row++);
    func_001A3FE0(m->item[5], row);
}
