#include "common.h"
#include "slots.h"
#pragma oldas


typedef struct {
    u32 *clut;
    u8 unk4[6];
    u16 width;
} Image17B450;

extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart(s32, s32, u8 *);
extern s32 TitleAfsGetState();
extern u8 *TitleHeapAlloc(s32);
extern s32 TitleHeapFree();

void CardLoadPalettes(void) {
    u8 *buffers[2];
    Image17B450 image;
    s32 i;

    (*(s32 (**)(s32))njSetPaletteModeSlot)(6);
    for (i = 0; i < 2; i++) {
        s32 file = TitleAfsOpenRetry(0xA0, i + 2);
        s64 sectors = (*(s64 (**)(s32))afsGetSectorsSlot)(file);
        u8 *p;

        buffers[i] = TitleHeapAlloc(sectors * 2048);
        TitleAfsReadStart(file, sectors, buffers[i]);
        while (TitleAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        p = buffers[i];
        p += 0xE;
        image.width = *(u16 *)p;
        p += 2;
        image.clut = (u32 *)p;
        (*(void (**)(s32, s32, u32 *))njSetPaletteDataCurrentModeSlot)(i << 8, (s16)image.width, image.clut);
    }
    for (i = 0; i < 0x100; i++) {
        u32 c = image.clut[i];

        image.clut[i] = ((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00) + ((c & 0xFF) >> 2);
    }
    (*(void (**)(s32, s32, u32 *))njSetPaletteDataCurrentModeSlot)(0x200, (s16)image.width, image.clut);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000001, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000002, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000003, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000004, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000005, 0x10);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000006, 0);
    for (i = 0; i < 2; i++) {
        TitleHeapFree(buffers[i]);
    }
}
