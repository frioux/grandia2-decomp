#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x10];
} Clock;
extern Clock D_0023A3C8;
extern s32 D_00246AC4;

void func_001BEDE0(void) {
    Clock now;
    s32 end;
    s32 start;

    (*(void (**)(Clock *))func_0025F480Slot)(&now);
    func_0025F300(&now, &end);
    func_0025F300(&D_0023A3C8, &start);
    D_00246AC4 = end - start;
}
