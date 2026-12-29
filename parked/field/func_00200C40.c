#pragma nosched
/* score 910. */
#include "common.h"

typedef struct {
    s16 kind;
    u8 data[0x3E];
} ActorRecord;

extern void FldPointLightSetCount(s32);
extern s32 FldPointLightGet(s32);
extern void FldPointLightAddRecord(s32, ActorRecord *);

void FldPointLightLoad(ActorRecord *records, s32 count) {
    ActorRecord *record;
    s32 limit = count < 0x21 ? count : 0x20;
    s32 empty = 0;
    s32 slot;
    s32 i;

    FldPointLightSetCount(limit + 3);
    slot = 3;
    if (records != NULL) {
        for (i = 0; i < limit; i++) {
            record = &records[i];
            if (record->kind == 0) {
                empty++;
            } else {
                FldPointLightAddRecord(FldPointLightGet(slot++), record);
            }
        }
        if (empty != 0) {
            for (i = 0; i < empty; i++) {
                FldPointLightAddRecord(FldPointLightGet(slot++), record);
            }
        }
    }
}
