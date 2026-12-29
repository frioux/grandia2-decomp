#include "common.h"
#include "slots.h"

extern s32 gMcOperation;
extern void SaveFileName(u8, char *);
extern void func_00204490(s32, char *);

void func_00206518(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];

    SaveFileName(file, name);
    func_00204490(port, name);
    gMcOperation = 4;
}

extern s32 D_002395B8;
extern s32 McRead(s32, char *, s32);

s32 func_00206568(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    SaveFileName(file, name);
    result = mcGetFileSize(port, name);
    if (result <= 0) {
        return result;
    }
    result = McRead(port, name, D_002395B8);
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

extern s32 D_0023A38C;

s32 func_002065E8(void) {
    Info info;
    s32 result = mcAnalyzeSaveImage(&info, D_002395B8);

    if (result == 0) {
        D_0023A38C = info.size;
        return 0;
    }
    return result;
}
