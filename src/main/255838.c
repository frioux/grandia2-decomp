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
extern W *D_002E6AE0;
extern void *memcpy(void *, const void *, unsigned int);

void func_00255838(S *s) {
    memcpy(D_002E6AE0->table + 0x10, s->names, s->count * 0x2C);
}
