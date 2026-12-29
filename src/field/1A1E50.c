#include "common.h"
#include "slots.h"
#pragma nosched

/* A loaded file's slot: `buffer` is set while it holds one. */
typedef struct {
    u8 pad0[8];
    s32 buffer;
} FileSlot;

extern FileSlot *msgFaceTexList;
extern FileSlot *gMsgTexList;
extern FileSlot *gTextTexList;
extern FileSlot *gMenuTexList;
extern FileSlot *gMenuTextTexList;
extern FileSlot *gMenuHeadingTexList;
extern s32 gFieldTexList;

s32 FieldGetState(void);

#define fileFree (*(s32 (**)(FileSlot **))njReleaseTextureSlot)

#define FREE(slot)                              \
    if (slot->buffer != 0) {                    \
        if (fileFree(&slot) != -1) {            \
            slot->buffer = 0;                   \
        }                                       \
    }

/* Frees the files of the groups in `mask`. */
void MenuFreeTextures(s32 mask) {
    if (mask & 1) {
        FREE(gMenuTextTexList)
        if (!(mask & 0x80)) {
            FREE(gMenuHeadingTexList)
        }
    }
    if (mask & 2) {
        FREE(gMsgTexList)
        FREE(gTextTexList)
    }
    if (mask & 4) {
        FREE(msgFaceTexList)
    }
    if (mask & 8) {
        FREE(gMenuTexList)
    }
    if (mask & 0x10) {
        FREE(gTextTexList)
    }
    if (FieldGetState() == 2) {
        njGarbageTexture(gFieldTexList, 0x200);
    }
}
