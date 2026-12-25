/* PARKED at score 270: the disc keeps the record pointer in s1 and the slot
 * in s2 (here swapped). */
#include "common.h"

typedef struct {
    s32 kind;
    u8 pad4[0x38];
} Record;

extern Record *D_0023A390;
extern s32 D_0024683C;

void func_00205BD0(s32 id, s32 slot);

void func_001A93E8(void) {
    s32 i;
    s32 slot;
    Record *record;

    record = &D_0023A390[D_0024683C];
    for (i = D_0024683C, slot = 0; i < D_0024683C + 6; i++, record++, slot++) {
        switch (record->kind) {
        case 0:
            func_00205BD0(i, slot);
            break;
        case -0xFB:
            func_00205BD0(i + 0x3000, slot);
            break;
        case -0xBF:
            func_00205BD0(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            func_00205BD0(i + 0x4000, slot);
            break;
        default:
            func_00205BD0(i + 0x5000, slot);
            break;
        }
    }
}
