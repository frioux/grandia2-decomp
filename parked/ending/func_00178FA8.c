// Parked: score 335. The wait loop of the first read keeps the handle in another register.
#include "common.h"
#include "slots.h"

#pragma oldas
typedef struct  {
    u8 unk0[0xC];
} Item178FA8;
typedef struct  {
    u8 unk0[0x2C];
} Tex178FA8;
typedef struct  {
    Item178FA8 *items;
    s32 count;
} List178FA8;
extern u8 *gArchiveDirectory[];
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;
extern List178FA8 endingTexList;
extern Item178FA8 D_001826D8[];
extern u8 *D_00182864;
extern u8 *gFontGlyphs;
extern u8 *gFontCodeTable;
extern u8 *gFontMargins;
extern s32 gFontCodeCount;
extern char D_00182F00[];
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
    Tex178FA8 tex[2];
    long i;
    gArchiveDirectory[0] = EndingHeapAlloc(0xD4);
    gArchiveDirectorySize = 0;
    gArchiveNextPartition = 0xA0;
    ((s32 (*)(char *)) (*((s32 *) 0x100300)))(D_00182F00);
    gdFsChangeDir(STR_00182FA8);
    ArchiveOpen(STR_00182FB0, 5);
    for (i = 0; i < 1; i++) {
        s32 file;
        s64 sectors;
        u8 *p;
        s16 w;
        s32 flags;
        s16 h;
        file = EndingAfsOpenRetry(0xA0, i + 4);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        buf[i] = EndingHeapAlloc(sectors * 2048);
        EndingAfsReadStart(file, sectors, buf[i]);
        while (EndingAfsGetState(flags = file) != 3) {
        }
        (*((void (**)()) afsCloseSlot))(0);
        p = buf[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex178FA8 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, flags | 0x8000, w, h);
        (*((void (**)(Item178FA8 *, Tex178FA8 *, s32, u32)) njSetTextureNameSlot))(&D_001826D8[i], &tex[i], 0x88000000 + i, 0x40800000);
    }
    endingTexList.items = D_001826D8;
    endingTexList.count = i;
    EndingLoadTexture(&endingTexList);
    (*((s32 (**)(List178FA8 *)) njSetTextureSlot))(&endingTexList);
    njSetTextureNum(0);
    for (i = 0; i < 1; i++) {
        EndingHeapFree(buf[i]);
    }
    for (i = 0; i < 4; i++) {
        s32 file;
        s64 sectors;
        file = EndingAfsOpenRetry(0xA0, (s32) i);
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
                D_00182864 = EndingHeapAlloc(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_00182864, 0, sectors * 2048);
                EndingAfsReadStart(file, sectors, D_00182864);
                MsgSetMapData(D_00182864);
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
