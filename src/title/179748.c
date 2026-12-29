#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item179748;
typedef struct  {
    u8 unk0[0x2C];
} Tex179748;
typedef struct  {
    Item179748 *items;
    s32 count;
} List179748;
extern s16 *gArchiveDirectory;
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;
extern List179748 titleScreenTexList;
extern Item179748 titleScreenTexNames[];
extern u8 *gFontGlyphs;
extern u8 *gFontCodeTable;
extern u8 *gFontMargins;
extern s32 gFontCodeCount;
extern char D_0018CB88[];
extern char D_0018CB90[];
extern s32 ArchiveOpen();
extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry(s32, s32);
extern s32 TitleAfsReadStart(s32, s32, void *);
extern s32 TitleAfsGetState();
extern s32 TitleGdFsChangeDirRetry();
extern u8 *TitleHeapAlloc(s32);
extern void TitleHeapFree();

void TitleLoadResources(void) {
    u8 unused[0x20];
    u8 *buf[2];
    Tex179748 tex[2];
    long i;
    s32 file;
    s64 sectors;
    njWaitVSync();
    gArchiveDirectory = TitleHeapAlloc(0xD4);
    (*((void (**)(u8 *, s32, s32)) memsetSlot))(gArchiveDirectory, 0, 0xD4);
    gArchiveNextPartition = 0xA0;
    gArchiveDirectorySize = 0;
    TitleGdFsChangeDirRetry(D_0018CB88);
    TitleGdFsChangeDirRetry(D_0018CB90);
    ArchiveOpen(STR_0018CB98, 0xF);
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;

        file = TitleAfsOpenRetry(0xA0, i + 0xC);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        buf[i] = TitleHeapAlloc(sectors * 2048);
        (*((void (**)(u8 *, s32, s32)) memsetSlot))(buf[i], 0, sectors * 2048);
        TitleAfsReadStart(file, (s32) sectors, buf[i]);
        do {
            njWaitVSync();
        }
        while (TitleAfsGetState(file) != 3);
        (*((void (**)(s32)) afsCloseSlot))(file);
        p = buf[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex179748 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, (i) ? (flags) : (flags | 0x8000), w, h);
        (*((void (**)(Item179748 *, Tex179748 *, s32, u32)) njSetTextureNameSlot))(&titleScreenTexNames[i], &tex[i], 0x89000010 + i, 0x40800000);
    }
    titleScreenTexList.items = titleScreenTexNames;
    titleScreenTexList.count = i;
    TitleLoadTexture(&titleScreenTexList);
    (*((s32 (**)(List179748 *)) njSetTextureSlot))(&titleScreenTexList);
    njSetTextureNum(0);
    for (i = 0; i < 2; i++) {
        TitleHeapFree(buf[i]);
    }
    for (i = 0; i < 3; i++) {
        if (i == 2) {
            file = TitleAfsOpenRetry(0xA0, 0xE);
        } else {
            file = TitleAfsOpenRetry(0xA0, i);
        }
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        switch (i) {
            case 0:
                gFontGlyphs = TitleHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontGlyphs, 0, sectors * 2048);
                TitleAfsReadStart(file, (s32) sectors, gFontGlyphs);
                break;
            case 1:
                gFontCodeTable = TitleHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontCodeTable, 0, sectors * 2048);
                TitleAfsReadStart(file, (s32) sectors, gFontCodeTable);
                gFontCodeCount = sectors * 2048;
                break;
            case 2:
                gFontMargins = TitleHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontMargins, 0, sectors * 2048);
                TitleAfsReadStart(file, (s32) sectors, gFontMargins);
                break;
        }
        do {
            njWaitVSync();
        }
        while (TitleAfsGetState(file) != 3);
        (*((void (**)(s32)) afsCloseSlot))(file);
    }
}
