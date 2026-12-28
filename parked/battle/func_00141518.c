/* Parked: score 2518. Popup set-up; frame and register use still far off. */
#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 time;
    u8 pad4[8];
    s32 arg;
    s32 owner;
    u8 lines[0x18];
    u8 *cursor;
    s32 count;
    f32 x;
    f32 y;
    u8 pad3C[8];
    f32 unk44;
    f32 unk48;
    u8 pad4C[0x14];
} Popup141518;

extern Popup141518 *D_001703F8;
extern void *func_0010F410(s32);

#define mAlloc (*(void *(**)(s32))memAllocSlot)

/* Makes the popup of an owner, or restarts it for a new one. */
void func_00141518(s32 owner, s32 arg) {
    s32 header[16];
    u8 *line;
    void *image;
    s32 i;

    if (D_001703F8 == NULL) {
        D_001703F8 = func_0010F410(0x60);
        D_001703F8->time = 0;
        D_001703F8->arg = arg;
        D_001703F8->owner = owner;
        D_001703F8->x = 256.0f;
        D_001703F8->y = 128.0f;
        D_001703F8->unk48 = -2.0f;
        D_001703F8->unk44 = 0.0f;
        image = mAlloc(0x4000);
        *(s32 *)image = 0;
        (*(void (**)(s32 *, void *, s32, s32, s32))njSetTextureInfoSlot)(header, image, 0x8902, 0x100, 0x20);
        D_001703F8->cursor = D_001703F8->lines;
        D_001703F8->count = 2;
        line = D_001703F8->lines;
        for (i = 2; i > 0; i--) {
            (*(void (**)(u8 *, s32 *, s32, f32))njSetTextureNameSlot)(line, header, i + 0x120, 4.0f);
            line += 0xC;
        }
        (*(void (**)(u8 **))njLoadTextureSlot)(&D_001703F8->cursor);
        mAllocFree(image);
    } else if (D_001703F8->owner != owner) {
        D_001703F8->arg = arg;
        D_001703F8->owner = owner;
        D_001703F8->time = 0;
    }
}
