#include "common.h"
#include "field_read.h"

extern short func_001F8288();
extern void func_001F8490();
extern s32 func_001FA328();

void func_00207D00(void) {
    (*(void (**)(void))0x100384)();
}

s32 func_00207D28(s32 arg0) {
    int new_var;
    new_var = 1;
    loop_1:
    if ((*((s32 (**)(s32)) 0x100300))(arg0) != 0) {
        if (func_001FA328() == new_var) {
            func_001F8288();
        }
        func_001F8490();
        goto loop_1;
    }
    return 0;
}

extern FieldReadTable *func_00208AE0(s32);

/* allocates the table of archive reads */
void func_00207D98(void) {
    FieldReadTable *table;
    s32 i;

    D_0023A3F4 = table = func_00208AE0(0x224);
    table->unk0 = 0x10;
    for (i = 0; i < 0x10; i++) {
        D_0023A3F4->slots[i].used = 0;
        D_0023A3F4->slots[i].id = 0;
    }
}
