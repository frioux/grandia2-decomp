/* Loading the map's condition-and-command objects. */
#include "common.h"

/* sections of the map data block (docs/map-loading.md) */
typedef struct {
    u16 id;
    u16 unk2;
    u16 unk4;
    u16 values[7];
    u16 first[32];
    u16 second[32];
} MapRecord94;

typedef struct {
    u16 a;
    u16 b;
} Pair;

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 id;
    u16 pad4;
    u16 unk6;
    u16 unk8;
    u16 values[7];
    Pair pairs[32];
} Slot;

extern Slot *OccsGet(s32);
extern void OccsSetCount(s32);

void OccsLoad(MapRecord94 *records, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MapRecord94 *from = &records[i];
        Slot *to = OccsGet(i);
        s32 j;

        to->unk0 = 0;
        to->id = from->id;
        to->unk8 = from->unk2;
        to->unk6 = from->unk4;
        for (j = 0; j < 7; j++) {
            to->values[j] = from->values[j];
        }
        for (j = 0; j < 32; j++) {
            to->pairs[j].a = from->first[j];
            to->pairs[j].b = from->second[j];
        }
    }
    OccsSetCount(i);
}
