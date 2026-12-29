/* The memory card screen's palettes and textures, read from the archive. */
#include "common.h"
#include "slots.h"
#include "title_menu.h"
#pragma oldas

#define CARD_ARCHIVE 0xA0 /* the files of the screen */

extern NJS_TEXNAME titleCardTexNames[];
extern struct NJS_TEXLIST titleCardTexList;
extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart(s32, s32, u8 *);
extern s32 TitleAfsGetState();
extern u8 *TitleHeapAlloc(s32);
extern s32 TitleHeapFree();

/* what is taken from the palette file */
typedef struct {
    u32 *clut;
    u8 pad4[6];
    u16 entries;
} PaletteFile;

/* loads the two palettes, and makes a third at a quarter of the brightness */
void CardLoadPalettes(void) {
    u8 *buffers[2];
    PaletteFile image;
    s32 i;

    (*(s32 (**)(s32))njSetPaletteModeSlot)(6);
    for (i = 0; i < 2; i++) {
        s32 file = TitleAfsOpenRetry(CARD_ARCHIVE, i + 2);
        s64 sectors = (*(s64 (**)(s32))afsGetSectorsSlot)(file);
        u8 *p;

        buffers[i] = TitleHeapAlloc(sectors * 2048);
        TitleAfsReadStart(file, sectors, buffers[i]);
        while (TitleAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        p = buffers[i];
        p += 0xE;
        image.entries = *(u16 *)p;
        p += 2;
        image.clut = (u32 *)p;
        (*(void (**)(s32, s32, u32 *))njSetPaletteDataCurrentModeSlot)(i << 8, (s16)image.entries, image.clut);
    }
    for (i = 0; i < 0x100; i++) {
        u32 c = image.clut[i];

        image.clut[i] = ((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00) + ((c & 0xFF) >> 2);
    }
    (*(void (**)(s32, s32, u32 *))njSetPaletteDataCurrentModeSlot)(0x200, (s16)image.entries, image.clut);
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

/* loads the screen's seven textures */
void CardLoadTextures(void) {
    u8 *buffers[8];
    NJS_TEXINFO tex[8];
    s32 i;
    for (i = 0; i < 7; i++) {
        s32 file = TitleAfsOpenRetry(CARD_ARCHIVE, i + 4);
        s64 sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;
        buffers[i] = TitleHeapAlloc(sectors * 2048);
        TitleAfsReadStart(file, sectors, buffers[i]);
        while (TitleAfsGetState(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
        p = buffers[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        titleSetTextureInfo(&tex[i], p, flags | 0x8000, w, h);
        titleSetTextureName(&titleCardTexNames[i], &tex[i], 0x89000000 + i, TEXATTR_MEMORY);
    }
    titleCardTexList.textures = titleCardTexNames;
    titleCardTexList.nbTexture = 7;
    TitleLoadTexture(&titleCardTexList);
    for (i = 0; i < 7; i++) {
        TitleHeapFree(buffers[i]);
    }
}
