/* Parked: score 145 (levers). */
#include "common.h"

typedef struct {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0x1BC];
    s32 stats[4];
    u8 unk218[0x3C];
} Actor;

extern Actor D_00162468[12];

f32 func_0015B598(s32 which) {
    f32 sum = 0.0f;
    s32 count = 0;
    s32 i;
    for (i = 0; i < 12; i++) {
        if (D_00162468[i].kind >= 0x40) {
            count++;
            if (which & 1) {
                sum += D_00162468[i].stats[0x85];
            }
            if (which & 2) {
                sum += D_00162468[i].stats[1];
            }
            if (which & 4) {
                sum += D_00162468[i].stats[2];
            }
            if (which & 8) {
                sum += D_00162468[i].stats[3];
            }
        }
    }
    if (count == 0) {
        return 0.0f;
    }
    return sum / count;
}
