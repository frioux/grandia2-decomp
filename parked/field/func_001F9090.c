/* not yet matching. */
#include "common.h"
#include "slots.h"

typedef struct {
    s8 kind;
    s32 unk4;
    u16 unk8;
} Entry;

extern Entry D_00239380[];
extern char D_00244578[];
extern char *FieldStaticAlloc32(s32);
extern void FieldGdFsChangeDirRetry(char *);
extern void FieldAfsLoadPartitionRetry(s32, s32, char *, u16);

void func_001F9090(void) {
    s32 offset;
    char *buffer;
    Entry *entry;

//P
    buffer = FieldStaticAlloc32(0xC18);
    offset = 0;
//E
    FieldGdFsChangeDirRetry(D_00244578);
    {
        s32 kind;

        entry = D_00239380;
        while ((kind = entry->kind) != 0) {
            FieldAfsLoadPartitionRetry(kind, entry->unk4, buffer + offset, entry->unk8);
            entry++;
            offset += afsGetPartitionState(kind);
        }
    }
}
