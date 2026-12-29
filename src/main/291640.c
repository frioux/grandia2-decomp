#include "common.h"

typedef struct {
    s32 unk0;
    s32 used;
    u8 pad[0x38];
} E;
extern E dbgWidgets[];

void dbgWidgetsInit(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgWidgets[i].used = 0;
    }
}
