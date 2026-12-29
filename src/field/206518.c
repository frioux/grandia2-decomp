#include "common.h"
#include "slots.h"

extern s32 gMcOperation;
extern void SaveFileName(u8, char *);
extern void McDelete(s32, char *);

void SaveFileDelete(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];

    SaveFileName(file, name);
    McDelete(port, name);
    gMcOperation = 4;
}

extern s32 gSaveFileBuffer;
extern s32 McRead(s32, char *, s32);

s32 SaveFileRead(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    SaveFileName(file, name);
    result = mcGetFileSize(port, name);
    if (result <= 0) {
        return result;
    }
    result = McRead(port, name, gSaveFileBuffer);
    if (result != 0) {
        return result;
    }
    gMcOperation = 3;
    return 0;
}

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 gSaveImageData;

s32 SaveFileAnalyze(void) {
    Info info;
    s32 result = mcAnalyzeSaveImage(&info, gSaveFileBuffer);

    if (result == 0) {
        gSaveImageData = info.size;
        return 0;
    }
    return result;
}
