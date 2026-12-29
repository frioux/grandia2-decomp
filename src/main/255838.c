#include "common.h"

typedef struct {
    s32 unk0;
    s32 count;
    s32 unk8[2];
    u8 names[1];
} S;
typedef struct {
    s32 unk0[4];
    u8 *table;
} W;
extern W *gdFsWork;
extern void *memcpy(void *, const void *, unsigned int);

void gdFsSetDir(S *s) {
    memcpy(gdFsWork->table + 0x10, s->names, s->count * 0x2C);
}
