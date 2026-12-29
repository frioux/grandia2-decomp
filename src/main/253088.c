#include "common.h"

typedef struct {
    u8 pad[4];
    u16 buttons;
    u8 pad2[0x1A];
} S;
extern void mcSyncWait(void);
extern s32 mcGetFileInfo(s32, s32, S *);

u16 mcGetFileSize(s32 a, s32 b) {
    S s;

    mcSyncWait();
    if (!mcGetFileInfo(a, b, &s)) {
        return s.buttons;
    }
    /* no value on failure */
}
