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

/* Loads the partition tables of the archives the field uses. */
void func_001F9090(void) {
    char *buffer = FieldStaticAlloc32(0xC18);
    s32 offset = 0;
    s32 kind;
    s32 i;

    FieldGdFsChangeDirRetry(D_00244578);
    for (i = 0; (kind = D_00239380[i].kind) != 0; i++) {
        FieldAfsLoadPartitionRetry(kind, D_00239380[i].unk4, buffer + offset, D_00239380[i].unk8);
        offset += afsGetPartitionState(kind);
    }
}
