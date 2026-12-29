/* Loading the map's condition-and-command objects. */
#include "common.h"
#include "field_occs.h"

/* an Occs object as the map's data has it (docs/map-loading.md) */
typedef struct {
    u16 id;
    u16 areaId;
    u16 flags;
    u16 cond[7];    /* an OccCond */
    u16 ops[32];
    u16 args[32];
} MapOccsRecord;

/* fills the Occs objects from the map's records */
void OccsLoad(MapOccsRecord *records, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MapOccsRecord *from = &records[i];
        OccsEntry *to = OccsGet(i);
        s32 j;

        to->state = OCCS_STATE_ASLEEP;
        to->id = from->id;
        to->areaId = from->areaId;
        to->flags = from->flags;
        for (j = 0; j < 7; j++) {
            ((u16 *)&to->cond)[j] = from->cond[j];
        }
        for (j = 0; j < 32; j++) {
            to->cmds[j].op = from->ops[j];
            to->cmds[j].arg = from->args[j];
        }
    }
    OccsSetCount(i);
}
