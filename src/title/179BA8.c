#include "common.h"
#include "slots.h"
s32 TitleSoftResetRequested(void) {
    return 0;
}

typedef struct {
    u8 *a;
    u8 *b;
} Pair;
extern u8 *gTitleDirectoryBuffer;
extern Pair gTitleDirectoryRecords;
extern s32 gTitleIniDirectory;
extern s32 gTitleDataDirectory;
extern char D_0018CB88[];
extern char D_0018CB90[];
extern char D_0018CBA8[];
extern void *TitleHeapAlloc(s32 size);
extern s32 TitleGdFsChangeDirRetry(char *name);
#define Open (*(s32 (**)(u8 *, s32))gdFsCreateDirhnSlot)
#define Print (*(void (**)(char *, s32))gdFsLoadDirSlot)

void TitleLoadDirectories(void) {
    gTitleDirectoryBuffer = TitleHeapAlloc(0x590);
    (*(void (**)(void *, s32, s32))memsetSlot)(gTitleDirectoryBuffer, 0, 0x590);
    gTitleDirectoryRecords.a = gTitleDirectoryBuffer;
    gTitleDirectoryRecords.b = gTitleDirectoryBuffer + 0x2D0;
    gTitleIniDirectory = Open(gTitleDirectoryRecords.a, 0x10);
    gTitleDataDirectory = Open(gTitleDirectoryRecords.b, 0x10);
    TitleGdFsChangeDirRetry(D_0018CB88);
    Print(D_0018CBA8, gTitleIniDirectory);
    (*(s32 (**)(char *, s32))gdFsLoadDirSlot)(D_0018CB90, gTitleDataDirectory);
}
