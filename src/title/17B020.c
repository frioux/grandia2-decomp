#include "common.h"
#include "slots.h"

extern s32 gCardState;
extern void CardFileName(u8, char *);
extern void func_00204490(s32, char *);
extern s32 gCardSaveImage;
extern s32 CardLoadFile(s32, char *, s32);

s32 CardLoadSlot(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    CardFileName(file, name);
    result = mcGetFileSize(port, name);
    if (result <= 0) {
        return result;
    }
    result = CardLoadFile(port, name, gCardSaveImage);
    if (result != 0) {
        return result;
    }
    gCardState = 3;
    return 0;
}

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 D_0023A38C;
