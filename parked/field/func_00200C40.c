#include "common.h"

typedef struct {
    s16 kind;
    u8 data[0x3E];
} ActorRecord;

extern void func_0021A470(s32);
extern s32 func_0021A488(s32);
extern void func_00200968(s32, ActorRecord *);

void func_00200C40(ActorRecord *records, s32 count) {
    ActorRecord *record;
    s32 limit = count < 0x21 ? count : 0x20;
    s32 empty = 0;
    s32 slot;
    s32 i;

    func_0021A470(limit + 3);
    slot = 3;
    if (records != NULL) {
        for (i = 0; i < limit; i++) {
            record = &records[i];
            if (record->kind == 0) {
                empty++;
            } else {
                func_00200968(func_0021A488(slot++), record);
            }
        }
        if (empty != 0) {
//{
            for (i = empty; i > 0; i--) {
//|
            for (i = 0; i < empty; i++) {
//}
                func_00200968(func_0021A488(slot++), record);
            }
        }
    }
}
