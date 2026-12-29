/* score 2096: the first search of the fog table is shaped differently. */
#include "common.h"

extern f32 D_0040C050[];
extern f32 D_002E7170;
extern f32 D_002E7174;
extern s32 D_002E716C;
extern void func_002610E8(void *, s32);

void func_0025CCC8(f32 *table) {
    u64 packet[4];
    s32 start = 0x400;
    s32 end = 0x400;
    s32 i;
    {
        f32 *out = D_0040C050;
        for (i = 0x7F; i >= 0x400; i--) {
            *(out++) = *(table++);
        }
    }
    for (i = 0x400; i < 0x80; i++) {
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
    }
    i = 0x400;
    while (i < 0x80) {
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
        i++;
    }
    for (i = 0x400; !(D_0040C050[i] > 0.0f);) {
        if ((++i) >= 0x80) {
            break;
        }
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
    }
    if (i != 0x80) {
        for (; i < 0x80; i++) {
            if (D_0040C050[i] <= 0.0f) {
                end = i;
                break;
            }
        }
        if ((i == 0x80) && (start < 0x7F)) {
            do {
                i = 0x7F;
            }
            while (0);
            while (D_0040C050[i] == D_0040C050[0x7F]) {
                i--;
                if (i <= start) {
                    goto done;
                }
            }
            do {
            }
            while (0);
            end = i + 1;
        }
    }
    done:
    if ((end == 0x400) && (start == 0x400)) {
        D_002E7170 = 0.0f;
        D_002E7174 = 0.0f;
    } else {
        do {
            if (D_0040C050[end] == 0.0f) {
                end--;
            }
        }
        while (0);
        D_002E7170 = end * 511.9921875f;
        D_002E7174 = start * 511.9921875f;
    }
    packet[0x400] = 0x1000000000008001UL;
    packet[1] = 0xE;
    packet[3] = 0x3D;
    ((u32 *) packet)[4] = D_002E716C;
    func_002610E8(packet, 2);
}
