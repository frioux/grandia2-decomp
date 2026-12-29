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
extern ChrTenantTrackPool *chrTenantTracks;
void ChrTenantTrackSetCount(s32 n) {
    if (n < 0x40) {
        chrTenantTracks->count = n;
    } else {
        chrTenantTracks->count = 0x40;
    }
}
