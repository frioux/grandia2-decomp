#include "common.h"

typedef struct {
    s32 unk0;
    s32 used;
    u8 pad[0x18];
    s32 flags;
    u8 pad24[0x1C];
} E;
extern E dbgWidgets[];

s32 dbgWidgetsBusy(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].used != 0 && (dbgWidgets[i].flags & 0x80)) {
            return 1;
        }
    }
    return 0;
}
