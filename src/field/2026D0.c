#include "common.h"

/* sections of the map data block (docs/map-loading.md) */

typedef struct {
    u16 id;
    s16 motion;
    f32 values[7];
    f32 points[6][3];
} MapRecord68;

typedef struct {
    u16 a[32];
    u16 b[32];
    u16 c[32];
} MapRecordC0;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} Triple;

typedef struct {
    u16 pad0;
    s16 unk2;
    s16 unk4;
    Triple entries[32];
} Slot;

extern 
extern 

void ChrTenantAreaSetUsed(s32);
extern MapRecord68 *ChrTenantAreaGet(s32);

void ChrTenantAreaLoad(MapRecord68 *records, s32 count) {
    s32 i;

    ChrTenantAreaSetUsed(count);
    for (i = 0; i < count; i++) {
        MapRecord68 *from = &records[i];
        MapRecord68 *to = ChrTenantAreaGet(i);
        s32 j;
        s32 k;

        to->id = from->id;
        if (from->motion == 0) {
            to->motion = 0;
        } else {
            to->motion = from->motion + 1;
        }
        to->values[0] = from->values[0];
        to->values[1] = from->values[1];
        to->values[2] = from->values[2];
        to->values[3] = from->values[3];
        to->values[4] = from->values[4];
        to->values[5] = from->values[5];
        to->values[6] = from->values[6];
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 3; k++) {
                to->points[j][k] = from->points[j][k];
            }
        }
    }
}

void ChrTenantTrackSetCount(s32);
extern Slot *ChrTenantTrackGet(s32);

void ChrTenantTrackLoad(MapRecordC0 *records, s32 count) {
    s32 i;

    ChrTenantTrackSetCount(count);
    for (i = 0; i < count; i++) {
        MapRecordC0 *from = &records[i];
        Slot *to = ChrTenantTrackGet(i);
        s32 j;

        if (to == NULL) {
            break;
        }
        to->unk2 = 0;
        to->unk4 = 0;
        for (j = 0; j < 32; j++) {
            to->entries[j].a = from->a[j];
            to->entries[j].b = from->b[j];
            to->entries[j].c = from->c[j];
        }
    }
}
