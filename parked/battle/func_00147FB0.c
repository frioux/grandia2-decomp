/* Parked: score about 1100. Results screen text; register allocation differs. */
#include "common.h"
#include "battle.h"

typedef struct {
    u8 name[0x50];
} Item147FB0;

typedef struct {
    s32 unk0;
    s32 item;
} Drop147FB0;

typedef struct {
    u8 pad0[0x10];
    Drop147FB0 drops[8];
} Results147FB0;

typedef struct {
    u8 pad0[0xD4];
    u8 lines[13][0xC];
    u8 *cursor;
    s32 count;
} Screen147FB0;

extern Screen147FB0 *D_001708FC;
extern Item147FB0 *gItems;
extern Results147FB0 D_00165680;
extern u8 D_0016AB40[5][0x12];
extern void TextRender(void *, s32, s32);

#define mAlloc (*(void *(**)(s32))0x1017A8)

/* Draws the text of the results screen into textures. */
void func_00147FB0(void) {
    s32 header[16];
    Screen147FB0 *screen = D_001708FC;
    void *image;
    u8 *line;
    s32 i;

    i = 13;
    line = screen->lines[0];
    image = mAlloc(0x4000);
    *(s32 *)image = 0;
    (*(void (**)(s32 *, void *, s32, s32, s32))0x100A18)(header, image, 0x8902, 0x100, 0x20);
    screen->cursor = line;
    screen->count = 13;
    for (; i > 0; i--) {
        (*(void (**)(u8 *, s32 *, s32, f32))0x100A20)(line, header, i + 0x120, 4.0f);
        line += 0xC;
    }
    (*(void (**)(u8 **))0x10077C)(&screen->cursor);
    mAllocFree(image);
    (*(void (**)(u8 **))0x100A14)(&screen->cursor);
    for (i = 0; i < 8 && D_00165680.drops[i].unk0 != 0; i++) {
        TextRender(&gItems[D_00165680.drops[i].item], i, 0x112);
    }
    for (i = 0; i < 5; i++) {
        TextRender(D_0016AB40[i], i + 8, 0x112);
    }
}
