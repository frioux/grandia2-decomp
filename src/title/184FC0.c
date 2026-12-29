#include "common.h"
#include "slots.h"

extern s32 gTitleAfsReadFile;
extern s32 gTitleAfsReadBuffer;
extern s32 gTitleAfsReadSectors;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void TitleAfsReadStart(s32 a, s32 b, s32 c) {
    gTitleAfsReadFile = a;
    gTitleAfsReadSectors = b;
    gTitleAfsReadBuffer = c;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gTitleAfsReadFile, gTitleAfsReadSectors, gTitleAfsReadBuffer);
}
