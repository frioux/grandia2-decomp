#include "common.h"
#include "slots.h"

extern s32 D_002395C4;
extern void SaveFileName(u8, char *);
extern void func_00204490(s32, char *);
extern s32 D_00187B2C;
extern s32 func_00204378(s32, char *, s32);

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 D_0018BA84;

s32 CardAnalyzeSaveSize(void) {
    Info info;
    s32 result = mcAnalyzeSaveImage(&info, D_00187B2C);

    if (result == 0) {
        D_0018BA84 = info.size;
        return 0;
    }
    return result;
}
