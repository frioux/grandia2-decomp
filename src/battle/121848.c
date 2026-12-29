#include "common.h"

typedef struct {
    s32 flags;
    u8 pad4[0x28];
} Entry121848;

typedef struct {
    u8 pad0[0x48];
    Entry121848 entries[1];
} Work121848;

extern Work121848 btlLight;
extern s32 btlLightSlotCount[];

void EnvLightFree(s32 index) {
    if (index >= 0) {
        if (btlLight.entries[index].flags & 0x10000) {
            btlLightSlotCount[0]--;
            if (btlLightSlotCount[0] < 0) {
                btlLightSlotCount[0] = 0;
            }
        }
        btlLight.entries[index].flags = 0;
    }
}
