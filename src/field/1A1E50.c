#include "common.h"
#include "slots.h"
#pragma nosched

/* A loaded file's slot: `buffer` is set while it holds one. */
typedef struct {
    u8 pad0[8];
    s32 buffer;
} FileSlot;

extern FileSlot *D_002397B8;
extern FileSlot *D_002397C0;
extern FileSlot *D_002397C8;
extern FileSlot *gMenuTexList;
extern FileSlot *gMenuTextTexList;
extern FileSlot *gMenuHeadingTexList;
extern s32 D_00239890;

s32 FieldGetState(void);

#define fileFree (*(s32 (**)(FileSlot **))njReleaseTextureSlot)

#define FREE(slot)                              \
    if (slot->buffer != 0) {                    \
        if (fileFree(&slot) != -1) {            \
            slot->buffer = 0;                   \
        }                                       \
    }

/* Frees the files of the groups in `mask`. */
void func_001A1E50(s32 mask) {
    if (mask & 1) {
        FREE(gMenuTextTexList)
        if (!(mask & 0x80)) {
            FREE(gMenuHeadingTexList)
        }
    }
    if (mask & 2) {
        FREE(D_002397C0)
        FREE(D_002397C8)
    }
    if (mask & 4) {
        FREE(D_002397B8)
    }
    if (mask & 8) {
        FREE(gMenuTexList)
    }
    if (mask & 0x10) {
        FREE(D_002397C8)
    }
    if (FieldGetState() == 2) {
        func_002590A8(D_00239890, 0x200);
    }
}
