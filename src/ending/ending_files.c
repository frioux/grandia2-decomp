/* The ending's background texture, fonts and message data, from its archive. */
#include "common.h"
#include "slots.h"
#include "title_menu.h"
#pragma oldas

#define ENDING_ARCHIVE 0xA0 /* the partition of the program's files */

extern u8 *gArchiveDirectory[];
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;
extern struct NJS_TEXLIST endingTexList;
extern NJS_TEXNAME gEndingTexNames[];
extern u8 *gEndingMsgFile;
extern u8 *gFontGlyphs;
extern u8 *gFontCodeTable;
extern u8 *gFontMargins;
extern s32 gFontCodeCount;
extern char gEndingDataDirName[];
extern s32 ArchiveOpen();
extern s32 EndingLoadTexture();
extern s32 EndingAfsOpenRetry(s32, s32);
extern s32 EndingAfsReadStart(s32, s32, u8 *);
extern s32 EndingAfsGetState();
extern u8 *EndingHeapAlloc(s32);
extern void EndingHeapFree();
extern void MsgSetMapData();

void EndingLoadResources(void) {
    u8 unused[0x20];
    u8 *buf[2];
    NJS_TEXINFO tex[2];
    long i;
    s32 file;
    s64 sectors;
    gArchiveDirectory[0] = EndingHeapAlloc(0xD4);
    gArchiveNextPartition = ENDING_ARCHIVE;
    gArchiveDirectorySize = 0;
    ((s32 (*)(char *)) (*((s32 *) 0x100300)))(gEndingDataDirName);
    gdFsChangeDir(STR_00182FA8);
    ArchiveOpen(STR_00182FB0, 5);
    for (i = 0; i < 1; i++) {
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;

        file = EndingAfsOpenRetry(ENDING_ARCHIVE, i + 4);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        buf[i] = EndingHeapAlloc(sectors * 2048);
        EndingAfsReadStart(file, sectors, buf[i]);
        while (EndingAfsGetState(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
        p = buf[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(NJS_TEXINFO *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, flags | 0x8000, w, h);
        (*((void (**)(NJS_TEXNAME *, NJS_TEXINFO *, s32, u32)) njSetTextureNameSlot))(&gEndingTexNames[i], &tex[i], 0x88000000 + i, TEXATTR_MEMORY);
    }
    endingTexList.textures = gEndingTexNames;
    endingTexList.nbTexture = i;
    EndingLoadTexture(&endingTexList);
    (*((s32 (**)(struct NJS_TEXLIST *)) njSetTextureSlot))(&endingTexList);
    njSetTextureNum(0);
    for (i = 0; i < 1; i++) {
        EndingHeapFree(buf[i]);
    }
    for (i = 0; i < 4; i++) {
        file = EndingAfsOpenRetry(ENDING_ARCHIVE, (s32) i);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        switch (i) {
            case 0:
                gFontGlyphs = EndingHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontGlyphs, 0, sectors * 2048);
                EndingAfsReadStart(file, sectors, gFontGlyphs);
                break;
            case 1:
                gFontCodeTable = EndingHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontCodeTable, 0, sectors * 2048);
                EndingAfsReadStart(file, sectors, gFontCodeTable);
                gFontCodeCount = sectors * 2048;
                break;
            case 2:
                gEndingMsgFile = EndingHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gEndingMsgFile, 0, sectors * 2048);
                EndingAfsReadStart(file, sectors, gEndingMsgFile);
                MsgSetMapData(gEndingMsgFile);
                break;
            case 3:
                gFontMargins = EndingHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(gFontMargins, 0, sectors * 2048);
                EndingAfsReadStart(file, sectors, gFontMargins);
                break;
        }
        while (EndingAfsGetState(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
    }
}
