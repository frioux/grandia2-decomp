#include "common.h"
#include "field_read.h"
#include "slots.h"

extern short func_001F8288();
extern void func_001F8490();
extern s32 func_001FA328();

void func_00207D00(void) {
    gdFsOpen();
}

s32 func_00207D28(s32 arg0) {
    int new_var;
    new_var = 1;
    loop_1:
    if ((*((s32 (**)(s32)) func_00254CD0Slot))(arg0) != 0) {
        if (func_001FA328() == new_var) {
            func_001F8288();
        }
        func_001F8490();
        goto loop_1;
    }
    return 0;
}

extern FieldReadTable *FieldStaticAlloc32(s32);

/* allocates the table of archive reads */
void func_00207D98(void) {
    FieldReadTable *table;
    s32 i;

    D_0023A3F4 = table = FieldStaticAlloc32(0x224);
    table->unk0 = 0x10;
    for (i = 0; i < 0x10; i++) {
        D_0023A3F4->slots[i].used = 0;
        D_0023A3F4->slots[i].id = 0;
    }
}

typedef struct {
    u8 count;
    s32 items[1];
} Queue;
extern Queue D_0023A3F8;
extern s32 D_002480C8;

/* takes the first entry off the queue; the pointer is to a copy of it */
s32 *func_00207E00(void) {
    u16 count = D_0023A3F8.count;
    u8 left = count;
    s32 i;

    if (left == 0) {
        return NULL;
    }
    D_0023A3F8.count = count + 0xFF;
    D_002480C8 = D_0023A3F8.items[0];
    left = count;
    for (i = 0; i < left; i++) {
        D_0023A3F8.items[i] = D_0023A3F8.items[i + 1];
    }
    return &D_002480C8;
}
