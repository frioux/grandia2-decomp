#include "common.h"

void njSetFogDensity(void) {
}

extern f32 njFogTable[];
extern f32 D_002E7170;
extern f32 D_002E7174;
extern s32 njFogColor;
extern void vifDirectSend(void *, s32);

void njSetFogTable(f32 *table) {
    u64 packet[4];
    s32 start;
    s32 end;
    s32 i;
    s32 j;
    for (i = 0; i < 128; i++) {
        njFogTable[i] = table[i];
    }
    start = 0;
    end = 0;
    for (i = 0; i < 128; i++) {
        if (njFogTable[i] > 0.0f) {
            start = i;
            break;
        }
    }
    if (i != 128) {
        for (j = i; j < 128; j++) {
            if (njFogTable[j] <= 0.0f) {
                end = j;
                break;
            }
        }
        if (j == 128) {
            for (j = 127; j > start; j--) {
                if (njFogTable[j] != njFogTable[127]) {
                    end = j + 1;
                    break;
                }
            }
        }
    }
    if (end == 0 && start == 0) {
        D_002E7170 = 0.0f;
        D_002E7174 = 0.0f;
    } else {
        if (njFogTable[end] == 0.0f) {
            end--;
        }
        D_002E7170 = end * 511.9921875f;
        D_002E7174 = start * 511.9921875f;
    }
    packet[0] = 0x1000000000008001UL;
    packet[1] = 0xE;
    packet[3] = 0x3D;
    ((u32 *) packet)[4] = njFogColor;
    vifDirectSend(packet, 2);
}
