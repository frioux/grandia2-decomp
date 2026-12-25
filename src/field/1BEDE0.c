#include "common.h"

typedef struct {
    u8 unk0[0x10];
} Clock;
extern Clock D_0023A3C8;
extern s32 D_00246AC4;

void func_001BEDE0(void) {
    Clock now;
    s32 end;
    s32 start;

    (*(void (**)(Clock *))0x1017D4)(&now);
    (*(void (**)(Clock *, s32 *))0x1017C8)(&now, &end);
    (*(void (**)(Clock *, s32 *))0x1017C8)(&D_0023A3C8, &start);
    D_00246AC4 = end - start;
}
