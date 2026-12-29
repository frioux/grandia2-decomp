// Parked: score 1690. The sizes are extended differently and the loop registers follow from that.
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
extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart();
extern s32 TitleAfsGetState();
extern s32 TitleGdFsChangeDirRetry();
extern u8 *TitleHeapAlloc();
extern void TitleHeapFree();

void TitleLoadResources(void) {
    u8 unused[0x20];
    u8 *buf[2];
    Tex179748 tex[2];
    long i;
    njWaitVSync();
    gArchiveDirectory = TitleHeapAlloc(0xD4);
    (*((void (**)(u8 *, s32, s32)) memsetSlot))(gArchiveDirectory, 0, 0xD4);
    gArchiveNextPartition = 0xA0;
    gArchiveDirectorySize = 0;
    TitleGdFsChangeDirRetry(D_0018CB88);
    TitleGdFsChangeDirRetry(D_0018CB90, 0);
    ArchiveOpen(STR_0018CB98, 0xF);
    for (i = 0; i < 2; i++) {
        s32 file = TitleAfsOpenRetry(0xA0);
        long sectors = (*((long (**)(s32)) afsGetSectorsSlot))(file);
        long size = sectors << 11;
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;
        buf[i] = TitleHeapAlloc(size);
        (*((void (**)()) memsetSlot))(buf[i], 0, size, 0);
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
    (*((void (**)(List179748 *)) njSetTextureSlot))(&titleScreenTexList);
    (*((void (**)(s32)) njSetTextureNumSlot))(0);
    for (i = 0; i < 2; i++) {
        TitleHeapFree(buf[i]);
    }
    for (i = 0; i < 3; i++) {
        s32 file;
        long sectors;
        long size;
        file = TitleAfsOpenRetry(0xA0, (i == 2) ? (0xE) : ((s32) i));
        sectors = (*((long (**)(s32)) afsGetSectorsSlot))(file);
        size = sectors << 11;
        switch (i) {
            case 0:
                gFontGlyphs = TitleHeapAlloc(size);
                (*((void (**)()) memsetSlot))(gFontGlyphs, 0, size);
                TitleAfsReadStart(file, (s32) sectors, gFontGlyphs);
                break;
            case 1:
                gFontCodeTable = TitleHeapAlloc(size, 0, 0);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontCodeTable, 0, size);
                TitleAfsReadStart(file, (s32) sectors, gFontCodeTable);
                gFontCodeCount = size;
                break;
            case 2:
                gFontMargins = TitleHeapAlloc(size);
                (*((void (**)()) memsetSlot))(gFontMargins, 0, size);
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
