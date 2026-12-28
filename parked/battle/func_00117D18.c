/* Parked: score 1165. */
#include "common.h"

void func_00117D18(u16 *cmd, s16 du, s16 dv) {
    u16 word;
    s32 op;
    u16 *p;
    s16 count;
    s32 strips;
    s32 flags;
    while (1) {
        word = *cmd;
        op = word & 0xFF;
        if (op < 8) {
            cmd += 1;
        } else
            if (op < 16) {
            cmd += 2;
        } else
            if (op == 0xFF) {
            break;
        } else {
            switch (op) {
                case 0x42:
                    du <<= 2;
                    dv <<= 2;
                case 0x41:
                    *cmd = word | 0x8000;
                    p = cmd + 3;
                    flags = ((s16) (cmd[2] & 0xC000)) >> 14;
                    count = p[2];
                    if (count > 0x1000) {
                    du -= 0x1000;
                } else
                    if (count < (-0x1000)) {
                    du += 0x1000;
                }
                    if (((s16) p[3]) > 0x1000) {
                    dv -= 0x1000;
                } else
                    if (((s16) p[3]) < (-0x1000)) {
                    dv += 0x1000;
                }
                    strips = cmd[2] & 0x3FFF;
                    cmd++;
                    for (; strips > 0; strips--) {
                    count = *p;
                    if (count < 0) {
                        count = -count;
                    }
                    p += 2;
                    count -= 2;
                    p[0] += du;
                    do {
                    }
                    while (0);
                    p[1] += dv;
                    p += 3;
                    p[0] += du;
                    do {
                        p[1] += dv;
                    }
                    while (0);
                    p += 2;
                    while (count > 0) {
                        p += 1;
                        count--;
                        p[0] += du;
                        do {
                        }
                        while (0);
                        p[1] += dv;
                        p += 2;
                        p += flags * 1;
                    }
                }
                    break;
                default:
                    cmd++;
                    break;
            }
            cmd += (*((s16 *) cmd)) + 1;
        }
    }
}
