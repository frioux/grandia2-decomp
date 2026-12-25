#include "common.h"

typedef struct {
    s32 kind;
    u8 pad4[0x38];
} Record;

extern Record *D_0018BA80;
extern s32 D_0018EF9C;

void func_0017AAD8(s32 id, s32 slot);

void func_0017C9F0(void) {
    Record *record;
    s32 slot;
    s32 i;

    record = D_0018BA80;
    record += D_0018EF9C;
    for (i = D_0018EF9C, slot = 0; i < D_0018EF9C + 6; i++, record++, slot++) {
        switch (record->kind) {
        case 0:
            func_0017AAD8(i, slot);
            break;
        case -0xFB:
            func_0017AAD8(i + 0x3000, slot);
            break;
        case -0xBF:
            func_0017AAD8(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            func_0017AAD8(i + 0x4000, slot);
            break;
        default:
            func_0017AAD8(i + 0x5000, slot);
            break;
        }
    }
}
