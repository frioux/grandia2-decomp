#include "common.h"

struct ChrTenantTrack;

typedef struct ChrTenantOp {
    s16 op;
    s16 arg1;
    s16 arg2;
} ChrTenantOp;

typedef struct ChrTenantTrack {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    ChrTenantOp ops[32];
} ChrTenantTrack;

typedef struct ChrTenantTrackPool {
    s32 count;
    ChrTenantTrack *tracks;
} ChrTenantTrackPool;
extern ChrTenantTrackPool *D_00238C9C;
void func_001D57C8(s32 n) {
    if (n < 0x40) {
        D_00238C9C->count = n;
    } else {
        D_00238C9C->count = 0x40;
    }
}
