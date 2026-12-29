#include "common.h"

typedef struct {
    s32 count;
    u8 *entries;
} EntryTable;

extern EntryTable *D_0023B2C0;
extern EntryTable *D_0023B2C4;
extern u8 *D_0023B2C8[2];

/* empties both tables and gives back their memory */
void func_00228760(void) {
    D_0023B2C0->count = 0;
    D_0023B2C8[1] = D_0023B2C8[0];
    D_0023B2C4->count = 0;
}
