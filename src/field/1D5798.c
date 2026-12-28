#include "common.h"

typedef struct {
    s32 unk0;
    u8 *records; /* 0xC6 bytes each */
} Table1D5798;

extern Table1D5798 *D_00238C9C;

u8 *ChrTenantTrackGet(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x40) {
        return 0;
    }
    return D_00238C9C->records + i * 0xC6;
}
