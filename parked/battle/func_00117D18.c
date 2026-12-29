/* Parked: score 650. The constants of the opcode tests are hoisted here. */
#include "common.h"

void ModelPlistScrollUv(u16 *cmd, s16 du, s16 dv) {
    u16 word;
    s32 op;
    s16 *p;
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
                    p = (s16 *)cmd + 3;
                    flags = (((s16 *)cmd)[2] & 0xC000) >> 14;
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
                    *p += du;
                    p++;
                    *p += dv;
                    p += 2;
                    *p += du;
                    p++;
                    *p += dv;
                    p++;
                    while (count > 0) {
                        p++;
                        count--;
                        *p += du;
                        p++;
                        *p += dv;
                        p++;
                        p += flags;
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
