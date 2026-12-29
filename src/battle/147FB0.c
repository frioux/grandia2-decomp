/* The result screen's item and level-up lists. */
#include "common.h"

typedef struct  {
    u8 name[0x50];
} Item147FB0;
typedef struct  {
    s32 unk0;
    s32 item;
} Drop147FB0;
typedef struct  {
    u8 pad0[0x10];
    Drop147FB0 drops[8];
} Results147FB0;
typedef struct  {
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

void func_00147FB0(void) {
    s32 header[0xc];
    Screen147FB0 *screen = D_001708FC;
    void *image;
    u8 *line;
    s32 i;
    s32 j;
    line = screen->lines[0];
    image = ((void *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4000);
    *((s32 *) image) = 0;
    ((void (*)(s32 *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(header, image, 0x8902, 0x100, 0x20);
    screen->cursor = line;
    screen->count = 13;
    i = 13;
    for (; i > 0; i--, line += 0xC) {
        ((void (*)()) (*((s32 *) 0x100A20)))(line, header, i + 0x120, 0x40800000);
    }
    ((s32 (*)()) (*((s32 *) 0x10077C)))(&screen->cursor);
    ((void (**)(void *)) 0x101798)[0](image);
    ((s32 (*)(u8 **)) (*((s32 *) 0x100A14)))(&screen->cursor);
    for (j = 0; (j < 8) && (D_00165680.drops[j].unk0 != 0); j++) {
        /* matching quirk */
        do {
        }
        while (0);
        TextRender(&gItems[D_00165680.drops[j].item], j, 0x112);
    }
    for (j = 0; j < 5; j++) {
        TextRender(D_0016AB40[j], j + 8, 0x112);
    }
}
