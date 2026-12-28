#include "common.h"

typedef struct  {
    s32 id;
    s32 other;
    u8 pad8[4];
    f32 speed;
    u8 pad10[0x38];
    s32 state;
    u8 pad4C[0x208];
} Unit0010D370;
extern Unit0010D370 D_00161B18[];
extern u32 D_00164EC8;

void func_0010D370(Unit0010D370 *unit, s32 mode, f32 speed) {
    s32 i;
    Unit0010D370 *other;
    u32 bit;
    if (mode == 7) {
        Unit0010D370 *p;
        for (p = D_00161B18, i = 11; i >= 0; i--, p++) {
            if (p->state > 0) {
                p->speed = speed;
            }
        }
    } else
        if (unit != 0) {
        for (other = D_00161B18, bit = 1; bit < 0x1000; other++, bit <<= 1) {
            if (D_00164EC8 & bit) {
                if (!(mode & 2)) {
                    continue;
                }
            } else
                if ((!(mode & 4)) || (other->id == unit->id)) {
                continue;
            }
  do { if (other->state > 0) { other->speed = speed; if (other->other != 0) { D_00161B18[other->other].speed = speed; } } } while (0);
        }
        if (mode & 1) {
            unit->speed = speed;
            if (unit->other != 0) {
                D_00161B18[unit->other].speed = speed;
            }
        }
    }
}
