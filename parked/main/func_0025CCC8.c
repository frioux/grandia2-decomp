/* score 5090: the first search of the fog table is shaped differently. */
#include "common.h"

extern f32 D_0040C050[];
extern f32 D_002E7170;
extern f32 D_002E7174;
extern s32 D_002E716C;
extern void func_002610E8(void *, s32);

/* Keep a copy of the fog table, work out where the fog starts and ends and send its colour. */
void func_0025CCC8(f32 *table) {
    u64 packet[4];
    s32 start = 0;
    s32 end = 0;
    s32 i;

    {
        f32 *out = D_0040C050;

        for (i = 0x7F; i >= 0; i--) {
            *out++ = *table++;
        }
    }
//{
    for (i = 0; i < 0x80; i++) {
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
    }
//|
    i = 0;
    do {
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
        i++;
    } while (i < 0x80);
//|
    for (i = 0; !(D_0040C050[i] > 0.0f);) {
        if (++i >= 0x80) {
            break;
        }
        if (D_0040C050[i] > 0.0f) {
            start = i;
            break;
        }
    }
//}
    if (i != 0x80) {
        for (; i < 0x80; i++) {
            if (D_0040C050[i] <= 0.0f) {
                end = i;
                break;
            }
        }
        if (i == 0x80 && start < 0x7F) {
            i = 0x7F;
            while (D_0040C050[i] == D_0040C050[0x7F]) {
                i--;
                if (i <= start) {
                    goto done;
                }
            }
            end = i + 1;
        }
    }
done:
    if (end == 0 && start == 0) {
        D_002E7170 = 0.0f;
        D_002E7174 = 0.0f;
    } else {
        if (D_0040C050[end] == 0.0f) {
            end--;
        }
        D_002E7170 = end * 511.9921875f;
        D_002E7174 = start * 511.9921875f;
    }
    packet[0] = 0x1000000000008001UL;
    packet[1] = 0xE;
    packet[3] = 0x3D;
    ((u32 *) packet)[4] = D_002E716C;
    func_002610E8(packet, 2);
}
