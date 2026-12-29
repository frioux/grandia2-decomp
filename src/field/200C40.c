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
    s32 empty = 0;
    s32 i = 0;
    s32 slot;

    if (count > 0x20) {
        count = 0x20;
    }
    FldPointLightSetCount(count + 3);
    if (records == NULL) {
        return;
    }
    slot = 3;
    for (i = 0; i < count; i++) {
        record = &records[i];
        if (record->kind == 0) {
            empty++;
        } else {
            FldPointLightAddRecord(FldPointLightGet(slot), record);
            slot++;
        }
    }
    if (empty != 0) {
        for (i = 0; i < empty; i++) {
            FldPointLightAddRecord(FldPointLightGet(slot), record);
            slot++;
        }
    }
}
