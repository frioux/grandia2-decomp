#include "common.h"
#include "slots.h"

extern s32 D_002395C4;
extern void SaveFileName(u8, char *);
extern void func_00204490(s32, char *);
extern s32 gCardSaveImage;
extern s32 func_00204378(s32, char *, s32);

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 gCardSaveContents;

s32 CardAnalyzeSaveSize(void) {
    Info info;
    s32 result = mcAnalyzeSaveImage(&info, gCardSaveImage);

    if (result == 0) {
        gCardSaveContents = info.size;
        return 0;
    }
    return result;
}
