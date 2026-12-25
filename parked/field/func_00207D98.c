/* near: the disc keeps the upper half of the table pointer's address across the call. */
#include "common.h"
#include "field_read.h"

extern FieldReadTable *func_00208AE0(s32);

void func_00207D98(void) {
    FieldReadTable *table = func_00208AE0(0x224);
    s32 i;

    D_0023A3F4 = table;
    table->unk0 = 0x10;
    for (i = 0; i < 0x10; i++) {
        D_0023A3F4->slots[i].used = 0;
        D_0023A3F4->slots[i].id = 0;
    }
}
