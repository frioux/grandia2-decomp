/* Parked: score 2453. Popup set-up; frame and register use still far off. */
#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 time;
    u8 pad4[8];
    s32 arg;
    s32 owner;
    u8 lines[0x18];
    f32 count;
    u8 *cursor;
    f32 x;
    f32 y;
    u8 pad3C[8];
    f32 unk44;
    f32 unk48;
    u8 pad4C[0x14];
} Popup141518;

extern Popup141518 *btlCaption;
extern void *BattleAlloc(s32);

#define mAlloc (*(void *(**)(s32))memAllocSlot)

/* Makes the popup of an owner, or restarts it for a new one. */
void BtlCaptionShow(s32 owner, s32 arg) {
    s32 header[16];
    u8 *line;
    void *image;
    s32 i;

    if (btlCaption == NULL) {
        btlCaption = BattleAlloc(0x60);
        btlCaption->time = 0;
        btlCaption->arg = arg;
        btlCaption->x = 256.0f;
        btlCaption->owner = owner;
        btlCaption->y = 128.0f;
        btlCaption->unk48 = -2.0f;
        btlCaption->unk44 = 0.0f;
        image = mAlloc(0x4000);
        *(s32 *)image = 0;
        (*(s32 (**)(s32 *, void *, s32, s32, s32))njSetTextureInfoSlot)(header, image, 0x8902, 0x100, 0x20);
        btlCaption->cursor = btlCaption->lines;
        btlCaption->count = 2;
        line = btlCaption->lines;
        for (i = 2; i > 0; i--, line += 0xC) {
            (*(void (**)(u8 *, s32 *, s32, f32))njSetTextureNameSlot)(line, header, i + 0x120, 4.0f);
    }
        (*(void (**)(u8 **))njLoadTextureSlot)(&btlCaption->cursor);
        mAllocFree(image);
    } else if (btlCaption->owner != owner) {
        btlCaption->arg = arg;
        btlCaption->owner = owner;
        btlCaption->time = 0;
    }
}
