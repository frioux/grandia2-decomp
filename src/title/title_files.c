/*
 * The title program's files: the directories it reads, the archive of its
 * textures and fonts, and its sound effect call.
 */
#include "common.h"
#include "slots.h"
#include "title_menu.h"

#define TITLE_ARCHIVE 0xA0 /* the partition of the screen's files */

/* the two directory tables gdFs fills */
typedef struct {
    u8 *ini;
    u8 *data;
} Pair;
extern u8 *gTitleDirectoryBuffer;
extern Pair gTitleDirectoryRecords;
extern s32 gTitleIniDirectory;
extern s32 gTitleDataDirectory;
extern s16 *gArchiveDirectory;
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;
extern struct NJS_TEXLIST titleScreenTexList;
extern NJS_TEXNAME titleScreenTexNames[];
extern u8 *gFontGlyphs;
extern u8 *gFontCodeTable;
extern u8 *gFontMargins;
extern s32 gFontCodeCount;
extern char gTitleRootDirName[]; /* directory names */
extern char gTitleDataDirName[];
extern char gTitleIniDirPrintFormat[];

extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry(s32, s32);
extern s32 TitleAfsReadStart(s32, s32, void *);
extern s32 TitleAfsGetState();
extern s32 TitleGdFsChangeDirRetry();
extern u8 *TitleHeapAlloc(s32);
extern void TitleHeapFree();
extern s32 SoundPlayOnce(s16);
extern s32 SoundPlay(s32, s16);

#define Open (*(s32 (**)(u8 *, s32))gdFsCreateDirhnSlot)
#define Print (*(void (**)(char *, s32))gdFsLoadDirSlot)

/* loads the directory of one more archive; returns its partition number */
s32 ArchiveOpen(s32 name, s32 files) {
    s32 size;
    s32 partition;

    afsLoadPartition(gArchiveNextPartition, name, (s32)gArchiveDirectory + gArchiveDirectorySize, files);
    size = gArchiveDirectorySize + afsGetPartitionState(gArchiveNextPartition);
    partition = gArchiveNextPartition;
    gArchiveNextPartition = partition + 1;
    gArchiveDirectorySize = size;
    return partition;
}

/* loads the textures and the font */
void TitleLoadResources(void) {
    u8 unused[0x20];
    u8 *buf[2];
    NJS_TEXINFO tex[2];
    long i;
    s32 file;
    s64 sectors;
    njWaitVSync();
    gArchiveDirectory = TitleHeapAlloc(0xD4);
    (*((void (**)(u8 *, s32, s32)) memsetSlot))(gArchiveDirectory, 0, 0xD4);
    gArchiveNextPartition = TITLE_ARCHIVE;
    gArchiveDirectorySize = 0;
    TitleGdFsChangeDirRetry(gTitleRootDirName);
    TitleGdFsChangeDirRetry(gTitleDataDirName);
    ArchiveOpen(STR_0018CB98, 0xF);
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;

        file = TitleAfsOpenRetry(TITLE_ARCHIVE, i + 0xC);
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
        (*((void (**)(NJS_TEXINFO *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, (i) ? (flags) : (flags | 0x8000), w, h);
        (*((void (**)(NJS_TEXNAME *, NJS_TEXINFO *, s32, u32)) njSetTextureNameSlot))(&titleScreenTexNames[i], &tex[i], 0x89000010 + i, TEXATTR_MEMORY);
    }
    titleScreenTexList.textures = titleScreenTexNames;
    titleScreenTexList.nbTexture = i;
    TitleLoadTexture(&titleScreenTexList);
    (*((s32 (**)(struct NJS_TEXLIST *)) njSetTextureSlot))(&titleScreenTexList);
    njSetTextureNum(0);
    for (i = 0; i < 2; i++) {
        TitleHeapFree(buf[i]);
    }
    for (i = 0; i < 3; i++) {
        if (i == 2) {
            file = TitleAfsOpenRetry(TITLE_ARCHIVE, 0xE);
        } else {
            file = TitleAfsOpenRetry(TITLE_ARCHIVE, i);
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

/* plays a sound effect on a free voice */
s32 SoundPlayEffect(s16 sound) {
    volatile unsigned char unused; /* matching quirk */
    ;
    return SoundPlay(SoundPlayOnce(sound), sound);
}

/* never asked for */
s32 TitleSoftResetRequested(void) {
    return 0;
}

void TitleLoadDirectories(void) {
    gTitleDirectoryBuffer = TitleHeapAlloc(0x590);
    (*(void (**)(void *, s32, s32))memsetSlot)(gTitleDirectoryBuffer, 0, 0x590);
    gTitleDirectoryRecords.ini = gTitleDirectoryBuffer;
    gTitleDirectoryRecords.data = gTitleDirectoryBuffer + 0x2D0;
    gTitleIniDirectory = Open(gTitleDirectoryRecords.ini, 0x10);
    gTitleDataDirectory = Open(gTitleDirectoryRecords.data, 0x10);
    TitleGdFsChangeDirRetry(gTitleRootDirName);
    Print(gTitleIniDirPrintFormat, gTitleIniDirectory);
    (*(s32 (**)(char *, s32))gdFsLoadDirSlot)(gTitleDataDirName, gTitleDataDirectory);
}
