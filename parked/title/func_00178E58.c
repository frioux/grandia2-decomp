// Parked: score 90.
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad[0x50];
    s32 unk50;
} Entry178E58;

extern Entry178E58 *CardGetPort(s32);
extern s32 func_001852C8();

void TitlePrintDebugInfo(void) {
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 id;

    if (func_001852C8() & 1) {
        (*(s32 (**)(s32 *, s32 *))func_0025F2C8Slot)(&x, &y);
        (*(s32 (**)(s32, char *))njPrintCSlot)(0x140002, STR_0018CB30);
        (*(s32 (**)(s32, char *, s32))njPrintSlot)(0x140003, STR_0018CB40, x);
        (*(s32 (**)(s32, char *, s32))njPrintSlot)(0x140004, STR_0018CB50, y);
    }
    if (func_001852C8() & 2) {
        (*(s32 (**)(s32, char *))njPrintCSlot)(0x140002, STR_0018CB60);
        i = 0;
        do {
            n = CardGetPort(i)->unk50;
            id = (i + 3) | 0x140000;
            i++;
            (*(s32 (**)(s32, char *, s32))njPrintSlot)(id, STR_0018CB70, n);
        } while (i < 4);
    }
}
