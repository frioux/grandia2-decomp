#include "common.h"

typedef struct {
    s32 flags;
    u8 pad4[0x28];
} Entry121848;

typedef struct {
    u8 pad0[0x48];
    Entry121848 entries[1];
} Work121848;

extern Work121848 D_00164B50;
extern s32 D_0016D74C[];

void func_00121848(s32 index) {
    if (index >= 0) {
        if (D_00164B50.entries[index].flags & 0x10000) {
            D_0016D74C[0]--;
            if (D_0016D74C[0] < 0) {
                D_0016D74C[0] = 0;
            }
        }
        D_00164B50.entries[index].flags = 0;
    }
}
